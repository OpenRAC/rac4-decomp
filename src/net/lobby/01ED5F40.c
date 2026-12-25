/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 f0, f4, f8; } Obj;
extern void *libc_memset(void *, s32, u32);
extern s32 net_lobby_connection;
/* Fills a 12-byte record with the current connection id and 1. Returns 0, or -21 for a null
   record. */
s32 func_01ED5F40(Obj *record) {
    if (record == 0) {
        return -0x15;
    }
    libc_memset(record, 0, 0xC);
    record->f0 = net_lobby_connection;
    record->f4 = 1;
    return 0;
}
