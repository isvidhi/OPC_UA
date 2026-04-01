#include "flattreemodel.h"
#include "nodebrowser.h"
#include "treenode.h"
#include <QDebug>

FlatTreeModel::FlatTreeModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // Invisible root node — never shown, just owns the top-level children
    m_root = new TreeNode("root", "", "Object", nullptr);
}

FlatTreeModel::~FlatTreeModel()
{
    delete m_root; // recursively deletes entire tree via ~TreeNode
}

void FlatTreeModel::setBrowser(NodeBrowser *browser)
{
    m_browser = browser;
}


int FlatTreeModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_items.size();
}

QVariant FlatTreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_items.size())
        return QVariant();

    const FlatItem &item = m_items.at(index.row());

    switch (role) {
    case NameRole:      return item.node->name();
    case NodeIdRole:    return item.node->nodeId();
    case TypeRole:      return item.node->type();
    case DepthRole:     return item.depth;
    case ExpandedRole:  return item.expanded;
    case LoadStateRole: return static_cast<int>(item.node->loadState());
    case ValueRole:     return m_nodeValues.value(item.node->nodeId(), "");
    case WriteStatusRole: return m_writeStatus.value(item.node->nodeId(), true);
    case AccessLevelRole: return m_accessLevels.value(item.node->nodeId(), 0);
    default:            return QVariant();
    }
}

QHash<int, QByteArray> FlatTreeModel::roleNames() const
{
    return {
        { NameRole,      "nodeName"     },
        { NodeIdRole,    "nodeId"       },
        { TypeRole,      "nodeType"     },
        { DepthRole,     "nodeDepth"    },
        { ExpandedRole,  "nodeExpanded" },
        { LoadStateRole, "loadState"    },
        { ValueRole, "nodeValue" },
        { AccessLevelRole, "accessLevel" },
        { WriteStatusRole, "writeStatus" }
    };
}


void FlatTreeModel::browseRoot()
{
    if (!m_browser) {
        qWarning() << "FlatTreeModel::browseRoot — no browser set!";
        return;
    }

    // Wipe the visible list immediately so the UI shows empty
    if (!m_items.isEmpty()) {
        beginResetModel();
        m_items.clear();
        endResetModel();
    }

    // Wipe the tree data — fresh root
    delete m_root;
    m_root = new TreeNode("root", "", "Object", nullptr);

    // Kick off async browse of the OPC UA Objects folder.
    // NodeBrowser will call back onChildrenLoaded(m_root, ...) when done.
    m_browser->browseRoot();
}


void FlatTreeModel::toggleExpand(int flatRow)
{
    if (flatRow < 0 || flatRow >= m_items.size()) return;

    FlatItem &item = m_items[flatRow];

    if (!item.node->isObject()) return;  // Variables can't expand

    if (item.expanded) {
        // ── Collapse ──────────────────────────────────────────
        item.expanded = false;
        emit dataChanged(index(flatRow), index(flatRow), { ExpandedRole });
        removeDescendantsFromFlat(flatRow);

    } else {
        // ── Expand ────────────────────────────────────────────
        switch (item.node->loadState()) {

        case TreeNode::NotLoaded:
            // First time — trigger async browse.
            // onChildrenLoaded will fire when results arrive.
            item.node->setLoadState(TreeNode::Loading);
            emit dataChanged(index(flatRow), index(flatRow), { LoadStateRole });
            m_browser->browseNode(item.node->nodeId(), item.node);
            break;

        case TreeNode::Loading:
            // Already in flight — do nothing, onChildrenLoaded will handle it
            qDebug() << "FlatTreeModel: already loading" << item.node->name();
            break;

        case TreeNode::Loaded:
            // Children already in tree — just make them visible
            item.expanded = true;
            emit dataChanged(index(flatRow), index(flatRow), { ExpandedRole });
            insertChildrenIntoFlat(item.node, item.depth + 1, flatRow + 1);
            break;
        }
    }
}


