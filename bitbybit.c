#include<stdio.h>
#include<stdint.h>

static const uint16_t poly = 0x1021;

char is_bit_one(uint16_t number, unsigned int shift){
    uint16_t mask = 1;
    if(number >> shift & mask) return 1;
    else return 0;
}

uint16_t division(uint8_t *message, size_t length, uint16_t table[256] ){
    uint16_t reg = 0xFFFF;
    for(int i = 0; i < (int)length; i++ ){
        reg ^= (uint16_t)message[i] << 8;
        reg = (reg << 8) ^ table[reg >>8];
    }
    return reg;
}

void generate_lookup_table(uint16_t table[256]){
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

int main(void){
    uint8_t msg[] = {0x00, 0xBE};
    uint16_t table[256];
    generate_lookup_table(table);
    int j = 1;
    for(int i = 0; i< 256; i++){
        printf("%04X\t",table[i]);
        if((j%8) == 0) printf("\n");
        j++;
    }
    printf("Remainder:%04X\n",division(msg,sizeof(msg), table));
    printf("\n");
    return 0;
}