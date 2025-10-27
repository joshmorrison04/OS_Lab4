#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include "list.h"
#include <signal.h>
#include <unistd.h>

list_t *g_list = NULL; 
int g_servSockD = -1; 
int g_clientSocket = -1; 

void handle_sigint(int sig) {
	printf("\nServer shutting down...\n"); 
	if (g_list) list_free(g_list); 
	if (g_clientSocket != -1) close(g_clientSocket); 
	if (g_servSockD != -1) close(g_servSockD); 
	exit(0); 
}

#define PORT 9001
#define ACK "ACK"
  
int main(int argc, char const* argv[]) 
{ 
  
	  int n, val, idx;
    // create server socket similar to what was done in 
    // client program 
    int servSockD = socket(AF_INET, SOCK_STREAM, 0); 

		// register Ctrl+C handler and record socket
		signal(SIGINT, handle_sigint); 
		g_servSockD = servSockD; 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  
	  // list
		list_t *mylist;


    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    int clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list

		g_clientSocket = clientSocket; 
		g_list = mylist; 

    while(1){
        memset(buf, '\0', 1024);
        memset(sbuf, '\0', 1024); 

        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
        if (n <= 0) continue; 
				buf[n] = '\0';
        memset(buf + n, '\0', 1024 - n); 

        if(n > 0){
            token = strtok(buf, " ");

            if(strcmp(token, "menu") == 0) {
              sprintf(sbuf, "OK"); 
            }

						else if(strcmp(token,"exit") == 0){
							  handle_sigint(SIGINT); 
						}

						else if(strcmp(token,"get_length") == 0){
								// Make a Call
								val = list_length(mylist);
								sprintf(sbuf,"Length = %d", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
								val = atoi(token);
								// Make a Call
                list_add_to_front(mylist,val);
								sprintf(sbuf,"%s%d", ACK, val);		
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " ");
								idx = atoi(token);
								// Make a Call
								val = list_remove_at_index(mylist,idx);
								sprintf(sbuf,"Removed %d", val);
						}
						else if(strcmp(token,"print") == 0){
							  sprintf(sbuf,"%s", listToString(mylist));
						}
						// ADD THE OTHER OPERATIONS
						else if (strcmp(token, "add_back") == 0) {
							token = strtok(NULL, " "); 
							val = atoi(token); 
							list_add_to_back(mylist, val); 
							sprintf(sbuf, "%s%d", ACK, val); 
						}

						else if (strcmp(token, "add_position") == 0) {
							token = strtok(NULL, " "); 
							idx = atoi(token); 
							token = strtok(NULL, " "); 
							val = atoi(token); 
							list_add_at_index(mylist, idx, val); 
							sprintf(sbuf, "%s%d", ACK, val);
						}

						else if (strcmp(token, "remove_back") == 0) {
							val = list_remove_from_back(mylist); 
							sprintf(sbuf, "Removed %d", val); 
						}

						else if (strcmp(token, "remove_front") == 0) {
							val = list_remove_from_front(mylist); 
							sprintf(sbuf, "Removed %d", val); 
						}

						else if (strcmp(token, "get") == 0) {
							token = strtok(NULL, " "); 
							idx = atoi(token); 
							val = list_get_elem_at(mylist, idx); 
							sprintf(sbuf, "VALUE = %d", val); 
						}


                // send's messages to client socket 
            int send_len = strlen(sbuf);
            if (send_len > 0) {
              memset(sbuf + strlen(sbuf), '\0', sizeof(sbuf) - strlen(sbuf)); 
              send(clientSocket, sbuf, sizeof(sbuf), 0);
            }
  
        }
				
    }
  
    return 0; 
}
