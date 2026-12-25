/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
};

s32 func_01EA74A0();
s32 rt_socket_close(s32);
s32 dme_heap_free(void *);
s32 func_01EC26C8(s32);

/* Closes the transport's socket, frees its two buffers and the object at +0x10, and returns 0. */
s32 func_01EC21C8(Type1 *transport) {
    s32 temp_v1;

    rt_socket_close(transport->f0);
    dme_heap_free((void *)((u8 *)transport + 0x58));
    dme_heap_free((void *)((u8 *)transport + 0x5C));
    temp_v1 = transport->f10;
    if (temp_v1 != 0) {
        func_01EC26C8(temp_v1);
        transport->f10 = 0;
    }
    func_01EA74A0();
    return 0;
}
