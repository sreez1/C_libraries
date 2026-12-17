#include<stdio.h>
#include<stdint.h>

static const uint16_t poly = 0x1021;

char is_bit_one(uint16_t number){
    uint16_t mask = 1;
    if(number & mask) return 1;
    else return 0;
}

uint16_t division(char *message, size_t length){
    uint16_t reg = 0xFFFF;
    for(int i = 0; i < (int)length; i++ ){
        reg ^= (uint16_t)message[i] << 8;
        for(int j = 0; j<8; j++){
            if(is_bit_one(reg>>15)){
                reg = (reg << 1) ^ poly;
            }
            else{
                reg = reg << 1;
            }
        }
    }
    return reg;
}

int main(void){
    char msg[] = {'1','2','3','4','5','6','7','8','9'};
    printf("Original message:%d\nRemainder:%04X\n",123456789,division(msg,sizeof(msg)));
    return 0;
}