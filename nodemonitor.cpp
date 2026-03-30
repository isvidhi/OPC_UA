#include "nodemonitor.h"
#include "opcuaclient.h"
#include <QDebug>

NodeMonitor::NodeMonitor(OpcUaClient *client, QObject *parent)
    : QObject(parent), m_opcUaClient(client)
{
}

NodeMonitor::~NodeMonitor()
{
    unsubscribeAll();
}

void NodeMonitor::subscribeNode(const QString &nodeId)
{
    QOpcUaClient *client = m_opcUaClient->client();

    if (!client) {
        qDebug() << "No client available for monitoring!";
        return;
    }

    // check if already subscribed
    if (m_monitoredNodes.contains(nodeId)) {
        qDebug() << "Already subscribed to:" << nodeId;
        return;
    }

    QOpcUaNode *node = client->node(nodeId);

    if (!node) {
        qDebug() << "Could not create node for:" << nodeId;
        return;
    }

    // when value changes server will push it here
    connect(node, &QOpcUaNode::dataChangeOccurred, this,
            [this, nodeId](QOpcUa::NodeAttribute attr, QVariant value) {
                if (attr == QOpcUa::NodeAttribute::Value) {
                    qDebug() << "Value changed:" << value << "for:" << nodeId;
                    emit valueChanged(nodeId, value.toString());
                }
            });

    // when monitoring starts, confirm it
    connect(node, &QOpcUaNode::enableMonitoringFinished, this,
            [nodeId](QOpcUa::NodeAttribute attr, QOpcUa::UaStatusCode status) {
                if (status == QOpcUa::Good)
                    qDebug() << "Monitoring enabled for:" << nodeId;
                else
                    qDebug() << "Monitoring failed for:" << nodeId;
            });

    // set monitoring interval to 500ms
    QOpcUaMonitoringParameters params(500);
    node->enableMonitoring(QOpcUa::NodeAttribute::Value, params);

    // store node so we can unsubscribe later
    m_monitoredNodes.insert(nodeId, node);
}

void NodeMonitor::unsubscribeNode(const QString &nodeId)
{
    if (!m_monitoredNodes.contains(nodeId)) return;

    QOpcUaNode *node = m_monitoredNodes.value(nodeId);

    // disable monitoring on server side
    node->disableMonitoring(QOpcUa::NodeAttribute::Value);
    node->deleteLater();

    m_monitoredNodes.remove(nodeId);
    qDebug() << "Unsubscribed from:" << nodeId;
}

void NodeMonitor::unsubscribeAll()
{
    for (const QString &nodeId : m_monitoredNodes.keys()) {
        unsubscribeNode(nodeId);
    }
}
