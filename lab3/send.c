#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "common.h"
#include "link_emulator/lib.h"
#include <arpa/inet.h>
#include "include/utils.h"

#define HOST "127.0.0.1"
#define PORT 10000

#define ACK  0xFF
#define NACK 0x00
#define MTU 1500

int main(int argc,char** argv) {
	init(HOST,PORT);

	/* Look in common.h for the definition of l3_msg */
	struct l3_msg t;
	memset(&t, 0, sizeof(t));

	/* We set the payload */
	sprintf(t.payload, "Hello my World of PC!");
	t.hdr.len = strlen(t.payload) + 1;

	/* Add the checksum */
	/* Note that we compute the checksum for both header and data. Thus
	 * we set the checksum equal to 0 when computing it */
	t.hdr.sum = 0;

	/* Since sum is on 32 bits, we have to convert it to network order */
	//t.hdr.sum = htonl(simple_csum((void *) &t, sizeof(struct l3_msg)));

	/* TODO 2.0: Call crc32 function */
	t.hdr.sum = htonl(crc32((void *) &t, sizeof(struct l3_msg)));

	/* Send the message */
	link_send(&t, sizeof(struct l3_msg));

	/* TODO 3.1: Receive the confirmation */
	FILE *f = fopen("send.data", "rb");
	DIE(!f, "can't open send.data");

	uint8_t reply;

	while (1) {
		memset(&t, 0, sizeof(t));
		int n = fread(t.payload, 1, sizeof(t.payload), f);
		if (n <= 0)
			break;

		t.hdr.len = n;
		t.hdr.sum = 0;
		t.hdr.sum = htonl(crc32((void *) &t, sizeof(t.hdr) + t.hdr.len));

		/* TODO 3.2: If we received a NACK, retransmit the previous frame */
		do {
			link_send(&t, sizeof(t.hdr) + t.hdr.len);
			int r = link_recv(&reply, 1);
			if (r == 1 && reply == ACK) {
				printf("ACK primit\n");
				break;
			}
			printf("NACK primit, restransmit...\n");
		} while(1);
	}

	memset(&t, 0, sizeof(t));
	t.hdr.len = 0;
	t.hdr.sum = 0;
	t.hdr.sum = htonl(crc32((void *)&t, sizeof(t.hdr)));
	link_send(&t, sizeof(t.hdr));
	(void)link_recv(&reply, 1);

	/* TODO 3.3: Update this to read the content of a file and send it as
	 * chunks of that file given a MTU of 1500 bytes */
	
	fclose(f);
	return 0;
}
