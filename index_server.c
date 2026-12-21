/* index_server.c - main */

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <stdio.h>
#include <time.h>
#include <inttypes.h>
#include <arpa/inet.h>

// Waits for any message and replies with the current date and time
/*------------------------------------------------------------------------
 * main - Iterative UDP server for TIME service
 *------------------------------------------------------------------------
 */
int
main(int argc, char *argv[])
{
	
	struct  sockaddr_in fsin;	/* the from address of a client	*/

	int min_index = 0;
	int i;
	int n = 2;
	struct peer {
		char peer_name[11]; //11 bytes to count for the null field at the very end.
		char content_name[11];
		char ip_address [10];
		char port_number[10];
		int used;
		int used_count;
	};

	struct peer peer_list[50];
	char	buf[101];		/* "input" buffer; any size > 0	*/
	char	name[10];		/* "input" buffer; any size > 0	*/
	char	content[10];		/* "input" buffer; any size > 0	*/
    char	s_content[100];		/* "input" buffer; any size > 0	*/

	char    *pts;
	int	sock;			/* server socket		*/
	time_t	now;			/* current time			*/
	int	alen;			/* from-address length		*/
	struct  sockaddr_in sin; /* an Internet endpoint address         */
        int     s, type;        /* socket descriptor and socket type    */
	int 	port=3000;
                                                                                

	switch(argc){
		case 1:
			break;
		case 2:
			port = atoi(argv[1]);
			break;
		default:
			fprintf(stderr, "Usage: %s [port]\n", argv[0]);
			exit(1);
	}

        memset(&sin, 0, sizeof(sin));
        sin.sin_family = AF_INET; // AF_INET MEANS IPv4
        sin.sin_addr.s_addr = INADDR_ANY; // INADDR_ANY means accept messages from anyy of the machine's network interfaces
        sin.sin_port = htons(port); //Converts the port number into network byte order, the tstandard byte order on the network
                                                                                                 
    /* Allocate a socket */
        s = socket(AF_INET, SOCK_DGRAM, 0); //Creates the socket. SOCK_DGRAM makes UDP, as TCP would be SOCK_STREAM
        if (s < 0)
		fprintf(stderr, "can't creat socket\n");
                                                                                
    /* Bind the socket */
        if (bind(s, (struct sockaddr *)&sin, sizeof(sin)) < 0) //bind claims port 3000, this is the fixed address of the server so the clients can find it
		fprintf(stderr, "can't bind to %d port\n",port);
        //listen(s, 5);	//ON A UDP socket it does nothing? This should be a TCP-only call
	alen = sizeof(fsin);
    memset(peer_list, 0, sizeof(peer_list));
	while (1) { //The foundation
		int flag = 0;
		if (recvfrom(s, buf, sizeof(buf), 0, //recvfrom blocks (waits) until datagram arrives and copies the message into buf, and fills fsin with sender's IP and port
				(struct sockaddr *)&fsin, &alen) < 0) 
			fprintf(stderr, "recvfrom error\n");

		else {
			switch(buf[0]) {
	
				case 'R':
				for (i = 0; i < 50; i++) {
				if (strncmp(peer_list[i].content_name,buf + 11, 10) == 0 && strncmp(peer_list[i].peer_name,buf + 1, 10 ) == 0 && peer_list[i].used==1) {
					flag = 1;
					pts = "ENothing\n";
					(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
					break;
				}
			}
				if (flag == 0) {
					for (i = 0; i < 50; i++) {
					if (peer_list[i].used == 0) {
						pts = "A\n";
						strncpy(peer_list[i].content_name,buf + 11, 10);
						strncpy(peer_list[i].peer_name,buf + 1, 10 );
						strncpy(peer_list[i].port_number,buf + 21, 10 );
						peer_list[i].used = 1;
						

						inet_ntop(AF_INET, &fsin.sin_addr.s_addr, peer_list[i].ip_address, INET_ADDRSTRLEN );
						//snprintf(peer_list[i].ip_address, sizeof(peer_list[i].ip_address), "%" PRIu32, fsin.sin_addr.s_addr);

					//printf("The peer name saved to the server is: %s\n", peer_list[0].peer_name);
            		//printf("The content name saved to the server is: %s\n", peer_list[0].content_name);
					(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
					(struct sockaddr *)&fsin, sizeof(fsin));
					break;
					}
				}
			}
			break;
			case 'S':
			
			min_index = 0;
			memset(s_content, 0, sizeof(s_content));

				for (i=0; i<50;i++) {
					if (peer_list[i].used == 1 && strncmp(peer_list[i].content_name, buf+11, 10) == 0) {
						if (peer_list[i].used_count<=peer_list[min_index].used_count) {
							min_index = i;
						}
					}
				}

				for (i=0; i<50;i++) {
					if (peer_list[i].used == 1 && strncmp(peer_list[i].content_name, buf+11, 10) == 0 && min_index == i) {
						strncpy(s_content,"S\n",2);
						strncpy(s_content+1,peer_list[i].peer_name, 10);
						strncpy(s_content+11,"\n", 1);
						
						strncpy(s_content+12,peer_list[i].ip_address, 10);
						strncpy(s_content+21,"\n", 1);
						strncpy(s_content+22,peer_list[i].port_number, 10);
						peer_list[i].used_count++;

						flag = 1;
						
						
						pts = s_content;
						break;
					}
				}
				if (flag == 0){
				pts = "ENothing\n";
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;
				}
				(void) sendto(s, pts, sizeof(s_content), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;

			

			case 'O':
			    n=2;
				memset(s_content, 0, sizeof(s_content));
				strncpy(s_content,"O\n",2);
				for (i=0; i<50;i++) {
					if (peer_list[i].used == 1) {
						strncpy(s_content+n,peer_list[i].content_name, 10);
						flag = 1;
						n += strlen(peer_list[i].content_name);
						s_content[n] = '\n';        
						n++;                

					}
					pts = s_content;
				}
				
				if (flag == 0) {
				pts = "ENothing\n";
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;
				}
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;

			case 'T':
				for (i=0; i<50;i++) {
					if (peer_list[i].used == 1 && strncmp(peer_list[i].content_name, buf+11, 10) == 0 && strncmp(peer_list[i].peer_name, buf+1, 11) == 0) {
						peer_list[i].used = 0;
						memset(peer_list[i].content_name, 0, sizeof(peer_list[i].content_name));
						flag = 1;
						pts = "A\n";

					}
				}
				
				if (flag == 0) {
				pts = "ENothing\n";
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;
				}
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;

			default:
			pts = "ENothing\n";
				(void) sendto(s, pts, strlen(pts), 0, //This sends the string back to the address in fsin
			(struct sockaddr *)&fsin, sizeof(fsin));
			break;
			}
			printf("%c\n", buf[0]);
			
		}

		/*(void) time(&now);
        	pts = ctime(&now); //Gets the current time as a readble string
*/
		
	}
}
