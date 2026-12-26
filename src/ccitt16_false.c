#include<stdint.h>
#include "../include/bit_functions.h"
#include <stddef.h>

static const uint16_t poly = 0x1021;

uint16_t ccitt16_division(uint8_t *message, size_t length, uint16_t table[256] ){
    uint16_t reg = 0xFFFF;
    for(int i = 0; i < (int)length; i++ ){
        reg ^= (uint16_t)message[i] << 8;
        reg = (reg << 8) ^ table[reg >>8];
    }
    return reg;
}

void ccitt16_generate_lookup_table(uint16_t table[256]){
    for(int i = 0; i<256; i++){
        uint16_t reg = (uint16_t)(i << 8);
        for(int j = 0; j<8; j++){
            if(is_bit_one(reg,15)){
                reg = (reg<<1) ^ poly;
            }
            else{
                reg = reg << 1;
            }
        }
        table[i] = reg;
    }
}



