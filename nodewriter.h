// #ifndef NODEWRITER_H
// #define NODEWRITER_H

// #include <QObject>
// #include <QOpcUaNode>
// #include <QOpcUaClient>
// #include <QVariant>

// class OpcUaClient;

// class NodeWriter : public QObject
// {
//     Q_OBJECT
// public:
//     explicit NodeWriter( OpcUaClient *client,QObject *parent = nullptr);
//     ~NodeWriter();

// public slots:
//     void wirteNode();

// signals:
//     void writeFinished();

// private:
//     OpcUaClient *m_opcUaClient = nullptr;
//     QOpcUaNode *m_crrentNode = nullptr;
//     QString m_lastNodeId;
// };

// #endif // NODEWRITER_H
