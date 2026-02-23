#include <stdio.h>
#include <stdlib.h>

#pragma comment(lib, "ws2_32.lib")

#include <winsock2.h>
#include <ws2tcpip.h>

#define SERVER_PORT 7777
#define SERVER_IP "192.168.1.67"

int main(int argc, char* argv[])
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2,0), &wsaData) != 0) printf("WSAStartup failed\n");
	SOCKET s = INVALID_SOCKET;
	s = socket(AF_INET, SOCK_STREAM, 0);
	sockaddr_in sin;
	sin.sin_addr.s_addr = inet_addr(SERVER_IP);
	sin.sin_family = AF_INET;
	sin.sin_port = htons(SERVER_PORT);
	memset(sin.sin_zero, 0, 8);
	if (connect(s, reinterpret_cast<sockaddr *>(&sin), sizeof(sockaddr_in)) < 0) {
		printf("WSA Last Error : %d\n", WSAGetLastError());
		closesocket(s);		
		s = INVALID_SOCKET;		
	}
	if (s == INVALID_SOCKET) {
		printf("Unable to connect to server!\n");
		WSACleanup();		
		return 1;	
	}
	printf("Connection Accepted\n");
	shutdown(s, SD_SEND);
	closesocket(s);
	WSACleanup();
	return 0;
}