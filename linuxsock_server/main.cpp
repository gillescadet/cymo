//Gilles Cadet (September 2009)

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdlib.h>

#define SERVER_PORT 7777

int main()
{
	int s = socket(AF_INET, SOCK_STREAM, 0);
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
		socklen_t sizeof_sin = sizeof(sockaddr_in);
		int client_socket = accept(s, reinterpret_cast<sockaddr *>(&client_sin), &sizeof_sin);
		printf("Connection Accepted\n");
		close(client_socket);	
	}	
	return 0;
}
