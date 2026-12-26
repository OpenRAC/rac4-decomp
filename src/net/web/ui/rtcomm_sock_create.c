/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RtcommSock RtcommSock;
typedef struct { char _p0[0x48]; s32 (*f48)(RtcommSock *); } RtcommSockVtable;
struct RtcommSock { char _p0[8]; RtcommSockVtable *vt; };
extern char str_rtcomm_sock_cpp[];
extern void assert_fail(const char *, s32);
extern RtcommSock *svsock_alloc(s32, void *);
extern void rtcomm_sock_init(RtcommSock *, void *);
/* Creates a 0xA0-byte object on the given heap, constructs it and asserts that it was made and
   reports no error. */
RtcommSock *rtcomm_sock_create(void *heap) {
    RtcommSock *object = svsock_alloc(0xA0, heap);
    rtcomm_sock_init(object, heap);
    if (object == 0) {
        assert_fail(str_rtcomm_sock_cpp, 0x2F);
    }
    if (object->vt->f48(object)) {
        assert_fail(str_rtcomm_sock_cpp, 0x30);
    }
    return object;
}
