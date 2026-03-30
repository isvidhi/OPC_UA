#include "opcuaclient.h"
#include <QDebug>

OpcUaClient::OpcUaClient(const QString &serverUrl, QObject *parent)
    : QObject(parent), m_serverUrl(serverUrl)
{
    m_provider = new QOpcUaProvider(this);

    if (m_provider->availableBackends().isEmpty()) {
        qDebug() << "No OPC UA backend available!";
        return;
    }

    m_client = m_provider->createClient(m_provider->availableBackends()[0]);

    if (!m_client) {
        qDebug() << "Failed to create OPC UA client!";
        return;
    }

    connect(m_client, &QOpcUaClient::stateChanged, this,
            [this](QOpcUaClient::ClientState state) {
                if (state == QOpcUaClient::Connected) {
                    qDebug() << "Connected to:" << m_serverUrl;
                    m_connected = true;
                } else if (state == QOpcUaClient::Disconnected) {
                    qDebug() << "Disconnected from:" << m_serverUrl;
                    m_connected = false;
                }
                emit connectedChanged(m_connected);
            });
}

OpcUaClient::~OpcUaClient() {}

QOpcUaClient *OpcUaClient::client() const
{
    return m_client;
}

bool OpcUaClient::isConnected() const
{
    return m_connected;
}

void OpcUaClient::connectToServer()
{
    if (!m_client) return;

    QOpcUaEndpointDescription endpoint;
    endpoint.setEndpointUrl(m_serverUrl);
    endpoint.setSecurityPolicy("http://opcfoundation.org/UA/SecurityPolicy#None");

    QOpcUaUserTokenPolicy token;
    token.setTokenType(QOpcUaUserTokenPolicy::TokenType::Anonymous);
    endpoint.setUserIdentityTokens({token});

    m_client->connectToEndpoint(endpoint);
}

void OpcUaClient::disconnectFromServer()
{
    if (!m_client) return;
    m_client->disconnectFromEndpoint();
}