void FlatTreeModel::onChildrenLoaded(TreeNode *parentNode,
                                     const QList<QPair<QString, QString>> &children)
{
    // nullptr means this is the root-level browse result — attach to m_root
    TreeNode *target = (parentNode == nullptr) ? m_root : parentNode;

    // Guard against double call
    if (target->loadState() == TreeNode::Loaded) {
        qDebug() << "FlatTreeModel::onChildrenLoaded — already loaded, ignoring";
        return;
    }

    // 1. Store children in the tree
    for (const auto &pair : children) {
        const QStringList parts = pair.second.split('|');
        const QString nodeId    = parts.value(0);
        const QString type      = parts.value(1, "Object");
        target->appendChild(new TreeNode(pair.first, nodeId, type, target));
    }
    target->setLoadState(TreeNode::Loaded);

    qDebug() << "FlatTreeModel::onChildrenLoaded —"
             << target->name() << "got" << children.size() << "children";

    // 2. Update the flat visible list
    // nullptr means NodeBrowser was browsing the OPC UA Objects folder
    // on behalf of m_root — treat it the same as parentNode == m_root
    if (parentNode == nullptr || parentNode == m_root) {
        // Root level: populate the top-level rows for the first time
        resetToTopLevel();
    } else {
        // Child node: find it in the flat list and insert its children
        int flatRow = flatRowOf(target);
        if (flatRow < 0) {
            qDebug() << "FlatTreeModel::onChildrenLoaded — parent not visible, skipping";
            return;
        }

        // Mark expanded and update the arrow
        m_items[flatRow].expanded = true;
        emit dataChanged(index(flatRow), index(flatRow), { ExpandedRole, LoadStateRole });

        // Insert children right after parent row
        insertChildrenIntoFlat(target, m_items[flatRow].depth + 1, flatRow + 1);
    }
}

void FlatTreeModel::resetToTopLevel()
{
    const int count = m_root->childCount();
    if (count == 0) return;

    beginResetModel();
    m_items.clear();
    for (int i = 0; i < count; ++i) {
        m_items.append({ m_root->child(i), 0, false });
    }
    endResetModel();

    qDebug() << "FlatTreeModel::resetToTopLevel —" << count << "top-level nodes";
}

int FlatTreeModel::insertChildrenIntoFlat(TreeNode *node, int depth, int pos)
{
    const int count = node->childCount();
    if (count == 0) return 0;

    beginInsertRows(QModelIndex(), pos, pos + count - 1);
    for (int i = 0; i < count; ++i)
        m_items.insert(pos + i, { node->child(i), depth, false });
    endInsertRows();

    qDebug() << "FlatTreeModel: inserted" << count
             << "children at pos" << pos << "depth" << depth;
    return count;
}

void FlatTreeModel::removeDescendantsFromFlat(int flatRow)
{
    const int myDepth = m_items[flatRow].depth;
    int end = flatRow + 1;
    while (end < m_items.size() && m_items[end].depth > myDepth)
        ++end;

    const int count = end - (flatRow + 1);
    if (count <= 0) return;

    beginRemoveRows(QModelIndex(), flatRow + 1, end - 1);
    m_items.erase(m_items.begin() + flatRow + 1,
                  m_items.begin() + end);
    endRemoveRows();

    qDebug() << "FlatTreeModel: collapsed, removed" << count << "rows";
}

int FlatTreeModel::flatRowOf(TreeNode *node) const
{
    for (int i = 0; i < m_items.size(); ++i)
        if (m_items[i].node == node) return i;
    return -1;
}


void FlatTreeModel::updateNodeValue(const QString &nodeId, const QString &value)
{
    m_nodeValues[nodeId] = value;

    // find the row in flat list and notify QML
    for (int i = 0; i < m_items.size(); i++) {
        if (m_items[i].node->nodeId() == nodeId) {
            emit dataChanged(index(i), index(i), { ValueRole });
            break;
        }
    }
}

void FlatTreeModel::updateAccessLevel(const QString &nodeId, quint32 accessLevel)
{
    m_accessLevels[nodeId] = accessLevel;

    for (int i = 0; i < m_items.size(); i++) {
        if (m_items[i].node->nodeId() == nodeId) {
            emit dataChanged(index(i), index(i), { AccessLevelRole });
            break;
        }
    }
}

void FlatTreeModel::updateWriteStatus(const QString &nodeId, bool success)
{
    m_writeStatus[nodeId] = success;

    for (int i = 0; i < m_items.size(); i++) {
        if (m_items[i].node->nodeId() == nodeId) {
            emit dataChanged(index(i), index(i), { WriteStatusRole });
            break;
        }
    }
}
