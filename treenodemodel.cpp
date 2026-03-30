// #include "treenodemodel.h"
// #include "nodebrowser.h"
// #include "treenode.h"
// #include <QDebug>

// TreeNodeModel::TreeNodeModel(NodeBrowser *browser, QObject *parent)
//     : QAbstractItemModel(parent), m_browser(browser)
// {
//     // root node is invisible - just a container for top level nodes
//     m_rootNode = new TreeNode("root", "", "Object", nullptr);
// }

// TreeNodeModel::~TreeNodeModel()
// {
//     delete m_rootNode;
// }

// // equired QAbstractItemModel functions

// QModelIndex TreeNodeModel::index(int row, int column,
//                                  const QModelIndex &parent) const
// {
//     if (!hasIndex(row, column, parent)) return QModelIndex();

//     TreeNode *parentNode = nodeFromIndex(parent);
//     TreeNode *childNode  = parentNode->child(row);

//     if (childNode)
//         return createIndex(row, column, childNode);

//     return QModelIndex();
// }

// QModelIndex TreeNodeModel::parent(const QModelIndex &child) const
// {
//     if (!child.isValid()) return QModelIndex();

//     TreeNode *childNode  = nodeFromIndex(child);
//     TreeNode *parentNode = childNode->parent();

//     if (parentNode == m_rootNode) return QModelIndex();

//     return createIndex(parentNode->row(), 0, parentNode);
// }

// int TreeNodeModel::rowCount(const QModelIndex &parent) const
// {
//     TreeNode *parentNode = nodeFromIndex(parent);
//     return parentNode->childCount();
// }

// int TreeNodeModel::columnCount(const QModelIndex &parent) const
// {
//     Q_UNUSED(parent)
//     return 1; // we only need one column
// }

// QVariant TreeNodeModel::data(const QModelIndex &index, int role) const
// {
//     if (!index.isValid()) return QVariant();

//     TreeNode *node = nodeFromIndex(index);

//     switch (role) {
//     case NameRole:      return node->name();
//     case NodeIdRole:    return node->nodeId();
//     case TypeRole:      return node->type();
//     case LoadStateRole: return node->loadState();
//     default:            return QVariant();
//     }
// }

// QHash<int, QByteArray> TreeNodeModel::roleNames() const
// {
//     QHash<int, QByteArray> roles;
//     roles[NameRole]      = "nodeName";
//     roles[NodeIdRole]    = "nodeId";
//     roles[TypeRole]      = "nodeType";
//     roles[LoadStateRole] = "loadState";
//     return roles;
// }

// //Fetch children when user expands a node

// void TreeNodeModel::fetchChildren(const QModelIndex &parentIndex)
// {
//     TreeNode *node = nodeFromIndex(parentIndex);

//     // only fetch if not already loaded
//     if (node->loadState() != TreeNode::NotLoaded) return;

//     node->setLoadState(TreeNode::Loading);

//     // tell NodeBrowser to browse this node
//     // NodeBrowser will call onChildrenLoaded when done
//     m_browser->browseNodeForTree(node->nodeId(), parentIndex);
// }

// // ─── Called by NodeBrowser when results come back ────────────

// void TreeNodeModel::onChildrenLoaded(TreeNode *parentNode,
//                                      const QList<QPair<QString, QString>> &children)
// {
//     if (parentNode->loadState() == TreeNode::Loaded) {
//         qDebug() << "onChildrenLoaded called again for already-loaded node, ignoring.";
//         return;
//     }

//     if (children.isEmpty()) {
//         parentNode->setLoadState(TreeNode::Loaded);
//         return;
//     }

//     // build the correct parent index
//     QModelIndex parentIndex;
//     if (parentNode == m_rootNode) {
//         // root level - use invalid index
//         parentIndex = QModelIndex();
//     } else {
//         parentIndex = createIndex(parentNode->row(), 0, parentNode);
//     }

//     qDebug() << "beginInsertRows parentIndex valid:" << parentIndex.isValid()
//              << "count:" << children.size();

//     beginInsertRows(parentIndex, 0, children.size() - 1);

//     for (const QPair<QString, QString> &child : children) {
//         QString name = child.first;
//         QStringList parts = child.second.split("|");
//         QString nodeId = parts[0];
//         QString type   = parts.size() > 1 ? parts[1] : "Object";

//         TreeNode *childNode = new TreeNode(name, nodeId, type, parentNode);
//         parentNode->appendChild(childNode);

//         qDebug() << "Added child:" << name << nodeId << type;
//     }

//     endInsertRows();

//     parentNode->setLoadState(TreeNode::Loaded);

//     qDebug() << "After insert, rootNode childCount:" << m_rootNode->childCount();
// }

// //Helper

// TreeNode *TreeNodeModel::nodeFromIndex(const QModelIndex &index) const
// {
//     if (index.isValid())
//         return static_cast<TreeNode*>(index.internalPointer());
//     return m_rootNode;
// }

// void TreeNodeModel::clear()
// {
//     beginResetModel();
//     delete m_rootNode;
//     m_rootNode = new TreeNode("root", "", "Object", nullptr);
//     endResetModel();
// }

// bool TreeNodeModel::hasChildren(const QModelIndex &parent) const
// {
//     TreeNode *node = nodeFromIndex(parent);

//     if (!parent.isValid())
//         return node->childCount() > 0;

//     // If already loaded, report actual child count
//     if (node->loadState() == TreeNode::Loaded)
//         return node->childCount() > 0;

//     // If Object and not yet loaded, pretend it has children so arrow shows
//     if (node->isObject())
//         return true;

//     return false;
// }

// bool TreeNodeModel::canFetchMore(const QModelIndex &parent) const
// {
//     qDebug() << "canFetchMore called, parent valid:" << parent.isValid();
//     if (!parent.isValid()) return false;

//     TreeNode *node = nodeFromIndex(parent);
//     return node->isObject() && node->loadState() == TreeNode::NotLoaded;
// }

// void TreeNodeModel::fetchMore(const QModelIndex &parent)
// {
//     fetchChildren(parent);
// }
