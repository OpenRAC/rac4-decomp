/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct {int a,id,b[5],mode,key,c[34],len;u8 *data;void *ctx;} Msg;
typedef struct {int flags,id;void (*cb)(Msg *);void *ctx;} Config;
typedef struct {int key,pad[3];u32 tick;} Net;
extern Net *D_00167F7C;
extern Config D_00167F88;
extern void * func_0011A518(void *,int,u32);
extern void * func_0011A370(void *,const void *,u32);
extern s32 func_01EA9850(u8 *,u16 *);
extern void func_01E9FCF8(Msg *,u8 *);
int func_01E9F498__pal(int a,int b,int c,u8 *buf){
 u8 data[0x130];
 Msg m;
 struct {u16 type,len;} h;
 u8 tmp[160];
 u8 *p;
 int n;
 func_0011A518(&m,0,sizeof(m));
 if(D_00167F88.cb){
 p=buf+2;
 while(p-buf<*(u16 *)buf){
 func_01EA9850(p,&h.type);p+=2;
 func_01EA9850(p,&h.len);p+=2;
 switch(h.type){
 case 0x8001:
 func_0011A518(tmp,0,sizeof(tmp));
 n=h.len<sizeof(tmp)?h.len:sizeof(tmp);
 func_0011A370(tmp,p,n);p+=n;
 if(n<h.len)p+=h.len-n;
 func_01E9FCF8(&m,tmp);break;
 case 0x8002:
 func_0011A370(data,p,h.len);
 m.data=data;p+=h.len;m.len=h.len;break;
 default:p+=h.len;
 }
 }
 if((D_00167F88.flags&1)&&m.key!=D_00167F7C->key)return *(u16 *)buf;
 if((D_00167F88.flags&2)&&m.mode!=1)return *(u16 *)buf;
 if(D_00167F88.id!=m.id)return *(u16 *)buf;
 m.ctx=D_00167F88.ctx;D_00167F88.cb(&m);
 }
 return *(u16 *)buf;
}
