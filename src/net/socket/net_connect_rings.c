/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { char data[16]; } Key;
typedef struct { int size; void *data; } Desc;
extern char net_receive_ring_storage[],net_send_ring_storage[],*libnetc_version_string,str_ee_version[],str_iop_version[];
extern int net_rings_connected,net_receive_ring,net_send_ring;
extern void * libc_memset(void*,int,int);
extern void * libc_strcpy(char*,char*);
extern s32 libc_printf(char*,...);
extern int libc_strlen(char*),net_ring_create(Desc*,int*),net_ring_get_descriptor(int,Key*),net_rpc_call(int,int,char*,int,int),net_ring_set_remote_descriptor(int,Key*),libc_strcmp(char*,char*);
/* Creates the two 8 KiB rings, exchanges their descriptors with the module through RPC command
   55 and checks the echoed string. Returns 0 or a negative error. */
int net_connect_rings(int client,char *buffer)
{
 Key key,*a,*b;
 Desc config;
 char *p;
 int size;
 libc_memset(net_receive_ring_storage,0,32);
    p = buffer;
 libc_memset(net_send_ring_storage,0,32);
 net_rings_connected=0;
 size=libc_strlen(libnetc_version_string)+36;
 config.size=8192;config.data=net_receive_ring_storage;
 if(net_ring_create(&config,&net_receive_ring))return -543;
 config.size=8192;config.data=net_send_ring_storage;
 if(net_ring_create(&config,&net_send_ring))return -543;
 p+=4;
 if(net_ring_get_descriptor(net_receive_ring,&key))return -540;
 a=(Key*)p;*a=key;p+=16;
 if(net_ring_get_descriptor(net_send_ring,&key))return -540;
 b=(Key*)p;*b=key;p+=16;
 libc_strcpy(p,libnetc_version_string);
 if(net_rpc_call(client,55,buffer,size,size)<0)return -542;
 if(net_ring_set_remote_descriptor(net_receive_ring,a))return -540;
 if(net_ring_set_remote_descriptor(net_send_ring,b))return -540;
 libc_printf(str_ee_version,libnetc_version_string);
 libc_printf(str_iop_version,p);
 if(libc_strlen(p)!=libc_strlen(libnetc_version_string))return -540;
 if(libc_strcmp(p,libnetc_version_string))return -540;
 net_rings_connected=1;
 return 0;
}
