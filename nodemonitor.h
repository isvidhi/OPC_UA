#ifndef NODEMONITOR_H
#define NODEMONITOR_H

#include <QObject>
#include <QOpcUaClient>
#include <QOpcUaNode>
#include <QOpcUaMonitoringParameters>
#include <QMap>

class OpcUaClient;

class NodeMonitor : public QObject
{
    Q_OBJECT

public:
    explicit NodeMonitor(OpcUaClient *client, QObject *parent = nullptr);
    ~NodeMonitor();

public slots:
    void subscribeNode(const QString &nodeId);
    void unsubscribeNode(const QString &nodeId);
    void unsubscribeAll();

signals:
    void valueChanged(const QString &nodeId, const QString &value);

private:
    OpcUaClient *m_opcUaClient = nullptr;

    // we keep a map of nodeId -> QOpcUaNode
    // so we can manage multiple subscriptions at once
    QMap<QString, QOpcUaNode*> m_monitoredNodes;
};

#endif // NODEMONITOR_H

