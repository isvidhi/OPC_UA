#include "findserver.h"
#include <QDebug>

FindServer::FindServer(QObject *parent) : QObject(parent)
{
    // create the provider - it loads the open62541 backend
    m_provider = new QOpcUaProvider(this);

    // create the client using the first available backend
    m_client = m_provider->createClient(m_provider->availableBackends()[0]);

    if (!m_client) {
        qDebug() << "Failed to create OPC UA client!";
        return;
    }

    // listen for state changes (connected, disconnected etc.)
    connect(m_client, &QOpcUaClient::stateChanged, this, [this](QOpcUaClient::ClientState state) {
        if (state == QOpcUaClient::Connected) {
            qDebug() << "Connected to server!";
            m_connected = true;
        } else if (state == QOpcUaClient::Disconnected) {
            qDebug() << "Disconnected from server!";
            m_connected = false;
        }
        emit connectedChanged();
    });
}

bool FindServer::isConnected() const
{
    return m_connected;
}

void FindServer::connectToServer()
{
    if (!m_client) return;

    // put your Prosys server URL here
    QString url = "opc.tcp://localhost:53530/OPCUA/SimulationServer";
    QOpcUaEndpointDescription endpoint;
    endpoint.setEndpointUrl(url);
    endpoint.setSecurityPolicy("http://opcfoundation.org/UA/SecurityPolicy#None");

    // add anonymous login token
    QOpcUaUserTokenPolicy token;
    token.setTokenType(QOpcUaUserTokenPolicy::TokenType::Anonymous);
    endpoint.setUserIdentityTokens({token});

    m_client->connectToEndpoint(endpoint);
}

void FindServer::disconnectFromServer()
{
    if (!m_client) return;
    m_client->disconnectFromEndpoint();
}

void FindServer::browseNodes()
{
    if (!m_client) return;

    // clear old list first
    m_nodeList.clear();

    // start browsing from the Objects folder (ns=0;i=85 is standard)
    m_rootNode = m_client->node(QOpcUa::namespace0Id(QOpcUa::NodeIds::Namespace0::ObjectsFolder));
    qDebug() << *m_rootNode;

    if (!m_rootNode) {
        qDebug() << "Could not get root node!";
        return;
    }

    // when browse results come back, this will run
    connect(m_rootNode, &QOpcUaNode::browseFinished, this,
            [this](QList<QOpcUaReferenceDescription> children, QOpcUa::UaStatusCode status) {

                if (status != QOpcUa::Good) {
                    qDebug() << "Browse failed!";
                    return;
                }

                qDebug() << "Total nodes found:" << children.size();

                // loop through each child node
                for (const QOpcUaReferenceDescription &child : children)
                {
                    // qDebug() << "Raw nodeId:" << child.targetNodeId().nodeId();
                    QString nodeId   = child.targetNodeId().nodeId();
                    if (nodeId.isEmpty()) continue;
                    QString name     = child.displayName().text();

                    QString dataType = child.nodeClass() == QOpcUa::NodeClass::Variable ? "Variable" : "Object";
                    // format it nicely for display
                    QString entry = name + "  |  " + nodeId + "  |  " + dataType;
                    qDebug() << "entry:" << entry;
                    m_nodeList.append(entry);
                }

                qDebug() << "nodeList size before emit:" << m_nodeList.size();

                emit nodeListChanged();
            });

    // start the actual browse request
    QOpcUaBrowseRequest request;
    m_rootNode->browse(request);
}

QStringList FindServer::nodeList() const
{
    return m_nodeList;
}
