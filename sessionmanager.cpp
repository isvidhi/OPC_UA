#include "sessionmanager.h"
#include "opcuaclient.h"
#include "nodebrowser.h"
#include "nodereader.h"
#include "nodemonitor.h"
#include "flattreemodel.h"
#include "nodewriter.h"

SessionManager::SessionManager(const QString &serverUrl, QObject *parent)
    : QObject(parent), m_serverUrl(serverUrl)
{
    m_client        = new OpcUaClient(serverUrl, this);
    m_flatTreeModel = new FlatTreeModel(this);
    m_browser       = new NodeBrowser(m_client, this);

    // Wire browser → model. NodeBrowser calls m_flatTreeModel->onChildrenLoaded()
    // directly — no intermediate TreeNodeModel needed.
    m_browser->setModel(m_flatTreeModel);

    // Wire model → browser. FlatTreeModel calls m_browser->browseNode()
    // when a node is expanded for the first time.
    m_flatTreeModel->setBrowser(m_browser);

    m_reader  = new NodeReader(m_client, this);
    m_monitor = new NodeMonitor(m_client, this);
    m_writer = new NodeWriter(m_client, this);
}

SessionManager::~SessionManager() {}

OpcUaClient   *SessionManager::client()        const { return m_client; }
NodeBrowser   *SessionManager::browser()       const { return m_browser; }
NodeReader    *SessionManager::reader()        const { return m_reader; }
NodeMonitor   *SessionManager::monitor()       const { return m_monitor; }
FlatTreeModel *SessionManager::flatTreeModel() const { return m_flatTreeModel; }
QString        SessionManager::serverUrl()     const { return m_serverUrl; }
NodeWriter *SessionManager::writer() const { return m_writer; }
