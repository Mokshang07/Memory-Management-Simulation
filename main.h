#include<stdio.h>
#include<stdlib.h>

typedef struct
{
    int pagenumber;
    int refcount;
    int dirty;
    int valid;
    int loadorder;
} Frame;
