#include "treenode.h"

TreeNode::TreeNode(const QString &name,
                   const QString &nodeId,
                   const QString &type,
                   TreeNode *parent)
    : m_name(name),
    m_nodeId(nodeId),
    m_type(type),
    m_parent(parent),
    m_loadState(NotLoaded)
{
}

TreeNode::~TreeNode()
{
    // delete all children when this node is deleted
    qDeleteAll(m_children);
}

QString TreeNode::name()   const { return m_name; }
QString TreeNode::nodeId() const { return m_nodeId; }
QString TreeNode::type()   const { return m_type; }

TreeNode *TreeNode::parent() const { return m_parent; }

void TreeNode::appendChild(TreeNode *child)
{
    m_children.append(child);
}

TreeNode *TreeNode::child(int row) const
{
    if (row < 0 || row >= m_children.size()) return nullptr;
    return m_children[row];
}

int TreeNode::childCount() const
{
    return m_children.size();
}

int TreeNode::row() const
{
    if (m_parent) {
        // find my position in parent's children list
        for (int i = 0; i < m_parent->childCount(); i++) {
            if (m_parent->child(i) == this)
                return i;
        }
    }
    return 0;
}

TreeNode::LoadState TreeNode::loadState() const
{
    return m_loadState;
}

void TreeNode::setLoadState(LoadState state)
{
    m_loadState = state;
}

bool TreeNode::isObject() const
{
    return m_type == "Object";
}
