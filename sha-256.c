/* 
 * ========================= File Description: =========================
 * sha-256 implementation from scatch in C.
 * =====================================================================
**/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "sha-256.h"

/*
 * SHA-256 hashing algorithm built from scratch.
**/
char* sha_256(char *str) {

    // Converts the input to binary.
    strtol(str, NULL, 2);

/*
 * Use compression algorithm so smush 64 words and the prime numbers
 * Convert the result into hexadecimal and add them together
*/


/*
 * Append a 1, then 0's until it's the nearest multiple of 512 bits,
 * reserving 64 bits for the next step.
**/


/*
 * Use the last 64 bits to describe the length of the input.
**/


/*
 * Separates data into portions of 32 bits, creating 16 words.
**/


/*
 * Creates 48 more words, for a total of 64 words.
**/


/*
 * Store the integer reresentations of the square root of the first few
 * prime numbers.
**/


/*
 * Converts the stored prime number integers to binary.
**/


/*
 * Compresses the prime numbers and 64 words.
**/


/*
 * Convert hashed words to hexadecimal, then ass then together.
**/
}

/*
 * The following are utlitty functions to make coding easier.
**/
void rotr(int x, int n) {

}