#include<stdio.h>
#include "../include/bit_functions.h"
#include "../include/ccitt16_false.h"

int main(void)
{
    printf("degree of: %d\n",degree_of(8));                                         
    uint8_t msg[] = "123456789";
    uint16_t table[256];
    ccitt16_generate_lookup_table(table);
    printf("ccitt16 false: 0x%X\n", ccitt16_division(msg, sizeof(msg) -1, table)); //output must be 0x29B1
}   