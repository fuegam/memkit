#include "pool.h"
#include <stdio.h>

int main() {
    Pool p;
    int size = 64;

    unsigned char arr[size];

    pool_init(&p, arr, size, 8, 8);

    //printf("%p", p.buf);
    return 0;
}