#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include "common.h"
#include "link_emulator/lib.h"
#include "include/utils.h"
#include <errno.h>

/**
 * You can change these to communicate with another colleague.
 * There are several factors that could stop this from working over the
 * internet, but if you're on the same network it should work.
 * Just fill in their IP here and make sure that you use the same port.
 */
#define HOST "127.0.0.1"
#define PORT 10001

void receive_and_wait_for_ACK(struct l3_msg* t, int fd) {
	struct l3_msg replay;
	while(1) {
		///PASUL 1. Primim mesajul
		int lungime = link_recv(t, sizeof(struct l3_msg));
		if (lungime < 0) {
			break;
		}

		///PASUL 2. Calculam old_crc si new_crc
		uint32_t old_crc = ntohl(t->hdr.sum);
		t->hdr.sum = 0;
		uint32_t new_crc = crc32((uint8_t *) t, sizeof(struct l3_msg));

		///PASUL 3. Daca sunt diferite trimitem mesaj de NACK
		if(old_crc != new_crc) {
			printf("CRC is bad, old_crc=0x%08x, new_crc=0x%08x\n", old_crc, new_crc);

			memset(&replay, 0, sizeof(struct l3_msg)); //reseteaza totul la 0
			replay.hdr.type = NACK;
			replay.hdr.sum = 0;
			replay.hdr.sum = htonl(crc32((uint8_t *) &replay, sizeof(struct l3_msg)));

			///PASUL 3.whatever. Trimitem confirmarea
			link_send(&replay, sizeof(struct l3_msg));
		} else {
			printf("CRC is good, old_crc=0x%08x, new_crc=0x%08x\n", old_crc, new_crc);
			memset(&replay, 0, sizeof(struct l3_msg)); //reseteaza totul la 0
			replay.hdr.type = ACK;
			replay.hdr.sum = 0;
			replay.hdr.sum = htonl(crc32((uint8_t *) &replay, sizeof(struct l3_msg)));

			///PASUL 3.whatever.2. Trimitem confirmarea
			link_send(&replay, sizeof(struct l3_msg));
		}
	}
}

int main(int argc,char** argv) {
	/* Don't modify this */
	init(HOST,PORT);

	struct l3_msg t;
	//memset(&t, 0, sizeof(t));

	/* Receive the frame from the link */
	//int len = link_recv(&t, sizeof(struct l3_msg));
	//DIE(len < 0, "Receive message");

	/* We have to convert it to host order */
	//uint32_t recv_sum = ntohl(t.hdr.sum);
	//t.hdr.sum = 0;
	//int sum_ok = (simple_csum((void *) &t, sizeof(struct l3_msg)) == recv_sum);
	/* TODO 2: Change to crc32 */
	//int sum_ok = (crc32((uint8_t *) &t, sizeof(struct l3_msg)) == recv_sum);

	/* Since we are sending messages with a payload of 1500 - sizeof(header), most of the times the bytes from
	 * 30 - 1500 will be corrupted and thus when we are printing or string message "Hello world" we see no probems.
	 * This will be visible when we will be sending a file */

	//printf("[RECV] len=%d; sum(%s)=0x%04hx; payload=\"%s\";\n", t.hdr.len, sum_ok ? "GOOD" : "BAD", recv_sum, t.payload);

	/* TODO 3.1: In a loop, recv a frame and check if the CRC is good */
	int fd = open("recv.data", O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd < 0 ) {
		DIE(fd, "can't open recv.data");
	}
	
	receive_and_wait_for_ACK(&t, fd);
	/* TODO 3.2: Otherwise, write the frame payload to a file recv.data */

	/* TODO 3.3: Adjust the corruption rate */

	close(fd);
	return 0;
}
