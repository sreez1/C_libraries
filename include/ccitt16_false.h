#ifndef CCITT16_FALSE_H
#define CCITT16_FALSE_H

#include<stdint.h>
#include<stddef.h>

static const uint16_t poly = 0x1021;

uint16_t ccitt16_division(uint8_t *message, size_t length, uint16_t table[256] );
void ccitt16_generate_lookup_table(uint16_t table[256]);

#endif