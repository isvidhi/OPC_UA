#include "nodebrowser.h"
#include "flattreemodel.h"
#include "opcuaclient.h"
#include <QDebug>

NodeBrowser::NodeBrowser(OpcUaClient *client, QObject *parent)
    : QObject(parent), m_client(client)
{}

NodeBrowser::~NodeBrowser() {}

void NodeBrowser::setModel(FlatTreeModel *model)
{
    m_model = model;
}

// ─── browseRoot ───────────────────────────────────────────────────────────────
// Browse the OPC UA standard Objects folder (ns=0;i=85).
// FlatTreeModel has already reset its state before calling this.

void NodeBrowser::browseRoot()
{
    if (!m_model) {
        qWarning() << "NodeBrowser::browseRoot — no model set!";
        return;
    }

    // m_model owns m_root — we get the root TreeNode via the model callback.
    // For the root browse we pass nullptr as parentNode: FlatTreeModel knows
    // nullptr means "this result belongs to m_root".
    const QString objectsFolderNodeId =
        QOpcUa::namespace0Id(QOpcUa::NodeIds::Namespace0::ObjectsFolder);

    executeBrowse(objectsFolderNodeId, nullptr);
}

// ─── browseNode ───────────────────────────────────────────────────────────────
// Browse a specific node. parentNode is the TreeNode* that will receive the
// children — FlatTreeModel passes this in from toggleExpand.

void NodeBrowser::browseNode(const QString &nodeId, TreeNode *parentNode)
{
    executeBrowse(nodeId, parentNode);
}

// ─── executeBrowse ────────────────────────────────────────────────────────────
// Common browse implementation. parentNode == nullptr means root level.

void NodeBrowser::executeBrowse(const QString &nodeId, TreeNode *parentNode)
{
    QOpcUaClient *client = m_client->client();
    if (!client) {
        qWarning() << "NodeBrowser: no OPC UA client!";
        return;
    }

    QOpcUaNode *opcNode = client->node(nodeId);
    if (!opcNode) {
        qWarning() << "NodeBrowser: could not get node:" << nodeId;
        return;
    }

    qDebug() << "NodeBrowser: browsing" << nodeId
             << "parent:" << (parentNode ? parentNode->name() : "root");

    // Capture parentNode by value (it's a pointer — safe as long as
    // FlatTreeModel owns the tree and doesn't delete nodes mid-browse).
    connect(opcNode, &QOpcUaNode::browseFinished, this,
            [this, parentNode, opcNode, nodeId, client]
            (QList<QOpcUaReferenceDescription> refs, QOpcUa::UaStatusCode status)
            {
                if (status != QOpcUa::Good) {
                    qWarning() << "NodeBrowser: browse failed for" << nodeId;
                    // If parentNode exists, mark it loaded so it doesn't stay
                    // stuck in Loading state forever
                    if (parentNode)
                        parentNode->setLoadState(TreeNode::Loaded);
                    opcNode->deleteLater();
                    return;
                }

                QList<QPair<QString, QString>> result;
                for (const QOpcUaReferenceDescription &ref : refs) {
                    const QString childId = ref.targetNodeId().nodeId();
                    if (childId.isEmpty()) continue;

                    const QString name = ref.displayName().text();
                    const QString type = ref.nodeClass() == QOpcUa::NodeClass::Variable
                                             ? "Variable" : "Object";
                    result.append({ name, childId + "|" + type });



                    qDebug() << "  child:" << name << childId << type;
                }


                qDebug() << "NodeBrowser: browse done —" << result.size()
                         << "children for" << (parentNode ? parentNode->name() : "root");

                // for Variable nodes, read their AccessLevel attribute
                for (const QOpcUaReferenceDescription &ref : refs) {
                    const QString childId = ref.targetNodeId().nodeId();
                    if (childId.isEmpty()) continue;
                    if (ref.nodeClass() != QOpcUa::NodeClass::Variable) continue;

                    QOpcUaNode *varNode = client->node(childId);
                    if (!varNode) continue;

                    connect(varNode, &QOpcUaNode::attributeUpdated, this,
                            [this, childId, varNode](QOpcUa::NodeAttribute attr, QVariant value) {
                                if (attr == QOpcUa::NodeAttribute::AccessLevel) {
                                    quint32 accessLevel = value.toUInt();
                                    qDebug() << "AccessLevel for" << childId << ":" << accessLevel;
                                    m_model->updateAccessLevel(childId, accessLevel);
                                    varNode->deleteLater();
                                }
                            });

                    varNode->readAttributes(QOpcUa::NodeAttribute::AccessLevel);
                }

                // Hand results back to FlatTreeModel.
                // nullptr parentNode means root level — FlatTreeModel handles it.
                m_model->onChildrenLoaded(parentNode, result);

                opcNode->deleteLater();
            });

    opcNode->browse(QOpcUaBrowseRequest{});
}
