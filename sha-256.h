#ifndef SHA256_H
#define SHA256_H

// Integer portion of the square root of the first 8 prime numbers.
#define H0 0x6a09e667U
#define H1 0xbb67ae85U
#define H2 0x3c6ef372U
#define H3 0xa54ff53aU
#define H4 0x510e527fU
#define H5 0x9b05688cU
#define H6 0x1f83d9abU
#define H7 0x5be0cd19U

// Forward declared functions.
char* sha_256(char *str);

#endif