#ifndef FINDSERVER_H
#define FINDSERVER_H

#include <QObject>
#include <QOpcUaClient>
#include <QOpcUaProvider>
#include <qqmlintegration.h>

class FindServer : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)
    Q_PROPERTY(QStringList nodeList READ nodeList NOTIFY nodeListChanged)


public:
    explicit FindServer(QObject *parent = nullptr);

    bool isConnected() const;
    QOpcUaNode *m_rootNode = nullptr;
    QStringList m_nodeList;
    QStringList nodeList() const;

public slots:
    void connectToServer();
    void disconnectFromServer();
    void browseNodes();

signals:
    void connectedChanged();
    void nodeListChanged();

private:
    QOpcUaClient *m_client = nullptr;
    QOpcUaProvider *m_provider = nullptr;
    bool m_connected = false;


};

#endif // FINDSERVER_H
