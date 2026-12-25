/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u16 key;
    u16 f2;
} Ent;

typedef struct {
    s32 f0;
    u32 f4;
    Ent *f8;
} Tbl;

typedef struct {
    u8 pad0[0x40C];
    Tbl *f40C;
    u8 pad410[0x474 - 0x410];
    s32 f474;
    u8 pad478[0x4A0 - 0x478];
    s32 f4A0;
} Obj;

typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    u8 pad18[0x80 - 0x18];
    s32 (*f80)(s32, s32, u8, u8 *, s32, u16 *, s32, u16);
} Ops;

extern Ops *net_transport_api[];
extern void libc_memset(void *, s32, s32);

/* Collects the table entries whose owner is the local key into a bitmap of at most 0x3F8 entries
   and sends each run through the transport with command 0xB, probably to release them. */
void func_01EA6A58(Obj *connection, s32 flags)
{
    u8 bitmap[0x80];
    u16 key;
    u16 i;
    s32 run_open;
    s32 run_start;
    u8 last_byte;
    s32 offset;
    s32 byte_index;

    if (connection->f4A0 == 0 || connection->f40C->f0 == 0) {
        return;
    }
    libc_memset(bitmap, 0, 0x7F);
    last_byte = 0;
    run_start = 0;
    run_open = 0;
    if (net_transport_api[0]->f14(connection->f474, &key) != 0) {
        return;
    }
    for (i = 0; i < connection->f40C->f4; i++) {
        if (connection->f40C->f8[i].key == key) {
            if (!run_open) {
                run_start = i;
                run_open = 1;
            }
            offset = i - run_start;
            byte_index = offset / 8;
            last_byte = byte_index;
            bitmap[last_byte] |= 1 << (offset - byte_index * 8);
        }
        if (run_open && i == run_start + 0x3F7) {
            run_open = 0;
            if (net_transport_api[0]->f80(connection->f474, run_start, last_byte + 1, bitmap, 0xB, &key, 1, flags) != 0) {
                return;
            }
            libc_memset(bitmap, 0, 0x7F);
        }
    }
    if (run_open) {
        net_transport_api[0]->f80(connection->f474, run_start, last_byte + 1, bitmap, 0xB, &key, 1, flags);
    }
}
