/* ping.c */

#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <birchutils.h>

#define packed __attribute__((packed))
/*
 * by default ,compilers add padding bytes between
 * structure members to align them for optimal CPU
 * access, The "packed" attribute disable this padding.
 */


typedef unsigned char int8;
typedef unsigned short int int16;
typedef unsigned int int32;
typedef unsigned long long int int64;

#define $1 (int8 *)
#define $2 (int16)
#define $4 (int32)
#define $8 (int64)
#define $c (char *)
#define $i (int)

enum e_type {
    unassigned,
    echo,
    echoreply
};
typedef  enum e_type type ;

struct s_rawicmp {
    int8 type ;
    int8 code ;
    int16 checksum ;
    int8 data[]; 
} packed;

struct s_icmp {
    type kind ;
    int16 size;
    int8 *data; 
} packed;

typedef struct s_icmp icmp ;

int main(int, char**);
void copy(int8*, int8*, int16) ;
int16 checksum(int8*,int16);

int16 endian16(int16);

// ICMP
icmp *mkicmp(type,const int8*, int16);
int8 *evalicmp(icmp*);
void showicmp(icmp*);

