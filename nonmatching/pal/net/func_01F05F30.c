/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 15/188 (11 words differ).
 * First differing words at +0x30, +0x34, +0x38, +0x50.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01F05F30__pal nonmatching/pal/net/func_01F05F30.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[8];
    void *ctx;
} Owner;
typedef struct {
    void *value;
    u8 pad[24];
} Entry;
typedef struct {
    u8 pad[0x80];
    Owner *owner;
    u8 pad84[0x3C];
    Entry *entries[100];
    s32 capacity, unused, count;
} List;
extern char D_0019E280[];
extern void func_01F0C090(char *, s32);
extern void *func_01EF04A4(void *, s32, u32, s32, char *);

s32 func_01F05F30__pal(List *list, void *value) {
    Entry *entry;
    if (!value)
        func_01F0C090(D_0019E280, 0x253);
    if (list->capacity > 100)
        func_01F0C090(D_0019E280, 0x254);
    if (list->count < list->capacity) {
        entry = func_01EF04A4(list->owner->ctx, sizeof(Entry), 0, 0x258, D_0019E280);
        entry->value = value;
        list->entries[list->count] = entry;
        list->count++;
        return 1;
    }
    return 0;
}
