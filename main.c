#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#include "crypto.h"

int main(){ 
    const char* msg = "hello bitches";

    uint8_t* key_array;
    uint8_t* enc_array;
    uint8_t* dec_array;

    size_t msg_len = strlen(msg);
    size_t key_len = msg_len; 

    printf("key:\n");
    key_array = keygen(msg_len);
    for(size_t i = 0; i < key_len; i++) printf("0x%02X ", key_array[i]);
        
    printf("\n\nencrypted:\n");
    enc_array = enc_msg(msg, key_array, key_len);
    for(size_t i = 0; i < msg_len; i++) printf("0x%02X ", enc_array[i]);
        
    printf("\n\ndecrypted:\n");
    dec_array = dec_msg(enc_array, key_array, msg_len);
    for(size_t i = 0; i < msg_len; i++) printf("%c ", (char)dec_array[i]);
        
    free_crypto(key_array, key_len);
    free_crypto(enc_array, key_len);
    free_crypto(dec_array, key_len);


    return 0;
}