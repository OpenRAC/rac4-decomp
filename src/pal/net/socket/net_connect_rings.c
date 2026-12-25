/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
typedef struct { char data[16]; } Key;
typedef struct { int size; void *data; } Desc;
extern char D_001AF540[],D_001AF580[],*D_00167F60,D_00195AF8[],D_00195B08[];
extern int D_00167F64,D_00167F74,net_send_ring;
extern void * libc_memset(void*,int,int);
extern void * libc_strcpy(char*,char*);
extern s32 libc_printf(char*,...);
extern int libc_strlen(char*),net_ring_create(Desc*,int*),net_ring_get_descriptor(int,Key*),net_rpc_call(int,int,char*,int,int),func_01E9B268(int,Key*),libc_strcmp(char*,char*);
/* Creates the two 8 KiB rings, exchanges their descriptors with the module through RPC command
   55 and checks the echoed string. Returns 0 or a negative error. */
int net_connect_rings(int client,char *buffer)
{
 Key key,*a,*b;
 Desc config;
 char *p;
 int size;
 libc_memset(D_001AF540,0,32);
    p = buffer;
 libc_memset(D_001AF580,0,32);
 D_00167F64=0;
 size=libc_strlen(D_00167F60)+36;
 config.size=8192;config.data=D_001AF540;
 if(net_ring_create(&config,&D_00167F74))return -543;
 config.size=8192;config.data=D_001AF580;
 if(net_ring_create(&config,&net_send_ring))return -543;
 p+=4;
 if(net_ring_get_descriptor(D_00167F74,&key))return -540;
 a=(Key*)p;*a=key;p+=16;
 if(net_ring_get_descriptor(net_send_ring,&key))return -540;
 b=(Key*)p;*b=key;p+=16;
 libc_strcpy(p,D_00167F60);
 if(net_rpc_call(client,55,buffer,size,size)<0)return -542;
 if(func_01E9B268(D_00167F74,a))return -540;
 if(func_01E9B268(net_send_ring,b))return -540;
 libc_printf(D_00195AF8,D_00167F60);
 libc_printf(D_00195B08,p);
 if(libc_strlen(p)!=libc_strlen(D_00167F60))return -540;
 if(libc_strcmp(p,D_00167F60))return -540;
 D_00167F64=1;
 return 0;
}
