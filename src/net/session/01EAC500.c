/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

void libc_memset(void *, s32, s32);
s32 dme_heap_calloc(void **, s32);

/* Allocates and clears the table at *arg0: 0 when done, 0xDAC4 when that fails, 0xDAC5 when one exists. */
s32 net_id_table_create(void **arg0) {
    if (*arg0 == NULL) {
        if (dme_heap_calloc(arg0, 0xC) != 0) {
            return 0xDAC4;
        }
        libc_memset(*arg0, 0, 0xC);
        return 0;
    }
    return 0xDAC5;
}

typedef struct { u16 f0; u16 f2; } Slot;
typedef struct { s32 f0; u32 f4; Slot *f8; } Table;

extern s32 func_01EAC9A8(u32, Table *);
extern s32 func_01EACA50(u32, Table *);
extern void net_id_table_store(s32, s32, Table *);

/* Claims for an owner every free number whose bit is set in the mask and clears the bits of those already taken; 0 when at least one was claimed. */
s32 func_01EAC500(u8 *bits, u32 count, u32 first, u32 owner, Table *table) {
    u16 claimed = 0;
    u16 last;
    u32 i;
    u32 j;
    u32 number;
    u8 mask;

    if (bits == NULL) {
        return 0xDAC2;
    }
    if (table == NULL) {
        net_id_table_create(&table);
    }
    last = count * 8 + first - 1;
    if ((u16)table->f4 == 0) {
        if (func_01EAC9A8(last, table) != 0) {
            return 0xDAC4;
        }
    }
    if (last >= table->f4) {
        if (func_01EACA50(last, table) != 0) {
            return 0xDAC4;
        }
    }
    for (i = 0; i < count; i++) {
        number = i * 8 + first;
        for (j = 0; j < 8; j++, number++) {
            mask = 1 << j;
            if (bits[i] & mask) {
                if (table->f8[(u16)number].f0 == 0xFFFF) {
                    net_id_table_store((u16)number, owner, table);
                    claimed++;
                } else {
                    bits[i] &= ~mask;
                }
            }
        }
    }
    return claimed ? 0 : 0xDAC2;
}
