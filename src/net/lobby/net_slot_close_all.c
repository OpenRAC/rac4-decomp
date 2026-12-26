/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 code; s32 f4; s32 f8; } SlotCloseEvent;
typedef void (*Cb)(s32, s32, s32, SlotCloseEvent *, s32, s32, s32, s32);
typedef struct { char _p0[8]; s32 f8; char _pC[0xC]; Cb f18; s32 f1C; char _p20[0x10]; } Ent;
extern Ent net_slot_table[32];
extern void *libc_memset(void *, s32, u32);
/* Calls the callback of every slot in use with an event of code -937 and then zeroes the slot. */
void net_slot_close_all(void) {
    SlotCloseEvent event;
    Ent *slot;
    s32 i;
    event.code = -0x3A9;
    event.f4 = 200;
    event.f8 = 0;
    slot = net_slot_table;
    for (i = 0; i < 32; i++, slot++) {
        if (slot->f18 != 0) {
            slot->f18(1, event.code, slot->f8, &event, 0, 0, 0, slot->f1C);
            libc_memset(slot, 0, sizeof(Ent));
        }
    }
}
