#include <stdint.h>
#include <stdio.h>
#include <stdlib.h> // NULL
#include <time.h>
#include <string.h>

#include <windows.h>
#include <wincrypt.h>

#include "crypto.h"

uint8_t* keygen(size_t size){

    if(size == 0) return NULL;

    HCRYPTPROV hProv;
    if(!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)){
        return NULL;
    }

    uint8_t* key = malloc(size*sizeof(uint8_t));
    if(!key){
        CryptReleaseContext(hProv, 0);
        return NULL;
    }

    if(!CryptGenRandom(hProv, (DWORD)size, key)){
        free(key);
        CryptReleaseContext(hProv, 0);
        return NULL;
    }

    CryptReleaseContext(hProv, 0);

    return key;
}
uint8_t* enc_msg(const char *msg, uint8_t* key_array, size_t key_len){
    uint8_t* enc_array = malloc(key_len);
    size_t len = strlen(msg);
    if(len == 0 || len > key_len) return NULL;
    for(size_t i = 0; msg[i] != '\0'; i++){
        enc_array[i] = msg[i] ^ key_array[i];
    }
    return enc_array;
}   
uint8_t* dec_msg(uint8_t* enc_array, uint8_t* key_array, size_t len){

    uint8_t* dec_array = malloc(len);
    if(!dec_array) return NULL;
    for(size_t i = 0; i < len; i++)
        dec_array[i] = enc_array[i] ^ key_array[i];
    return dec_array;
}
void free_crypto(uint8_t* ptr, size_t size){
    memset(ptr, 0, size);
    free(ptr);
}