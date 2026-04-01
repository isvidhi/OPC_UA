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

    connect(m_client, &QOpcUaClient::endpointsRequestFinished, this,
            [](QList<QOpcUaEndpointDescription> endpoints, QOpcUa::UaStatusCode status) {

                qDebug()
                         << "status:" << status
                         << "count:" << endpoints.size();

                for (int i = 0; i < endpoints.size(); i++) {
                    const QOpcUaEndpointDescription &ep = endpoints[i];
                    qDebug() << "\n[Endpoint" << i << "]"
                             << "\nendpointUrl:"          << ep.endpointUrl()
                             << "\nsecurityPolicy:"       << ep.securityPolicy()
                             << "\nsecurityMode:"         << ep.securityMode()
                             << "\ntransportProfileUri:"  << ep.transportProfileUri()
                             << "\nserverAppName:"        << ep.server().applicationName().text()
                             << "\nserverAppUri:"         << ep.server().applicationUri()
                             << "\nserverProductUri:"     << ep.server().productUri()
                             << "\nserverGatewayUri:"     << ep.server().gatewayServerUri()
                             << "\nserverDiscoveryUrls:"  << ep.server().discoveryUrls()
                             << "\nserverAppType:"        << ep.server().applicationType()
                             << "\nserverCertificate:"    << ep.serverCertificate().toHex()
                             << "\nuserTokenPolicies:";

                    for (const QOpcUaUserTokenPolicy &t : ep.userIdentityTokens()) {
                        qDebug() << "  token:"
                                 << "\n    policyId:"         << t.policyId()
                                 << "\n    tokenType:"         << t.tokenType()
                                 << "\n    issuedTokenType:"   << t.issuedTokenType()
                                 << "\n    issuerEndpointUrl:" << t.issuerEndpointUrl();
                    }
                }

            });

    connect(m_client, &QOpcUaClient::stateChanged, this,
            [this](QOpcUaClient::ClientState state) {
                if (state == QOpcUaClient::Connected) {
                    qDebug() << "Connected to:" << m_serverUrl;
                    m_connected = true;

                    // QOpcUaEndpointDescription ep = m_client->endpoint();
                    // qDebug() << "Server Endpoint Info";
                    // qDebug() << "Endpoint URL:     " << ep.endpointUrl();
                    // qDebug() << "Security Policy:  " << ep.securityPolicy();
                    // qDebug() << "Security Mode:    " << ep.securityMode();
                    // qDebug() << "Transport Profile:" << ep.transportProfileUri();
                    // qDebug() << "Server Name:      " << ep.server().applicationName().text();
                    // qDebug() << "Server URI:       " << ep.server().applicationUri();
                    // qDebug() << "Product URI:      " << ep.server().productUri();
                    // qDebug() << "Server Type:      " << ep.server().applicationType();
                    // qDebug() << "Token Policies:";
                    // for (const QOpcUaUserTokenPolicy &token : ep.userIdentityTokens()) {
                    //     qDebug() << "   - Type:" << token.tokenType()
                    //     << "Policy ID:" << token.policyId();
                    // }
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
    m_client->requestEndpoints(m_serverUrl);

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
