#ifndef NODEREADER_H
#define NODEREADER_H

#include <QObject>
#include <QOpcUaNode>
#include <QOpcUaClient>

class OpcUaClient;

class NodeReader : public QObject
{
    Q_OBJECT

public:
    explicit NodeReader(OpcUaClient *client, QObject *parent = nullptr);
    ~NodeReader();

    QString lastValue() const;
    QString lastNodeId() const;

public slots:
    void readNode(const QString &nodeId);

signals:
    void readFinished(const QString &nodeId, const QString &value);

private:
    OpcUaClient  *m_opcUaClient  = nullptr;
    QOpcUaNode   *m_currentNode  = nullptr;
    QString       m_lastValue;
    QString       m_lastNodeId;
};

#endif // NODEREADER_H
