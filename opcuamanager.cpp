#include "opcuamanager.h"
#include "opcuaclient.h"
#include "nodereader.h"
#include "nodemonitor.h"
#include "flattreemodel.h"
#include "nodewriter.h"
#include <QDebug>

OpcUaManager::OpcUaManager(QObject *parent) : QObject(parent) {}

OpcUaManager::~OpcUaManager() { qDeleteAll(m_sessions); }

// ── Getters ───────────────────────────────────────────────────────────────────

QStringList OpcUaManager::serverList()    const { return m_serverList; }
QString     OpcUaManager::lastNodeId()    const { return m_lastNodeId; }
QString     OpcUaManager::lastValue()     const { return m_lastValue; }
int         OpcUaManager::currentSession() const { return m_currentSession; }
QStringList OpcUaManager::subscribedList() const { return m_subscribedList; }

bool OpcUaManager::isConnected() const
{
    SessionManager *s = currentSessionManager();
    return s ? s->client()->isConnected() : false;
}

QObject *OpcUaManager::flatTreeModel() const
{
    SessionManager *s = currentSessionManager();
    return s ? s->flatTreeModel() : nullptr;
}

// ── Helper ────────────────────────────────────────────────────────────────────

SessionManager *OpcUaManager::currentSessionManager() const
{
    if (m_currentSession < 0 || m_currentSession >= m_sessions.size())
        return nullptr;
    return m_sessions[m_currentSession];
}

// ── Session management ────────────────────────────────────────────────────────

void OpcUaManager::addSession(const QString &serverUrl)
{
    SessionManager *session = new SessionManager(serverUrl, this);

    connect(session->client(), &OpcUaClient::connectedChanged,
            this, [this](bool) { emit connectedChanged(); });

    connect(session->reader(), &NodeReader::readFinished,
            this, [this, session](const QString &nodeId, const QString &value) {
                m_lastNodeId = nodeId;
                m_lastValue  = value;
                session->flatTreeModel()->updateNodeValue(nodeId, value);
                emit readResultChanged();
            });

    connect(session->monitor(), &NodeMonitor::valueChanged,
            this, [this, session](const QString &nodeId, const QString &value) {
                m_liveValues[nodeId] = value;
                m_subscribedList.clear();
                for (const QString &id : m_liveValues.keys())
                    m_subscribedList.append(id + "  →  " + m_liveValues[id]);
                session->flatTreeModel()->updateNodeValue(nodeId, value);
                emit subscribedListChanged();
                emit liveValueChanged(nodeId, value);
            });

    // listen for write finished
    connect(session->writer(), &NodeWriter::writeFinished,
            this, [this, session](const QString &nodeId, bool success) {
                qDebug() << "OpcUaManager: write"
                         << (success ? "succeeded" : "failed")
                         << "for:" << nodeId;

        session->flatTreeModel()->updateWriteStatus(nodeId, success);
        emit writeResultChanged(nodeId, success);
            });

    // listen for write error
    connect(session->writer(), &NodeWriter::writeError,
            this, [this](const QString &nodeId, const QString &error) {
                qDebug() << "OpcUaManager: write error for:" << nodeId << error;
                emit writeResultChanged(nodeId, false);
            });

    m_sessions.append(session);
    m_serverList.append(serverUrl);
    emit serverListChanged();

    if (m_sessions.size() == 1)
        selectSession(0);
}

void OpcUaManager::removeSession(int index)
{
    if (index < 0 || index >= m_sessions.size()) return;
    delete m_sessions.takeAt(index);
    m_serverList.removeAt(index);
    emit serverListChanged();

    if (m_currentSession >= m_sessions.size()) {
        m_currentSession = m_sessions.size() - 1;
        emit currentSessionChanged();
        emit flatTreeModelChanged();
    }
}

void OpcUaManager::selectSession(int index)
{
    if (index < 0 || index >= m_sessions.size()) return;
    m_currentSession = index;
    emit currentSessionChanged();
    emit connectedChanged();
    emit flatTreeModelChanged();
}

// ── Actions ───────────────────────────────────────────────────────────────────

void OpcUaManager::connectSession()
{
    SessionManager *s = currentSessionManager();
    if (s) s->client()->connectToServer();
}

void OpcUaManager::disconnectSession()
{
    SessionManager *s = currentSessionManager();
    if (s) s->client()->disconnectFromServer();
}

void OpcUaManager::browseSession()
{
    // FlatTreeModel::browseRoot() resets state and kicks off NodeBrowser.
    // No signal chaining needed — it's all synchronous entry + async callback
    // within FlatTreeModel itself.
    SessionManager *s = currentSessionManager();
    if (s) s->flatTreeModel()->browseRoot();
}

void OpcUaManager::readNode(const QString &nodeId)
{
    SessionManager *s = currentSessionManager();
    if (s) s->reader()->readNode(nodeId);
}

void OpcUaManager::subscribeNode(const QString &nodeId)
{
    SessionManager *s = currentSessionManager();
    if (s) s->monitor()->subscribeNode(nodeId);
}

void OpcUaManager::unsubscribeNode(const QString &nodeId)
{
    SessionManager *s = currentSessionManager();
    if (!s) return;
    s->monitor()->unsubscribeNode(nodeId);
    m_liveValues.remove(nodeId);
    m_subscribedList.clear();
    for (const QString &id : m_liveValues.keys())
        m_subscribedList.append(id + "  →  " + m_liveValues[id]);
    emit subscribedListChanged();
}

void OpcUaManager::writeNode(const QString &nodeId, const QString &value)
{
    SessionManager *s = currentSessionManager();
    if (!s) return;
    s->writer()->writeNode(nodeId, value);
}
