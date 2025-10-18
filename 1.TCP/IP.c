/*
 * We include <stdio.h> because we need the functions printf()
 * and perror() to display information and errors.
 */
#include <stdio.h>

/*
 * We include <unistd.h> because it contains the contract for the
 * close() function, which is the standard way to release a
 * file descriptor (including a socket) back to the OS.
 */
#include <unistd.h>

/*
 * We include <sys/socket.h> because it contains the "contracts" for
 * the socket() function and the definitions for the constants
 * AF_INET and SOCK_STREAM.
 */
#include <sys/socket.h>


/*
We include <netinet/in.h> in order to create sock_addr_in and bind function defined by
the contract in netinet/in.h
*/
#include <netinet/in.h>

#define PORT 8080

int main()
{

    printf("Requesting a socket from the operating system...\n");
    /*
    requesting a file descriptor resource from the OS, with 2 params: AF_INET which is the IPv4 protocol, and sock_stream- which is a TCP protocol
    more explaination can be found via sys/socket.h library
    */
    int sock_descriptor = socket(AF_INET, SOCK_STREAM, 0);

    if (sock_descriptor == -1) {
        perror("socket");
        return 1;
    }
    printf("Requested file descriptor for socket successfully %d\n", sock_descriptor);

    /*
    now, we need to define our server address. our server address consisted 
    of an ip address, port number. it came from struct sock_addr_in
    */
   struct sockaddr_in server_address;

   server_address.sin_family = AF_INET;
   server_address.sin_port = htons(PORT);
   server_address.sin_addr.s_addr = INADDR_ANY;

   int bindings = bind(sock_descriptor, (struct sockaddr *)&server_address, sizeof(server_address));
   if (bindings == -1) {
    perror("binding");
    close(sock_descriptor);
    return 1;
   }

   if (listen(sock_descriptor, 5) == -1) {
        perror("listen");
        close(sock_descriptor);
        return 1;
    }
printf("Server is now listening on port %d. Waiting for connections...\n", PORT);
    printf("Closing the listening socket...\n");
    close(sock_descriptor);

    return 0;
}