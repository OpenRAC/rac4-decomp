/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct RpcClient {
    u8 pad0[0x30];
    s32 buffer_capacity;
} RpcClient;

s32 libc_strcpy(s32, s32);
s32 libc_strlen(s32);

/* Copies a string with its terminator into the packet at word_index. Returns the bytes copied, 0
   for a null string, or -0x21F when it does not fit. */
s32 net_rpc_copy_name(RpcClient *client, s32 packet, s32 word_index, s32 str)
{
    s32 capacity = client->buffer_capacity - word_index * 4;
    s32 length;
    if (str == 0) {
        return 0;
    }
    length = libc_strlen(str) + 1;
    if (length < 0 || capacity < length) {
        return -0x21F;
    }
    libc_strcpy(packet + word_index * 4, str);
    return length;
}
