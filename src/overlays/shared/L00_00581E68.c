/* cflags: -mno-split-addresses */
#include "common.h"
typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad a,b,c; } Triple;
typedef struct { Triple t; Quad q; } Draw;
extern int D_0021DDB8;
extern char D_00222268[];
extern void func_00450FC8(void*,int,Draw*,int,float,float,float,float,int,void*,int);
void func_L00_00581E68(Triple *t, Quad q, void *p, int k, float x, float y, int n)
{
    Draw d;
    float w=(float)(D_0021DDB8 % n)/(float)n;
    d.t=*t;
    d.q=q;
    func_00450FC8(D_00222268,2,&d,k,0.1f,x-y,x,w+w-1.0f,0,p,2);
}

