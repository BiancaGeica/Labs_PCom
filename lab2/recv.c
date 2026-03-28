#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include "link_emulator/lib.h"
#include "include/utils.h"

/**
 * You can change these to communicate with another colleague.
 * There are several factors that could stop this from working over the
 * internet, but if you're on the same network it should work.
 * Just fill in their IP here and make sure that you use the same port.
 */
#define HOST "127.0.0.1"
#define PORT 10001

#include "common.h"

/* Our unique layer 2 ID */
static int ID = 123131;

/* Function which our protocol implementation will provide to the upper layer. */
int recv_frame(char *buf, int size)
{
	/* TODO 1.1: Call recv_byte() until we receive the frame start
	 * delimitator. This operation makes this function blocking until it
	 * receives a frame. */
	char c1, c2;
	c1 = recv_byte(); //aici asteptam DLE
	c2 = recv_byte(); //aici asteptam STX, ambele se comporta ca doua ferestre care pot sa vada "ce curge" pe fir
	while( ((c1 != DLE) && (c2 != STX)) || ((c1 == DLE) && (c2 != STX)) || ((c1 != DLE) && (c2 == STX))) {
		c1 = c2;
		c2 = recv_byte();
	}

	/* TODO 2.1: The first two 2 * sizeof(int) bytes represent sender and receiver ID */
	//avem DLE inclusiv pe adrese, deci trebuie sa citim sender-ul si receiver-ul tot in for pentru a nu corupe date

	/* TODO 2.2: Check that the frame was sent to me */
	//se verifica dupa ce au fost citite valorile pt. sender si receiver in for

	/* TODO 1.2: Read bytes and copy them to buff until we receive the end of the frame */
	for (int i = 0; i < size; i++) {
		char byte = recv_byte();


		if(byte == DLE) {
			byte = recv_byte();

			if (byte == ETX) {
				//atunci cand ajungem la final (deci ne dam seama ca pachetul s-a primit ok), verificam daca destinatarul este cel bun
				int destinatie_primita = ((int*)buf)[1]; //1 pentru ca este al doilea, prima data am trimis sursa pe care nu mai trebuie sa o verificam ca avem o singura sursa
				if (destinatie_primita != ID)
					return -1; //TRASH
				return i; //returnam numarul de bytes primiti daca totul a mers bine
			}
			else if (byte != DLE) {
				return -1; //neaparat trebuie sa escapam ceva cand punem DLE, nu putem sa escapam o litera normala, doar alt DLE sau ETX (in interiorul text ului)
			}
		}
		buf[i] = byte;
	}

	/* If everything went well return the number of bytes received */
	return -1;
}

int main(int argc,char** argv){
	/* Don't modify this */
	init(HOST,PORT);

    // TODO remove these recives, whith are hardcoded to receive a "Hello"
	// message, and replace them with code that can receive any message.
	// char c;

	/* Wait for the start of a frame */
	//char c1,c2;
	/* c1 = recv_byte();
	c2 = recv_byte(); */

	/* Cat timp nu am primit DLE STX citim bytes */
	/*while(((c1 != DLE) && (c2 != STX)) || (c1 == DLE && c2 != STX)
        || (c1 != DLE && c2 == STX)) {
		c1 = c2;
		c2 = recv_byte();
	}


	printf("%d ## %d\n",c1, c2);
	c = recv_byte();
	printf("%c\n", c);

	c = recv_byte();
	printf("%c\n", c);

	c = recv_byte();
	printf("%c\n", c);

	c = recv_byte();
	printf("%c\n", c);

	c = recv_byte();
	printf("%c\n", c);

	c = recv_byte();
	printf("%c\n", c); */

	/* TODO 1.0: Allocate a buffer and call recv_frame */
	char* buffer_receive = (char*)malloc(40*sizeof(char));

	if (buffer_receive == NULL) {
		exit(EXIT_FAILURE);
	}
	int len = recv_frame(buffer_receive, 40);

	if(len < 0) {
		printf("The package was lost!!! \n");
	} else {
		printf("Package received \n");
	}

	//free(buffer_receive);

	/* TODO 3: Measure latency in a while loop for any frame that contains
	 * a timestamp we receive, print frame_size and latency */

	 struct timeval *tv_start = (struct timeval *)(buffer_receive + 8); //sarim peste cei 8 bytes ai antetului
	 struct timeval tv_end;
    gettimeofday(&tv_end, NULL);

	long latency = (tv_end.tv_sec - tv_start->tv_sec) * 1000000 + 
                   (tv_end.tv_usec - tv_start->tv_usec);

	printf("Latency: %ld us\n", latency);

	printf("[RECEIVER] Finished transmission\n");

	free(buffer_receive);
	return 0;
}
