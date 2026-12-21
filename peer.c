/* peer.c - main */

#include <sys/types.h>

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/socket.h>                                                                            
#include <netinet/in.h>
#include <arpa/inet.h>
                                                                                
#include <netdb.h>

#define	BUFSIZE 64
#define BUFLEN		256	/* buffer length */

#define	MSG		"Any Message \n"

//Sends onne messsage to the index server, and prints the reply and exits
/*------------------------------------------------------------------------
 * main - UDP client for TIME service that prints the resulting time
 *------------------------------------------------------------------------
 */
int
main(int argc, char **argv)
{
	 FILE* fptr;
	int 	sd, new_sd, client_len, tcp_port, i;
	struct	sockaddr_in server, client;
	char	*host = "localhost";
	char	port_download [7];
	char client_port[7];
	int port = 3000;
	int new_port;
	char content[100];
	char new_content[100];
	char new_host[10];
	char	now[100];		/* 32-bit integer to hold time	*/ 
	char quit[100];
	char peerName[11];
	fd_set rfds, afds;
	char contentName[11];
	struct hostent	*phe;	/* pointer to host information entry	*/
	struct sockaddr_in sin;	/* an Internet endpoint address		*/
	int	s, n, type;	/* socket descriptor and socket type	*/

	struct	hostent		*hp;
	

	struct peer {
		char peer_name[11]; //11 bytes to count for the null field at the very end.
		char content_name[11];
		int socket;
		int used;
	};

	struct peer socket_list[10];

	char  socket_type[2];
	int    bytes_to_read;
	
	char	 *bp, rbuf[BUFLEN], sbuf[BUFLEN], file[100], abuf[BUFLEN];

	switch (argc) {
	case 1:
		break;
	case 2:
		host = argv[1];
		break;
	case 3:
		host = argv[1];
		port = atoi(argv[2]);
		break;
	default:
		fprintf(stderr, "usage: UDPtime [host [port]]\n");
		exit(1);
	}

	memset(&sin, 0, sizeof(sin)); //SIN is server address
        sin.sin_family = AF_INET;                                                                
        sin.sin_port = htons(port);
                                                                                        
    /* Map host name to IP address, allowing for dotted decimal */
        if ( phe = gethostbyname(host) ){ //gethostbyname converts a name like local host into an IP address.
                memcpy(&sin.sin_addr, phe->h_addr, phe->h_length);
        }
        else if ( (sin.sin_addr.s_addr = inet_addr(host)) == INADDR_NONE )
		fprintf(stderr, "Can't get host entry \n");
                                                                                
    /* Allocate a socket */
        s = socket(AF_INET, SOCK_DGRAM, 0); //Creates a UDP socket, no bind because clients usually dont need a fixed port
        if (s < 0)
		fprintf(stderr, "Can't create socket \n");
	
                                                                                
    /* Connect the socket */
        if (connect(s, (struct sockaddr *)&sin, sizeof(sin)) < 0)
		fprintf(stderr, "Can't connect to %s %s \n", host, "Time");

		//printf("Enter the peer name for the client: ");
		//n = read(0, (char *)&peer_name, sizeof(peer_name));
		//memset(peerName, 0, sizeof(peerName));
		printf("Enter the name of your peer: \n");
		memset(sbuf, 0, sizeof(sbuf));
		n=read(0, peerName, 11);
        peerName[n-1]='\0';
		strncpy(sbuf + 1, peerName, 11);

		if (n < 0)
				fprintf(stderr, "Read failed\n");
		printf("Write the type that you will send: \n");

		memset(socket_list, 0, sizeof(socket_list));
		while(1){	/* get user message */
			FD_ZERO(&afds);
			//FD_SET(sd, &afds); /* Listening on a TCP socket */
			FD_SET(0, &afds); /* Listening on stdin */

			for (i = 0; i < 10; i++) {
				if (socket_list[i].used == 1) {
					FD_SET(socket_list[i].socket, &afds);
				}
			}

			memcpy(&rfds, &afds, sizeof(rfds));
			select(FD_SETSIZE, &rfds, NULL, NULL, NULL);
			if (FD_ISSET(0, &rfds)) {
				n = read(0, socket_type, sizeof(socket_type));
				if (n == 0) {
					break;
				}
			
			//if(FD_ISSET(sd, &rfds)){
			//	new_sd = accept(sd, (struct sockaddr *)&client, &client_len);
			

			socket_type[n-1]='\0';
			if (socket_type[0] == 'R') {
				/* Create a stream socket	*/	
			if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
				fprintf(stderr, "Can't create a socket\n");
				
			}

			/* Bind an address to the socket	*/
			bzero((char *)&server, sizeof(struct sockaddr_in));
			server.sin_family = AF_INET;
			server.sin_port = htons(0);
			server.sin_addr.s_addr = htonl(INADDR_ANY);
			if (bind(sd, (struct sockaddr *)&server, sizeof(server)) == -1){
				fprintf(stderr, "Can't bind name to socket\n");
				
			}

			/* queue up to 5 connect requests  */
			listen(sd, 5);
			client_len = sizeof(struct sockaddr_in);
			getsockname(sd, (struct sockaddr *) &server, &client_len);
			tcp_port = ntohs(server.sin_port);
			sprintf(sbuf+21, "%d", tcp_port);
			printf("%d\n",tcp_port);

			}
			else if (socket_type[0] == 'Q') {
			
				for (i=0;i<10;i++) {
					if (socket_list[i].used == 1) {
					strncpy(quit, "T", 1);
					strncpy(quit+1, socket_list[i].peer_name, 11);
					strncpy(quit+11, socket_list[i].content_name, 10);
					write(s, quit, 100);
					close(socket_list[i].socket);
					read(s, now, 100);
					write(1, now, n);
				}
			}
				exit(0);
				}

				

           strncpy(sbuf, socket_type, 1);

	  		

	  		printf("Enter the name of the content: \n");
	  		n=read(0, contentName, 11);
			contentName[n-1]='\0';
			strncpy(sbuf + 11, contentName, 10);
			
			write(s, sbuf, 100);
			n=read(s, now, 100);
			write(1, now, n);
	  		printf("\nWrite the type that you will send: \n");

			for (i=0; i<10;i++) {
				if (now[0] =='A' && socket_list[i].used == 0 && sbuf[0] == 'R') {
					socket_list[i].used = 1;
					strncpy(socket_list[i].peer_name, sbuf + 1, 10);
					strncpy(socket_list[i].content_name, sbuf + 11, 10);
					socket_list[i].socket = sd;
					break;
				}
			}

			

			if (now[0] == 'E' && sbuf[0] == 'R') {
				close(sd);
			}	
			if (sbuf[0] == 'S') {
				/* Create a stream socket	*/	
	if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
		fprintf(stderr, "Can't creat a socket\n");
	}
	bzero((char *)&server, sizeof(struct sockaddr_in)); //This clears everything to zero fiirst
	server.sin_family = AF_INET;
	strncpy(port_download, now + 22, 7);
	new_port = atoi(port_download);
	//printf("The port is: %d", port_download);
	server.sin_port = htons(new_port);
    strncpy(new_host, now + 12, 9);

	if (hp = gethostbyname(new_host)) 
	  bcopy(hp->h_addr, (char *)&server.sin_addr, hp->h_length);
	else if ( inet_aton(new_host, (struct in_addr *) &server.sin_addr) ){
	  fprintf(stderr, "Can't get server's address\n");
	
	}

	/* Connecting to the server */
	if (connect(sd, (struct sockaddr *)&server, sizeof(server)) == -1){
	  fprintf(stderr, "Can't connect \n");
	}
	else {
		strncpy(sbuf, "D", 1);
		strncpy(sbuf + 1, peerName, 10);
		strncpy(sbuf + 11, contentName, 10);
		write(sd, sbuf, 21);
		n=read(sd, abuf, 100);


		if (abuf[0] == 'C') {
			memset(sbuf, 'R', 1);
			fptr = fopen(contentName, "w");
			fwrite(abuf+1, sizeof(char), 100, fptr);
			fclose(fptr);
			close(sd);

			if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
				fprintf(stderr, "Can't create a socket\n");
				
			}

			/* Bind an address to the socket	*/
			bzero((char *)&server, sizeof(struct sockaddr_in));
			server.sin_family = AF_INET;
			server.sin_port = htons(0);
			server.sin_addr.s_addr = htonl(INADDR_ANY);
			if (bind(sd, (struct sockaddr *)&server, sizeof(server)) == -1){
				fprintf(stderr, "Can't bind name to socket\n");
				
			}

			/* queue up to 5 connect requests  */
			listen(sd, 5);
			client_len = sizeof(struct sockaddr_in);
			getsockname(sd, (struct sockaddr *) &server, &client_len);
			tcp_port = ntohs(server.sin_port);
			sprintf(sbuf+21, "%d", tcp_port);
			printf("%d\n",tcp_port);

			strncpy(sbuf + 11, contentName, 10);
			
			write(s, sbuf, 100);
			n=read(s, now, 100);
			write(1, now, n);
			for (i=0; i<10;i++) {
				if (now[0] =='A' && socket_list[i].used == 0 && sbuf[0] == 'R') {
					socket_list[i].used = 1;
					strncpy(socket_list[i].peer_name, sbuf + 1, 10);
					strncpy(socket_list[i].content_name, sbuf + 11, 10);
					socket_list[i].socket = sd;
					break;
				}
			}

			

			if (now[0] == 'E' && sbuf[0] == 'R') {
				close(sd);
			}	
			
		}


	}
			}
			for (i=0; i<10;i++) {
				if (socket_list[i].used == 1) {
					printf("%s\n", socket_list[i].content_name);
					printf("%s\n", socket_list[i].peer_name);
					printf("%d\n", socket_list[i].socket);
				}
			}
			memset(contentName, 0, sizeof(contentName));
			memset(now, 0, sizeof(now));
			memset(socket_type, 0, sizeof(socket_type));
	   }
	   for (i=0;i<10;i++) {
			if (FD_ISSET(socket_list[i].socket, &rfds) && socket_list[i].used == 1) {
				 client_len = sizeof(struct sockaddr_in);
				 new_sd = accept(socket_list[i].socket, (struct sockaddr *)&client, &client_len);
				 printf("Download Request for: %s\n", socket_list[i].content_name);
				 
				n = read(new_sd, rbuf, BUFLEN);
					if (rbuf[0] == 'D'){
						fptr = fopen(rbuf+11, "r");
						if (fptr == NULL) {
							perror("Error opening the file");
							strncpy(content, "E\nError opening the file", 20);
							write(new_sd, content, 99);
						}
						else {
						fread(file, sizeof(char), 100, fptr);
						fclose(fptr);
						strncpy(content, "C", 1);
						strncpy(content+1, file , 99);
						
						write(new_sd, content, sizeof(content));
					}
						
				}	
			
				close(new_sd);


				// close(new_sd);

			}
	   }

	}

	//(void) write(s, MSG, strlen(MSG));
		
	/* Read the time */

	exit(0);
}
