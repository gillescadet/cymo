#include "test_raknet.h"

//#include "cymo_net_manager.h"

#include <stdio.h>

#include <QInputDialog>
#include <QUrl>

#include "RakNetworkFactory.h"
#include "RakNetStatistics.h"
#include "MessageIdentifiers.h"

#define MAX_CLIENTS 10
#define SERVER_PORT 60000

static test_raknet *_w = NULL;

static void print_message(RPCParameters *rpcParameters)
{
	//qDebug("Hello World!");
	qDebug((char *)rpcParameters->input);
	if (_w->is_server())
		_w->peer()->RPC("print_message", (const char*)rpcParameters->input, rpcParameters->numberOfBitsOfData, HIGH_PRIORITY, RELIABLE_ORDERED, 0, rpcParameters->sender, false, 0, UNASSIGNED_NETWORK_ID, 0);
		//_w->peer()->RPC("print_message", (const char*)rpcParameters->input, rpcParameters->numberOfBitsOfData, HIGH_PRIORITY, RELIABLE_ORDERED, 0, rpcParameters->sender, true, 0, UNASSIGNED_NETWORK_ID, 0);
}

test_raknet::test_raknet(QWidget *parent, Qt::WFlags flags) : 
QMainWindow(parent, flags),
_peer(NULL)
{
	ui.setupUi(this);
	_w = this;
	CYMO::NetManager *nm = CYMO::NetManager::instance();
}

test_raknet::~test_raknet()
{
	if (_peer) RakNetworkFactory::DestroyRakPeerInterface(_peer);
}

void test_raknet::initialise(bool is_server)
{
	_is_server = is_server;
	_peer = RakNetworkFactory::GetRakPeerInterface();
	if (is_server) {
		check("Starting the server", _peer->Startup(MAX_CLIENTS, 30, &SocketDescriptor(SERVER_PORT, 0), 1));		
		// We need to let the server accept incoming connections from the clients
		_peer->SetMaximumIncomingConnections(MAX_CLIENTS);
	}
	else {
		const QString ip("127.0.0.1");
		check("Starting the client", _peer->Startup(1, 30, &SocketDescriptor(), 1));
		check("Connecting to server", _peer->Connect(ip.toAscii(), SERVER_PORT, 0, 0));
	}
	REGISTER_STATIC_RPC(_peer, print_message);
	startTimer(50);
}

void test_raknet::check(const QString log_message, bool value)
{
	if (value) 
		log(log_message + "... OK");
	else 
		log(log_message + "... ERROR");
}

void test_raknet::log(const QString log_message)
{
	ui.memo->append(log_message);
}
void test_raknet::on_infoButton_clicked(bool clicked)
{
	log("Local IP: " + QString::fromAscii(_peer->GetLocalIP(0)));
	log("GUID: " + QString::fromAscii(_peer->GetGuidFromSystemAddress(UNASSIGNED_SYSTEM_ADDRESS).ToString()));
	log("MTU size: " + QString().number(_peer->GetMTUSize(UNASSIGNED_SYSTEM_ADDRESS)));	
	char str[4096];
	StatisticsToString(_peer->GetStatistics(UNASSIGNED_SYSTEM_ADDRESS), str, 2);
	log("Statistics: " + QString::fromAscii(str));
}

void test_raknet::on_sendButton_clicked(bool clicked)
{
	QString str = ui.textEdit->text();
	_peer->RPC("print_message", str.toAscii(), (str.size()+1)*8, HIGH_PRIORITY, RELIABLE_ORDERED, 0, UNASSIGNED_SYSTEM_ADDRESS, true, 0, UNASSIGNED_NETWORK_ID, 0);
}

void test_raknet::on_parseButton_clicked(bool clicked)
{
	QUrl url(ui.textEdit->text());
	log("For url : " + url.toString());
	log(" - scheme : " + url.scheme());	
	log(" - user : " + url.userName());
	log(" - password : " + url.password());
	log(" - host : " + url.host());
	log(" - path : " + url.path());
	log(" - port : " + QString().number(url.port()));
}

void test_raknet::timerEvent(QTimerEvent *event)
{
	Packet *packet = _peer->Receive();
	if (packet)
	{
		switch (packet->data[0])
		{
		case ID_REMOTE_DISCONNECTION_NOTIFICATION:
			log("Another client has disconnected.");
			break;
		case ID_REMOTE_CONNECTION_LOST:
			log("Another client has lost the connection.");
			break;
		case ID_REMOTE_NEW_INCOMING_CONNECTION:
			log("Another client has connected.");
			break;
		case ID_CONNECTION_REQUEST_ACCEPTED: {
			log("Our connection request has been accepted.");
			break;
											 }
		case ID_NEW_INCOMING_CONNECTION:
			log("A connection is incoming.");
			break;
		case ID_NO_FREE_INCOMING_CONNECTIONS:
			log("The server is full.");
			break;
		case ID_DISCONNECTION_NOTIFICATION:
			if (_is_server){
				log("A client has disconnected.");
			} else {
				log("We have been disconnected.");
			}
			break;
		case ID_CONNECTION_LOST:
			if (_is_server){
				log("A client lost the connection.");
			} else {
				log("Connection lost.");
			}
			break;
		default:
			log("Message with identifier " + QString().number(packet->data[0]) + " has arrived.");
			break;
		}

		_peer->DeallocatePacket(packet);
	}
}