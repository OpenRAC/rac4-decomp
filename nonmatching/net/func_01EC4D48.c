/* Not matching yet: SIZE ours 172 / disc 168 (tools/try_func.py func_01EC4D48 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 172 / disc 168.
 *
 * The final buffer failure branch reloads the context and shifts cleanup by one word.
 * The allocator still reserves 0x2E0 bytes. The two queue fields use the tracked NetTransferQueue layout and the initializer takes a signed 64-bit size.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC4D48 nonmatching/pal/net/func_01EC4D48.c --diff
 */
#include "net_transfer_record.h"

typedef struct {
    u8 pad00[8];
    s32 key;
    u8 pad0C[0x40];
    s32 first;
    s32 second;
    NetTransferQueue low_buffer;
    NetTransferQueue high_buffer;
    u8 pad84[0x2E0 - 0x84];
} NetContext;

extern s32 func_01EA9550(s32 *memory, s64 size);
extern s32 func_01EA6C60(NetTransferQueue *queue, s64 size, s32 address);

/* Allocates the context and initializes its two circular buffers. */
NetContext *func_01EC4D48(s32 key, s32 first, s32 second)
{
    s32 address = 0;

    func_01EA9550(&address, sizeof(NetContext));
    if (address != 0) {
        ((NetContext *)address)->key = key;
        if (func_01EA6C60(&((NetContext *)address)->high_buffer, first, 0) == 0) {
            ((NetContext *)address)->first = first;
            if (func_01EA6C60(&((NetContext *)address)->low_buffer, second, 0) == 0) {
                ((NetContext *)address)->second = second;
                return (NetContext *)address;
            }
        }
    }
    func_01EC4DF0(address);
    return NULL;
}
