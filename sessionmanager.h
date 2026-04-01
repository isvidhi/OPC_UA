#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <QObject>

class OpcUaClient;
class NodeBrowser;
class NodeReader;
class NodeMonitor;
class FlatTreeModel;
class NodeWriter;

class SessionManager : public QObject
{
    Q_OBJECT

public:
    explicit SessionManager(const QString &serverUrl, QObject *parent = nullptr);
    ~SessionManager();

    OpcUaClient   *client()        const;
    NodeBrowser   *browser()       const;
    NodeReader    *reader()        const;
    NodeMonitor   *monitor()       const;
    FlatTreeModel *flatTreeModel() const;
    QString        serverUrl()     const;
    NodeWriter *writer() const;

private:
    OpcUaClient   *m_client        = nullptr;
    NodeBrowser   *m_browser       = nullptr;
    NodeReader    *m_reader        = nullptr;
    NodeMonitor   *m_monitor       = nullptr;
    FlatTreeModel *m_flatTreeModel = nullptr;
    QString        m_serverUrl;
    NodeWriter *m_writer = nullptr;
};

#endif // SESSIONMANAGER_H
