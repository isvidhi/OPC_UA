#ifndef OPCUAMANAGER_H
#define OPCUAMANAGER_H

#include <QObject>
#include <QStringList>
#include <QQmlEngine>
#include "flattreemodel.h"
#include "sessionmanager.h"

class OpcUaManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QStringList serverList     READ serverList     NOTIFY serverListChanged)
    Q_PROPERTY(QString     lastNodeId     READ lastNodeId     NOTIFY readResultChanged)
    Q_PROPERTY(QString     lastValue      READ lastValue      NOTIFY readResultChanged)
    Q_PROPERTY(bool        connected      READ isConnected    NOTIFY connectedChanged)
    Q_PROPERTY(int         currentSession READ currentSession NOTIFY currentSessionChanged)
    Q_PROPERTY(QStringList subscribedList READ subscribedList NOTIFY subscribedListChanged)
    Q_PROPERTY(QObject*    flatTreeModel  READ flatTreeModel  NOTIFY flatTreeModelChanged)

public:
    explicit OpcUaManager(QObject *parent = nullptr);
    ~OpcUaManager();

    QStringList serverList()    const;
    QString     lastNodeId()    const;
    QString     lastValue()     const;
    bool        isConnected()   const;
    int         currentSession() const;
    QStringList subscribedList() const;
    Q_INVOKABLE QObject *flatTreeModel() const;

public slots:
    void addSession(const QString &serverUrl);
    void removeSession(int index);
    void selectSession(int index);
    void connectSession();
    void disconnectSession();
    void browseSession();
    void readNode(const QString &nodeId);
    void subscribeNode(const QString &nodeId);
    void unsubscribeNode(const QString &nodeId);
    void writeNode(const QString &nodeId, const QString &value);

signals:
    void serverListChanged();
    void readResultChanged();
    void connectedChanged();
    void currentSessionChanged();
    void subscribedListChanged();
    void liveValueChanged(const QString &nodeId, const QString &value);
    void flatTreeModelChanged();
    void writeResultChanged(const QString &nodeId, bool success);
private:
    SessionManager *currentSessionManager() const;

    QList<SessionManager*> m_sessions;
    QStringList m_serverList;
    QString     m_lastNodeId;
    QString     m_lastValue;
    int         m_currentSession = -1;
    QStringList m_subscribedList;
    QMap<QString, QString> m_liveValues;
    FlatTreeModel m_treeModel;
};

#endif // OPCUAMANAGER_H
