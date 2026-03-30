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
#include <errno.h>

#define HOST "127.0.0.1"
#define PORT 10000

void send_and_wait_for_ACK(struct l3_msg *t) {
	struct l3_msg confirm;
	while(1) {
		printf("Sending message: type=%s; len=%d; payload=\"%s\";\n", t->hdr.type == ACK ? "ACK" : (t->hdr.type == NACK ? "NACK" : "DATA"), t->hdr.len, t->payload);
		///PASUL 1. Trimitem mesajul
		link_send(t, sizeof(struct l3_msg));

		///PASUL 2. Primim confirmarea
		int lungime = link_recv(&confirm, sizeof(struct l3_msg)); //lungimea pachetului pe care l-a avut in confirm
		if (lungime < 0) {
			continue;
		}

		///PASUL 3. Verificam CRC-ul vechi cu CRC-ul nou
		uint32_t crc_vechi = ntohl(confirm.hdr.sum); //crc-ul pe care l-am primit in confirm
		confirm.hdr.sum = 0;
		uint32_t crc_nou = crc32((uint8_t *)&confirm, sizeof(struct l3_msg));

		if (crc_nou != crc_vechi) {
			continue;
		}
		///PASUL 4. Verificam daca confirm este ACK sau NACK: daca este ACK dam continue, daca este NACK dam break
		printf("Received confirmation: type=%s; crc_vechi=0x%08x; crc_nou=0x%08x\n", confirm.hdr.type == ACK ? "ACK" : "NACK", crc_vechi, crc_nou);
		if (confirm.hdr.type == ACK) {
			break;
		}
		else if(confirm.hdr.type == NACK) {
			continue;
		}
	}
}

int main(int argc,char** argv) {
	init(HOST,PORT);

	/* Look in common.h for the definition of l3_msg */
	struct l3_msg t;
	memset(&t, 0, sizeof(t));

	/* We set the payload */
	//sprintf(t.payload, "Hello my World of PC!");
	//t.hdr.len = strlen(t.payload) + 1;

	/* Add the checksum */
	/* Note that we compute the checksum for both header and data. Thus
	 * we set the checksum equal to 0 when computing it */
	//t.hdr.sum = 0;

	/* Since sum is on 32 bits, we have to convert it to network order */
	//t.hdr.sum = htonl(simple_csum((void *) &t, sizeof(struct l3_msg)));

	/* TODO 2.0: Call crc32 function */
	//t.hdr.sum = htonl(crc32((uint8_t *) &t, sizeof(struct l3_msg)));

	/* Send the message */
	//link_send(&t, sizeof(struct l3_msg));

	/* TODO 3.1: Receive the confirmation */
	int fd = open("send.data", O_RDONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0) {
		DIE(fd, "can't open send.data");
	}
	//FILE *f = fopen("send.data", "rb");
	//DIE(!f, "can't open send.data");

	uint8_t reply;
	int nr_biti;

	while((nr_biti = read(fd, t.payload, sizeof(t.payload))) > 0) {
		t.hdr.len = nr_biti; //in len punem cati biti am citit
		t.hdr.type = data;
		t.hdr.sum = 0;
		t.hdr.sum = htonl(crc32((uint8_t *)&t, sizeof(struct l3_msg)));

		send_and_wait_for_ACK(&t);
	}

	/* TODO 3.3: Update this to read the content of a file and send it as
	 * chunks of that file given a MTU of 1500 bytes */
	
	close(fd);
	return 0;
}
