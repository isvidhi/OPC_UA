#include "nodewriter.h"
#include "opcuaclient.h"
#include <QDebug>
#include <QOpcUaNode>

NodeWriter::NodeWriter(OpcUaClient *client, QObject *parent)
    : QObject(parent), m_opcUaClient(client)
{
}

NodeWriter::~NodeWriter()
{
    if (m_currentNode) {
        delete m_currentNode;
        m_currentNode = nullptr;
    }
}

// Public entry point

void NodeWriter::writeNode(const QString &nodeId, const QString &value)
{
    if (!m_opcUaClient->client()) {
        qDebug() << "NodeWriter: no client!";
        return;
    }

    m_lastNodeId = nodeId;
    qDebug() << "NodeWriter: reading datatype for:" << nodeId;
    readDataType(nodeId, value);
}

// Step 1: Read DataType attribute

void NodeWriter::readDataType(const QString &nodeId, const QString &value)
{
    QOpcUaClient *client = m_opcUaClient->client();

    // clean up previous node
    if (m_currentNode) {
        delete m_currentNode;
        m_currentNode = nullptr;
    }

    m_currentNode = client->node(nodeId);

    if (!m_currentNode) {
        qDebug() << "NodeWriter: could not get node:" << nodeId;
        emit writeError(nodeId, "Could not get node");
        return;
    }

    // when datatype attribute comes back, this fires
    connect(m_currentNode, &QOpcUaNode::attributeUpdated, this,
            [this, nodeId, value](QOpcUa::NodeAttribute attr, QVariant attrValue) {
                if (attr == QOpcUa::NodeAttribute::DataType) {
                    QString dataTypeId = attrValue.toString();
                    qDebug() << "NodeWriter: datatype for" << nodeId << "is:" << dataTypeId;

                    // step 2 — now write with correct type
                    writeWithType(nodeId, value, dataTypeId);
                }
            });

    // request DataType attribute
    m_currentNode->readAttributes(QOpcUa::NodeAttribute::DataType);
}

// Step 2: Convert and Write

void NodeWriter::writeWithType(const QString &nodeId,
                               const QString &value,
                               const QString &dataTypeId)
{
    if (!m_currentNode) {
        emit writeError(nodeId, "Node not available");
        return;
    }

    // convert string value to correct QVariant type
    QVariant convertedValue = convertValue(value, dataTypeId);

    qDebug() << "NodeWriter: writing" << convertedValue
             << "type:" << convertedValue.typeName()
             << "to:" << nodeId;

    // when write finishes, this fires
    connect(m_currentNode, &QOpcUaNode::attributeWritten, this,
            [this, nodeId](QOpcUa::NodeAttribute attr,
                           QOpcUa::UaStatusCode status) {
                if (attr == QOpcUa::NodeAttribute::Value) {
                    bool success = (status == QOpcUa::Good);
                    qDebug() << "NodeWriter: write"
                             << (success ? "succeeded" : "failed")
                             << "for:" << nodeId;
                    emit writeFinished(nodeId, success);
                }
            });

    // write the value
    m_currentNode->writeAttribute(QOpcUa::NodeAttribute::Value, convertedValue);
}

// Convert string to correct QVariant type

QVariant NodeWriter::convertValue(const QString &value, const QString &dataTypeId)
{
    // OPC UA standard datatype node ids
    // ns=0;i=X where X is the type number

    if (dataTypeId == "ns=0;i=1")  // Boolean
        return QVariant(value.toLower() == "true" || value == "1");

    if (dataTypeId == "ns=0;i=2"   // SByte
        || dataTypeId == "ns=0;i=3"   // Byte
        || dataTypeId == "ns=0;i=4"   // Int16
        || dataTypeId == "ns=0;i=5"   // UInt16
        || dataTypeId == "ns=0;i=6")  // Int32
        return QVariant(value.toInt());

    if (dataTypeId == "ns=0;i=7")  // UInt32
        return QVariant(value.toUInt());

    if (dataTypeId == "ns=0;i=8")  // Int64
        return QVariant(value.toLongLong());

    if (dataTypeId == "ns=0;i=9")  // UInt64
        return QVariant(value.toULongLong());

    if (dataTypeId == "ns=0;i=10") // Float
        return QVariant(value.toFloat());

    if (dataTypeId == "ns=0;i=11") // Double
        return QVariant(value.toDouble());

    if (dataTypeId == "ns=0;i=12") // String
        return QVariant(value);

    // default — send as string and let server handle it
    qDebug() << "NodeWriter: unknown datatype" << dataTypeId
             << "sending as string";
    return QVariant(value);
}
