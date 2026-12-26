/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[8];
    void *f08;
    s32 f0C;
    u8 pad10[0x70];
    void *f80;
} RtcommSock;

extern u8 rtcomm_socket_vtable[];
extern u8 rtcomm_socket_interface_vtable[];
extern void svsock_init(RtcommSock *, s32);
extern void rtcomm_sock_set_nonblocking(RtcommSock *, s32);

static inline void set_vt(RtcommSock *o, void *a, void *b)
{
    o->f08 = a;
    o->f80 = b;
}

/* Constructs the object: runs the base constructor, sets its two tables and enables it. It is declared with a result it never sets. */
s32 rtcomm_sock_init(RtcommSock *object, s32 heap)
{
    svsock_init(object, heap);
    set_vt(object, rtcomm_socket_vtable, rtcomm_socket_interface_vtable);
    rtcomm_sock_set_nonblocking(object, 1);
    object->f0C = 0;
}
