#ifndef TREENODE_H
#define TREENODE_H

#include <QObject>
#include <QString>
#include <QList>

class TreeNode
{
public:
    enum LoadState {
        NotLoaded,
        Loading,
        Loaded
    };

    // constructor
    explicit TreeNode(const QString &name,
                      const QString &nodeId,
                      const QString &type,
                      TreeNode *parent = nullptr);

    ~TreeNode();

    // getters
    QString name()   const;
    QString nodeId() const;
    QString type()   const;

    // tree structure
    TreeNode *parent() const;
    void appendChild(TreeNode *child);
    TreeNode *child(int row) const;
    int childCount() const;
    int row() const;

    // load state
    LoadState loadState() const;
    void setLoadState(LoadState state);

    bool isObject() const;

private:
    QString m_name;
    QString m_nodeId;
    QString m_type;

    TreeNode *m_parent;
    QList<TreeNode*> m_children;
    LoadState m_loadState;
};

#endif // TREENODE_H
