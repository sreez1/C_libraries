#ifndef C_LIBRARIES_BIT_H
#define C_LIBRARIES_BIT_H

#include<stdint.h>

char is_bit_one(uint16_t number, uint8_t shift);
char is_bit_one64(uint64_t number, uint8_t shift);
uint8_t degree_of(uint64_t polynomial);
#endif