#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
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
#define PORT 10000

/* Here we have the Frame structure */
#include "common.h"

/* Our unqiue layer 2 ID */
static int ID = 123131;

/* Function which our protocol implementation will provide to the upper layer. */
int send_frame(char *buf, int size)
{

	/* TODO 1.1: Create a new frame. */
	struct Frame frame;
	frame.frame_delim_start[0] = DLE; //"backslash-ul" care anunta ca incepe cadrul
	frame.frame_delim_start[1] = STX; //start of text

	/* TODO 1.2: Copy the data from buffer to our frame structure */
	memcpy(frame.payload, buf, size); //destul de inutil, in cazul in care faceam un protocol naiv care garanta ca nu poate avea un DLE in mijlocul textului

	/* TODO 2.1: Set the destination and source */
	frame.source = ID;
	frame.dest = ID; //scrie in laborator ca sunt identificate printr-un intreg, so here we go, also avem acelasi ID la ambii in schelet, nu vorbim despre asta
	//pentru ca sunt identificate printr-un int inseamna ca receiver-ul va primi 4 octeti pt. sursa si 4 pt. destinatie

	/* TODO 1.3: We can cast the frame to a char *, and iterate through sizeof(struct Frame) bytes
	 calling send_bytes. */
	 char *frame_char  = (char *)&frame; ///ADAUGAM & PENTRU CA NE TREBUIE ADRESA STRUCTURII (sursa si destinatia)
	 
	send_byte(frame.frame_delim_start[0]); //trimitem DLE pe fir
	send_byte(frame.frame_delim_start[1]); //trimitem STX pe fir

	//for (int i = 0; i < size; i++) { //trecem prin toti octetii si verificam sa nu fie DLE
	//	if (buf[i] == DLE) { //daca avem DLE in mesaj
	//		send_byte(DLE); //mai punem un DLE inainte si il trimitem
	//	}
	//	send_byte(buf[i]); //trimitem octetul curent
	//}
	for (int i = 2; i < sizeof(struct Frame) - 2; i++) {
		if(frame_char[i] == DLE) {
			send_byte(DLE);
		}
		send_byte(frame_char[i]);
	}

	frame.frame_delim_end[0] = DLE; //backslash again
	frame.frame_delim_end[1] = ETX; //end of text

	 send_byte(frame.frame_delim_end[0]); //trimitem DLE
	 send_byte(frame.frame_delim_end[1]); //trimitem ETX

	/* if all went all right, return 0 */
	return 0;
}

int main(int argc,char** argv){
	// Don't touch this
	init(HOST,PORT);

	// TODO remove these sends, whih are hardcoded to send a "Hello"
	// message, and replace them with code that can send any message.
	/* Send Hello */
	/* send_byte(DLE);
	send_byte(STX);
	send_byte('H');
	send_byte('e');
	send_byte('l');
	send_byte('l');
	send_byte('o');
	send_byte('!');
	send_byte(DLE);
	send_byte(ETX); */

	/* TODO 1.0: Get some input in a buffer and call send_frame with it */
	char* buffer = (char*)malloc(sizeof(struct Frame)*sizeof(char));

	//strcpy(buffer, "What is happening here");
	//send_frame(buffer, strlen(buffer)); nu merge sa fac asa pentru ca lui clock_gettime ii trebuie  structura
	struct timeval tv; //ts = time spec
	//timespec are doua componente: tv_sec care inseamna secunde si tv_nsec care inseamna nanosecunde
	gettimeofday(&tv, NULL);
	memcpy(buffer, &tv, sizeof(struct timeval));

	send_frame(buffer, sizeof(struct timeval));

	free(buffer);

	/* TODO 3.1: Get a timestamp of the current time copy it in the the payload */

	/* TODO 3.0: Update the maximum size of the payload in Frame to 100 (in common.h), send the frame */

	/* TODO 3.0: Update the maximum size of the payload in Frame to 300, send the frame */

	sleep(1); //ca sa nu mai dea package lost
	return 0;
}
