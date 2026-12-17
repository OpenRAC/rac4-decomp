/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct { char data[16]; } Key;
typedef struct { int size; void *data; } Desc;
extern char D_001AF540[],D_001AF580[],*D_00167F60,D_00195AF8[],D_00195B08[];
extern int D_00167F64,D_00167F74,D_00167F78;
extern void * func_0011A518(void*,int,int);
extern void * func_0011A9EC(char*,char*);
extern s32 func_0011D5D8(char*,...);
extern int func_0011AB04(char*),func_01E9B0F0(Desc*,int*),func_01E9B240(int,Key*),func_01E9B788(int,int,char*,int,int),func_01E9B268(int,Key*),func_0011A8A0(char*,char*);
int func_01E9D4F0__pal(int arg,char *buf)
{
 Key key,*a,*b;
 Desc desc;
 char *p;
 int size;
 func_0011A518(D_001AF540,0,32);
    p = buf;
 func_0011A518(D_001AF580,0,32);
 D_00167F64=0;
 size=func_0011AB04(D_00167F60)+36;
 desc.size=8192;desc.data=D_001AF540;
 if(func_01E9B0F0(&desc,&D_00167F74))return -543;
 desc.size=8192;desc.data=D_001AF580;
 if(func_01E9B0F0(&desc,&D_00167F78))return -543;
 p+=4;
 if(func_01E9B240(D_00167F74,&key))return -540;
 a=(Key*)p;*a=key;p+=16;
 if(func_01E9B240(D_00167F78,&key))return -540;
 b=(Key*)p;*b=key;p+=16;
 func_0011A9EC(p,D_00167F60);
 if(func_01E9B788(arg,55,buf,size,size)<0)return -542;
 if(func_01E9B268(D_00167F74,a))return -540;
 if(func_01E9B268(D_00167F78,b))return -540;
 func_0011D5D8(D_00195AF8,D_00167F60);
 func_0011D5D8(D_00195B08,p);
 if(func_0011AB04(p)!=func_0011AB04(D_00167F60))return -540;
 if(func_0011A8A0(p,D_00167F60))return -540;
 D_00167F64=1;
 return 0;
}
