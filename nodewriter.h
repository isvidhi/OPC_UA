#ifndef NODEWRITER_H
#define NODEWRITER_H

#include <QObject>
#include <QOpcUaNode>
#include <QOpcUaClient>
#include <QVariant>

class OpcUaClient;

class NodeWriter : public QObject
{
    Q_OBJECT

public:
    explicit NodeWriter(OpcUaClient *client, QObject *parent = nullptr);
    ~NodeWriter();

public slots:
    void writeNode(const QString &nodeId, const QString &value);

signals:
    void writeFinished(const QString &nodeId, bool success);
    void writeError(const QString &nodeId, const QString &error);

private:
    // step 1 — read datatype of node
    void readDataType(const QString &nodeId, const QString &value);

    // step 2 — convert string to correct type and write
    void writeWithType(const QString &nodeId,
                       const QString &value,
                       const QString &dataTypeId);

    // converts OPC UA datatype id to correct QVariant
    QVariant convertValue(const QString &value, const QString &dataTypeId);

    OpcUaClient  *m_opcUaClient  = nullptr;
    QOpcUaNode   *m_currentNode  = nullptr;
    QString       m_lastNodeId;
};

#endif // NODEWRITER_H
