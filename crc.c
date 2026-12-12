#include<stdio.h>
#include<stdint.h>

char is_bit_one(uint64_t number){
    uint64_t mask = 1;
    if(number & mask) return 1;
    else return 0;
}

unsigned char degree_of(uint64_t polynomial){
    if(polynomial == 0) return  0;
    uint64_t temp;
    unsigned char bits = ((sizeof polynomial) * 8)-1;
    while(1){
        temp = polynomial >> bits;
        if(is_bit_one(temp)) break; 
        bits--;
    }
    printf("degree of %ld: %d\n",polynomial,bits);
    return bits;//this is still named bits but its really the degree of the message now
}


uint64_t crc(uint64_t message, uint64_t divisor){

    unsigned char degree_message = degree_of(message);
    unsigned char degree_divisor = degree_of(divisor);

    //appending zeroes to the message and divisor
    message = message << degree_divisor;
    printf("message after zero bits padding: %ld\n", message);
    divisor = divisor << degree_message;
    printf("divisor after padding: %ld\n", divisor);

    //polynomial division
    uint64_t remainder = message;
    for(int i = degree_of(message); i >= degree_divisor; i--){
        if(is_bit_one(remainder >> i)){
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