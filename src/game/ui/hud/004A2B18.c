#include "common.h"
#include "names/core.h"

typedef struct {
    s32 offset, size;
} Entry;
typedef struct {
    s32 state;
    u8 p4[8];
    void *buffer;
    u8 p10[4];
    Entry *table;
    s32 base, selected;
} Transfer;
extern s32 disc_read_is_busy(void);
extern void func_001634A8(s32);
typedef void (*Completion)(s32, s32);
extern s32 func_00163840(s32, void *, s32, s32, const void *, Completion, s32);
/* Starts reading the chosen table entry from disc into the loader's buffer, or queues it when
   the disc is busy. Returns whether the request was accepted. */
s32 func_004A2B18(Transfer *loader, s32 index)
{
    s32 result = 0;
    if (loader->table && loader->buffer && (loader->state ^ 4) != 0 && (loader->state ^ 8) != 0) {
        if (disc_read_is_busy() == 0) {
            s32 size = *(s32 *)((u32)index * 8 + (u32)loader->table + 4);
            if (size > 0) {
                Entry *entry;
                loader->selected = index;
                result = 1;
                func_001634A8(1);
                entry = (Entry *)((u32)loader->selected * 8 + (u32)loader->table);
                func_00163840(0, loader->buffer, entry->offset + loader->base, entry->size, 0, 0, 0);
                loader->state = 4;
            }
        } else {
            loader->selected = index;
            loader->state = 16;
            result = 1;
        }
    }
    return result;
}
