#include<stdint.h>

char is_bit_one(uint16_t number, uint8_t shift){
    uint16_t mask = 1;
    if(number >> shift & mask) return 1;
    else return 0;
}

char is_bit_one64(uint64_t number, uint8_t shift){
    uint64_t mask = 1;
    if(number >> shift & mask) return 1;
    else return 0;
}

uint8_t degree_of(uint64_t polynomial){
    if(polynomial == 0) return  0;
    uint8_t bits = 63;
    while(1){
        if(is_bit_one64(polynomial, bits)) break;
        bits--;
    }
    return bits;//this is still named bits but its really the degree of the message now
}