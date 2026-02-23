//Gilles Cadet (September 2009)

#include <stdio.h>
#include <stdlib.h>

#pragma comment(lib, "ws2_32.lib")

#include <winsock2.h>
#include <ws2tcpip.h>

#define SERVER_PORT 7777

int main()
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2,0), &wsaData) != 0) printf("WSAStartup failed\n");
	SOCKET s = INVALID_SOCKET;
	s = socket(AF_INET, SOCK_STREAM, 0);
	sockaddr_in sin;
	sin.sin_addr.s_addr = INADDR_ANY;
	sin.sin_family = AF_INET;
	sin.sin_port = htons(SERVER_PORT);
	memset(sin.sin_zero, 0, 8);
	bind(s, (struct sockaddr *)&sin, sizeof(sockaddr_in));
	listen(s, 5);
	while(1) {
		printf("Server waiting\n");
		sockaddr_in client_sin;
		int sizeof_sin = sizeof(sockaddr_in);
		SOCKET client_socket = accept(s, reinterpret_cast<sockaddr *>(&client_sin), &sizeof_sin);
		printf("Connection Accepted\n");
		closesocket(client_socket);	
	}	
	WSACleanup();
	return 0;
}