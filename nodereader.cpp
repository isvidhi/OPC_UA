#include "nodereader.h"
#include "opcuaclient.h"
#include <QDebug>
#include <QVariant>

NodeReader::NodeReader(OpcUaClient *client, QObject *parent)
    : QObject(parent), m_opcUaClient(client)
{
}

NodeReader::~NodeReader() {}

QString NodeReader::lastValue() const
{
    return m_lastValue;
}

QString NodeReader::lastNodeId() const
{
    return m_lastNodeId;
}

void NodeReader::readNode(const QString &nodeId)
{
    QOpcUaClient *client = m_opcUaClient->client();

    if (!client) {
        qDebug() << "No client available for reading!";
        return;
    }

    // clean up previous node
    if (m_currentNode) {
        delete m_currentNode;
        m_currentNode = nullptr;
    }

    m_lastNodeId = nodeId;

    m_currentNode = client->node(nodeId);

    if (!m_currentNode) {
        qDebug() << "Could not create node for:" << nodeId;
        return;
    }

    // when attribute is read, this will run
    connect(m_currentNode, &QOpcUaNode::attributeUpdated, this,
            [this](QOpcUa::NodeAttribute attr, QVariant value) {
                qDebug() << "attributeUpdated fired!";
                qDebug() << "attr:" << attr;
                qDebug() << "value:" << value;
                if (attr == QOpcUa::NodeAttribute::Value) {
                    m_lastValue = value.toString();
                    qDebug() << "Value read:" << m_lastValue << "for:" << m_lastNodeId;
                    emit readFinished(m_lastNodeId, m_lastValue);
                }
            });

    // request the value from server
    m_currentNode->readAttributes(QOpcUa::NodeAttribute::Value);
}
