/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct { char data[16]; } Key;
typedef struct { int size; void *data; } Desc;
extern char D_001AF4C0[],D_001AF500[],*D_00167EE0,D_00195A78[],D_00195A88[];
extern int D_00167EE4,D_00167EF4,D_00167EF8;
extern void * func_0011A518(void*,int,int);
extern void * func_0011A9EC(char*,char*);
extern s32 func_0011D5D8(char*,...);
extern int func_0011AB04(char*),func_01E9B0F0(Desc*,int*),func_01E9B240(int,Key*),func_01E9B788(int,int,char*,int,int),func_01E9B268(int,Key*),func_0011A8A0(char*,char*);
int func_01E9D4F0(int arg,char *buf)
{
 Key key,*a,*b;
 Desc desc;
 char *p;
 int size;
 func_0011A518(D_001AF4C0,0,32);
    p = buf;
 func_0011A518(D_001AF500,0,32);
 D_00167EE4=0;
 size=func_0011AB04(D_00167EE0)+36;
 desc.size=8192;desc.data=D_001AF4C0;
 if(func_01E9B0F0(&desc,&D_00167EF4))return -543;
 desc.size=8192;desc.data=D_001AF500;
 if(func_01E9B0F0(&desc,&D_00167EF8))return -543;
 p+=4;
 if(func_01E9B240(D_00167EF4,&key))return -540;
 a=(Key*)p;*a=key;p+=16;
 if(func_01E9B240(D_00167EF8,&key))return -540;
 b=(Key*)p;*b=key;p+=16;
 func_0011A9EC(p,D_00167EE0);
 if(func_01E9B788(arg,55,buf,size,size)<0)return -542;
 if(func_01E9B268(D_00167EF4,a))return -540;
 if(func_01E9B268(D_00167EF8,b))return -540;
 func_0011D5D8(D_00195A78,D_00167EE0);
 func_0011D5D8(D_00195A88,p);
 if(func_0011AB04(p)!=func_0011AB04(D_00167EE0))return -540;
 if(func_0011A8A0(p,D_00167EE0))return -540;
 D_00167EE4=1;
 return 0;
}
