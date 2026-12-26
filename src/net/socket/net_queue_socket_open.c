/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *,s32,s32);
/* Queues command 2 with the socket id without waiting for the reply. */
s32 net_queue_socket_open(s32 a,s32 b,u8 *socket)
{
 s32 request[4]; s32 response[20]; response[17]=0; response[16]=0; libc_memset(request,0,12); request[0]=2; request[1]=*(s32*)(socket+0x10); return net_queue_record(request,12,response);
}
