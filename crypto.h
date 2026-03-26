#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>

uint8_t* keygen(size_t size);
uint8_t* enc_msg(const char *msg, uint8_t* key_array, size_t key_len);
uint8_t* dec_msg(uint8_t* enc_array, uint8_t* key_array, size_t len);

void free_crypto(uint8_t* ptr, size_t size);

#endif