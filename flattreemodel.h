#ifndef FLATTREEMODEL_H
#define FLATTREEMODEL_H

#include <QAbstractListModel>
#include <QList>
#include "treenode.h"

class NodeBrowser;
class FlatTreeModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        NameRole      = Qt::UserRole + 1,
        NodeIdRole,
        TypeRole,
        DepthRole,
        ExpandedRole,
        LoadStateRole,
        ValueRole,
        AccessLevelRole,
        WriteStatusRole
    };

    explicit FlatTreeModel(QObject *parent = nullptr);
    ~FlatTreeModel();

    void setBrowser(NodeBrowser *browser);

    // QAbstractListModel interface
    int      rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Called from QML via ListView delegate
    Q_INVOKABLE void toggleExpand(int flatRow);

    //Called by OpcUaManager to kick off a fresh browse
    void browseRoot();

    // Called by NodeBrowser when async browse finishes
    // parentNode: the TreeNode whose children just arrived
    // children:   list of (displayName, "nodeId|type") pairs
    void onChildrenLoaded(TreeNode *parentNode,
                          const QList<QPair<QString, QString>> &children);

    void updateNodeValue(const QString &nodeId, const QString &value);
    void updateAccessLevel(const QString &nodeId, quint32 accessLevel);
    void updateWriteStatus(const QString &nodeId, bool success);

private:
    struct FlatItem {
        TreeNode *node     = nullptr;
        int       depth    = 0;
        bool      expanded = false;
    };

    // Tree ownership
    TreeNode *m_root = nullptr;   // invisible root, owns the whole tree

    // Flat visible list
    QList<FlatItem> m_items;

    // Browser
    NodeBrowser *m_browser = nullptr;

    // Helpers
    void resetToTopLevel();                              // reload after root browse
    int  insertChildrenIntoFlat(TreeNode *node,
                               int depth, int pos);    // insert children at pos
    void removeDescendantsFromFlat(int flatRow);        // collapse recursively
    int  flatRowOf(TreeNode *node) const;               // find node in flat list

    QMap<QString, QString> m_nodeValues;
    QMap<QString, bool> m_writeStatus;
    QMap<QString, quint32> m_accessLevels;
};

#endif // FLATTREEMODEL_H
