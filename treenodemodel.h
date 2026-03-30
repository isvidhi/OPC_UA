// #ifndef TREENODEMODEL_H
// #define TREENODEMODEL_H

// #include <QAbstractItemModel>
// #include <QModelIndex>
// #include "treenode.h"

// class NodeBrowser;

// class TreeNodeModel : public QAbstractItemModel
// {
//     Q_OBJECT

// public:

//     enum Roles {
//         NameRole    = Qt::UserRole + 1,
//         NodeIdRole  = Qt::UserRole + 2,
//         TypeRole    = Qt::UserRole + 3,
//         LoadStateRole = Qt::UserRole + 4
//     };

//     explicit TreeNodeModel(NodeBrowser *browser, QObject *parent = nullptr);
//     ~TreeNodeModel();
//     QModelIndex index(int row, int column,
//                       const QModelIndex &parent = QModelIndex()) const override;
//     QModelIndex parent(const QModelIndex &child) const override;
//     int rowCount(const QModelIndex &parent = QModelIndex()) const override;
//     int columnCount(const QModelIndex &parent = QModelIndex()) const override;
//     QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
//     bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
//     bool canFetchMore(const QModelIndex &parent) const override;
//     void fetchMore(const QModelIndex &parent) override;

//     // needed so QML knows what roles are available
//     QHash<int, QByteArray> roleNames() const override;

//     // called when user expands a node
//     Q_INVOKABLE void fetchChildren(const QModelIndex &parentIndex);

//     // called when browse results come back
//     void onChildrenLoaded(TreeNode *parentNode,
//                           const QList<QPair<QString,
//                                             QString>> &children);

//     // reset tree
//     void clear();


//     // helper to get TreeNode from QModelIndex
//     TreeNode *nodeFromIndex(const QModelIndex &index) const;

// private:
//     TreeNode    *m_rootNode  = nullptr;
//     NodeBrowser *m_browser   = nullptr;

// };

// #endif // TREENODEMODEL_H
