//#include "common.h"

/* * NOTE DE MODIFICARE - LABORATOR 3 (Integritatea Datelor)
 * ------------------------------------------------------
 * * FIX COMPILARE (IMPORTANT):
 * - Daca "urla" ca nu gaseste utils.h, am modificat Makefile-ul din 
 * common/link_emulator/ sa includa si folderul ../include.
 * - Comanda de compilare folosita: gcc ... -I../ -I../include
 * * Autor modificari: Elena-Bianca Geica
 */

#include "common.h"

uint8_t simple_csum(uint8_t *buf, size_t len) {

	/* TODO 1.1: Implement the simple checksum algorithm */
	uint8_t sum = 0;

	for (int i = 0; i < len; i++) {
		sum += buf[i];
	}

	return sum;
}

uint32_t crc32(uint8_t *buf, size_t len)
{
	/* TODO 2.1: Implement the CRC 32 algorithm */
	uint32_t crc = ~0;
	const uint32_t POLY = 0xEDB88320;

	/* Iterate through each byte of buff */
	while (len--) {
		crc = crc ^ *buf++;

		/* Iterate through each bit */
		for (int bit = 0; bit < 8; bit++) {

		/* If the bit is 1, compute the new reminder */
		if (crc & 1)
			crc = (crc >> 1) ^ POLY;
		else
			crc = (crc >> 1);
		}
	}
	/* By convention, we negate the crc */
	crc = ~crc;
	return crc;
}
