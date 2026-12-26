/*this code is the textbook implementation of crc and should not be used
in production*/

#include<stdio.h>
#include "../include/bit_functions.h"

uint64_t crc(uint64_t message, uint64_t divisor){

    uint8_t degree_message = degree_of(message);
    uint8_t degree_divisor = degree_of(divisor);

    //appending zeroes to the message and divisor
    message = message << degree_divisor;
    printf("message after zero bits padding: %ld\n", message);
    divisor = divisor << degree_message;
    printf("divisor after padding: %ld\n", divisor);

    //polynomial division
    uint64_t remainder = message;
    for(int i = degree_of(message); i >= degree_divisor; i--){
        if(is_bit_one64(remainder, i)){
            remainder = remainder ^ divisor;
        }
        divisor = divisor >> 1;
    }
    message = message ^ remainder;
    printf("remainder:0x%lx\n",remainder);
    return message;
}

int main(void){
    printf("transmitted message: 0x%lx\n",crc(0x41, 0x11021));
    return 0;
}   