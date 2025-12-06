/* ping.c */

#include "ping.h"


int16 endian16(int16 x) {
    int8 a, b ;
    int16 y;

    b = (x & 0x00ff);
    a = ((x & 0xff00)>>8);

    y = (b << 8)
            | a;

    return y ;



}

int16 checksum(int8 *pkt, int16 size){
    int16 *p, n, carry, sum, ret;
    int32 acc, b ;

    acc = 0;

    for(n=size, p = (int16 *)pkt; n; n -= 2,p++){
        b = *p ;
        acc += b;
    }
    carry = ((acc & 0xffff0000)>>16); /* and acc by 0x...= take the top 16bits
                                        and push them to the right*/
    sum = (acc & 0x0000ffff);

    ret = ~(sum+carry);

    return endian16(ret);

}

int8 *evalicmp(icmp *pkt) {
    int8 *p, *ret ;
    int16 size;
    struct s_rawicmp rawpkt;
    struct s_rawicmp *rawptr;
    int16 check;

    if (!pkt || !pkt->data)
        return $1 0;

    switch(pkt->kind){
        case echo:
            rawpkt.type = 8;
            rawpkt.code = 0;
            break;
        case echoreply:
            rawpkt.type = 0;
            rawpkt.code = 0;
            break;
        default:
            return $1 0;
            break;
    }

    rawpkt.checksum = 0 ;

    size = sizeof(struct s_rawicmp) + pkt->size;
    if (size%2)
        size++;

    p = $1 malloc($i size);
    ret = p ;
    assert(p);
    zero($1 p,size);

    copy(p, $1 &rawpkt, sizeof(struct s_rawicmp));
    p = p + sizeof(struct s_rawicmp);
    copy(p, pkt->data , pkt->size);

    check = checksum(ret,size);
    rawptr = (struct s_rawicmp*)ret ;
    rawptr->checksum = check;

    return ret ;

}

void copy(int8 *dst, int8* src, int16 size)
{
    int16 n; 
    int8 *sptr, *dptr;
    
    for (dptr=dst, sptr=src, n=size; n; n--)
        *dptr++ = *sptr++;

    return ;
}


icmp *mkicmp(type kind, const int8 *data, int16 size)
{
    int16 n; 
    icmp *p ;
    
    if(!data || !size)
        return (icmp *)0 ;
        /* return a null pointer to a 
         * icmp structure.
         * "0" represents a null poiter.
         */
    n = sizeof(struct s_icmp) + size ;
    p = (icmp *)malloc($i n);

    /* assert checks if its argument 
     * (which must have scalar type) compares
     * equal to zero. If it does, assert outputs
     * implementation-specific diagnostic information 
     * on the standard error output and calls abort()
     */ 
    assert(p);
    zero($1 p, n); // empty the structure
    /* 
     * sets a block of memory to zero.
     * takes a memory block starting at str
     * sets size number of bytes to zero (0)
     */
    p->kind = kind ;
    p->size = size ;
    p->data = $1 data ;

    return p ;

}

void showicmp(icmp *pkt) {
    if (!pkt)
        return;
    
    printf("kind\t %s\nsize:\t %d\npayload:\n",
            (pkt->kind == echo) ? "echo" : "echo reply",
            $1 pkt->size);
    if(pkt->data)
        printhex(pkt->data,pkt->size,0);
    printf("\n");

    return ;
}



int main(int argc, char *argv[]) {
    int8 *str,*raw;
    icmp *pkt;
    int16 size;

    str = $1 malloc(6);
    assert(str);
    zero(str, $2 6);
    strncpy($c str,"Hello", 5);

    pkt = mkicmp(echo, str, $2 5);
    assert(pkt);
    showicmp(pkt);

    raw = evalicmp(pkt);
    assert(raw);
    size = sizeof(struct s_rawicmp) + pkt->size;

    printhex(raw,size, 0);
    free(pkt->data);
    free(pkt);


    return 0 ;
}
