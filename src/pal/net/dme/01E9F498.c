/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
typedef struct {int a,id,b[5],mode,key,c[34],len;u8 *data;void *ctx;} Msg;
typedef struct {int flags,id;void (*cb)(Msg *);void *ctx;} Config;
typedef struct {int key,pad[3];u32 tick;} Net;
extern Net *dme_runtime_pal;
extern Config dme_lan_reply_listener;
extern void * libc_memset(void *,int,u32);
extern void * libc_memcpy(void *,const void *,u32);
extern s32 dme_read_le16(u8 *,u16 *);
extern void dme_fill_lan_server_record(Msg *,u8 *);
/* Decodes the room details from a LAN reply, applies the application and version filters and
   passes it to the installed callback. Returns the packet length. */
int func_01E9F498__pal(int a,int b,int c,u8 *packet){
 u8 data[0x130];
 Msg reply;
 struct {u16 type,len;} chunk;
 u8 tmp[160];
 u8 *p;
 int n;
 libc_memset(&reply,0,sizeof(reply));
 if(dme_lan_reply_listener.cb){
 p=packet+2;
 while(p-packet<*(u16 *)packet){
 dme_read_le16(p,&chunk.type);p+=2;
 dme_read_le16(p,&chunk.len);p+=2;
 switch(chunk.type){
 case 0x8001:
 libc_memset(tmp,0,sizeof(tmp));
 n=chunk.len<sizeof(tmp)?chunk.len:sizeof(tmp);
 libc_memcpy(tmp,p,n);p+=n;
 if(n<chunk.len)p+=chunk.len-n;
 dme_fill_lan_server_record(&reply,tmp);break;
 case 0x8002:
 libc_memcpy(data,p,chunk.len);
 reply.data=data;p+=chunk.len;reply.len=chunk.len;break;
 default:p+=chunk.len;
 }
 }
 if((dme_lan_reply_listener.flags&1)&&reply.key!=dme_runtime_pal->key)return *(u16 *)packet;
 if((dme_lan_reply_listener.flags&2)&&reply.mode!=1)return *(u16 *)packet;
 if(dme_lan_reply_listener.id!=reply.id)return *(u16 *)packet;
 reply.ctx=dme_lan_reply_listener.ctx;dme_lan_reply_listener.cb(&reply);
 }
 return *(u16 *)packet;
}
