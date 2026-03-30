#ifndef NODEBROWSER_H
#define NODEBROWSER_H

#include <QObject>
#include <QOpcUaNode>
#include <QOpcUaClient>
#include <QOpcUaBrowseRequest>
#include <QOpcUaReferenceDescription>
#include "treenode.h"

class OpcUaClient;
class FlatTreeModel;

class NodeBrowser : public QObject
{
    Q_OBJECT

public:
    explicit NodeBrowser(OpcUaClient *client, QObject *parent = nullptr);
    ~NodeBrowser();

    void setModel(FlatTreeModel *model);

    // Browse the OPC UA Objects folder (entry point for fresh browse)
    void browseRoot();

    // Browse a specific node — parentNode is the TreeNode* to attach
    // children to when results arrive
    void browseNode(const QString &nodeId, TreeNode *parentNode);

private:
    void executeBrowse(const QString &nodeId, TreeNode *parentNode);

    OpcUaClient   *m_client = nullptr;
    FlatTreeModel *m_model  = nullptr;
};

#endif // NODEBROWSER_H
