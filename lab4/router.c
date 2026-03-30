#include <arpa/inet.h> /* ntoh, hton and inet_ functions */
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "lib.h"
#include "protocols.h"
#include <string.h>

/* Routing table */
struct route_table_entry *rtable;
int rtable_len;

/* Mac table */
struct mac_entry *mac_table;
int mac_table_len;

/*
 Returns a pointer (eg. &rtable[i]) to the best matching route, or NULL if there
 is no matching route.
*/
struct route_table_entry *get_best_route(uint32_t ip_dest) {
	/* TODO 2.2: Implement the LPM algorithm */
	/* We can iterate through rtable for (int i = 0; i < rtable_len; i++). Entries in
	 * the rtable are in network order already */
	for (int i = 0; i < rtable_len; i++) {
		if (rtable[i].prefix == (ip_dest & rtable[i].mask)) { //daca nu erau in ordine, trebuia sortata tabela
			return &rtable[i];
		}
	}
	return NULL;
}

struct mac_entry *get_mac_entry(uint32_t given_ip) {
	/* TODO 2.4: Iterate through the MAC table and search for an entry
	 * that matches given_ip. */

	/* We can iterate thrpigh the mac_table for (int i = 0; i <
	 * mac_table_len; i++) */
	for (int i = 0; i < mac_table_len; i++) {
		if(mac_table[i].ip == given_ip) {
			return &mac_table[i];
		}
	}
	return NULL;
}

int main(int argc, char *argv[])
{
	int interface;
	char packet[MAX_LEN];
	int packet_len;

	/* Don't touch this */
	init();

	/* Code to allocate the MAC and route tables */
	rtable = malloc(sizeof(struct route_table_entry) * 100);
	/* DIE is a macro for sanity checks */
	DIE(rtable == NULL, "memory");

	mac_table = malloc(sizeof(struct  mac_entry) * 100);
	DIE(mac_table == NULL, "memory");
	
	/* Read the static routing table and the MAC table */
	rtable_len = read_rtable("rtable.txt", rtable);
	mac_table_len = read_mac_table(mac_table);

	while (1) {
		/* We call get_packet to receive a packet. get_packet returns
		the interface it has received the data from. And writes to
		len the size of the packet. */
		interface = recv_from_all_links(packet, &packet_len);
		DIE(interface < 0, "get_message");
		printf("We have received a packet\n");
		
		/* Extract the Ethernet header from the packet. Since protocols are
		 * stacked, the first header is the ethernet header, the next header is
		 * at m.payload + sizeof(struct ether_header) */
		struct ether_header *eth_hdr = (struct ether_header *) packet;
		struct iphdr *ip_hdr = (struct iphdr *)(packet + sizeof(struct ether_header));

		/* Check if we got an IPv4 packet */
		if (eth_hdr->ether_type != ntohs(ETHERTYPE_IP)) {
			printf("Ignored non-IPv4 packet\n");
			continue;
		}

		/* TODO 2.1: Check the ip_hdr integrity using ip_checksum((uint16_t *)ip_hdr, sizeof(struct iphdr)) */
		uint16_t checksum_calculat = ip_checksum((uint16_t *)ip_hdr, sizeof(struct iphdr));
		//uint16_t checksum_din_header = ntohs(ip_hdr->check);

		if (checksum_calculat != 0) {
			continue; //continue ne trimite inapoi la inceputul while-ului pentru a primi urmatorul pachet, practic dam drop astuia
		}

		/* TODO 2.2: Call get_best_route to find the most specific route, continue; (drop) if null */
		struct route_table_entry *best_route = get_best_route((uint32_t )ip_hdr->daddr);
		if (best_route == NULL) {
			continue;
		}

		/* TODO 2.3: Check TTL > 1. Update TLL. Update checksum  */
		//Decrementam TTL-ul pentru cazul in care pachetul nostru ajunge itr-o bucla infinita

		if (ip_hdr->ttl <= 1) {
			continue;
		}
		uint8_t old_ttl = ip_hdr->ttl;
		ip_hdr->ttl--;
		ip_hdr->check = ~(~ip_hdr->check + ~((uint16_t)old_ttl) + (uint16_t)ip_hdr->ttl) - 1;

		/* TODO 2.4: Update the ethernet addresses. Use get_mac_entry to find the destination MAC
		 * address. Use get_interface_mac(m.interface, uint8_t *mac) to
		 * find the mac address of our interface. */

		struct mac_entry *destination_mac = get_mac_entry((uint32_t)best_route->next_hop);
		if (destination_mac == NULL) {
			continue;
		}

		get_interface_mac((uint32_t)best_route->interface, eth_hdr->ether_shost);
		memcpy(eth_hdr->ether_dhost, destination_mac->mac, 6);
		// Call send_to_link(best_router->interface, packet, packet_len);
		send_to_link(best_route->interface, packet, packet_len);
	}
}
