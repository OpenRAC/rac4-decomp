/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
extern void *D_1B23C8[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E[2];
    s32 f30;
} Ent;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2[2];
    u16 f4;
    u8 f6[2];
    u8 f8;
    u8 f9[3];
    s32 fC;
} Key;

/* Finds the table entry matching the key, or claims a free one and fills it in. */
Ent *dme_find_assembly(s32 connection, s32 client, s32 sender, Key *fragment) {
    s32 *table = (s32 *)D_1B23C8;
    Ent *entry = 0;
    u32 free_slot = -1;
    Ent *e;
    s32 *p;
    u32 i;

    if (table[0] == 0 && (dme_heap_calloc(table, 0x3400) != 0 || table[0] == 0)) {
        return 0;
    }
    i = 0;
    do {
        e = (Ent *)D_1B23C8[0] + i;
        if (e->f0 != 0) {
            if (e->f18 == connection && e->f1C == client && e->f20 == sender && e->f8 == fragment->f8 && e->f4 == fragment->f4 && e->fC == fragment->fC) {
                if (e->f2C == fragment->f0) {
                    if (e->f2D == fragment->f1) {
                        entry = e;
                        break;
                    }
                }
            }
        } else if (free_slot == -1) {
            free_slot = i;
        }
        i++;
    } while (i < 256);
    if (entry == 0) {
        if (free_slot != -1) {
            entry = (Ent *)D_1B23C8[0] + free_slot;
            p = &entry->f30;
            libc_memset(entry, 0, 0x34);
            entry->f0 = 1;
            entry->f18 = connection;
            entry->f1C = client;
            entry->f20 = sender;
            entry->f2C = fragment->f0;
            entry->f2D = fragment->f1;
            entry->f4 = fragment->f4;
            entry->f8 = fragment->f8;
            entry->fC = fragment->fC;
            dme_heap_calloc(p, (u32)entry->fC);
            if (*p == 0) {
                dme_heap_free(p);
                entry->f0 = 0;
                entry = 0;
            }
        }
    }
    return entry;
}
