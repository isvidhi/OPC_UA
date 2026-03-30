#ifndef OPCUACLIENT_H
#define OPCUACLIENT_H

#include <QObject>
#include <QOpcUaClient>
#include <QOpcUaProvider>
#include <QOpcUaEndpointDescription>
#include <QOpcUaUserTokenPolicy>

class OpcUaClient : public QObject
{
    Q_OBJECT

public:
    explicit OpcUaClient(const QString &serverUrl, QObject *parent = nullptr);
    ~OpcUaClient();

    // NodeBrowser and NodeReader will call this to get the client
    QOpcUaClient *client() const;

    bool isConnected() const;

public slots:
    void connectToServer();
    void disconnectFromServer();

signals:
    void connectedChanged(bool connected);

private:
    QOpcUaClient   *m_client   = nullptr;
    QOpcUaProvider *m_provider = nullptr;
    QString m_serverUrl;
    bool m_connected = false;
};

#endif // OPCUACLIENT_H
