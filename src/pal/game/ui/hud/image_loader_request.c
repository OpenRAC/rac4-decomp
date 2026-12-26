#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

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
} ImageLoader;
extern s32 disc_read_is_busy(void);
extern void disc_read_wait(s32);
typedef void (*Completion)(s32, s32);
extern s32 disc_read_start_pal(s32, void *, s32, s32, const void *, Completion, s32);
/* Starts reading the chosen table entry from disc into the loader's buffer, or queues it when
   the disc is busy. Returns whether the request was accepted. */
s32 image_loader_request(ImageLoader *loader, s32 index)
{
    s32 result = 0;
    if (loader->table && loader->buffer && (loader->state ^ 4) != 0 && (loader->state ^ 8) != 0) {
        if (disc_read_is_busy() == 0) {
            s32 size = *(s32 *)((u32)index * 8 + (u32)loader->table + 4);
            if (size > 0) {
                Entry *entry;
                loader->selected = index;
                result = 1;
                disc_read_wait(1);
                entry = (Entry *)((u32)loader->selected * 8 + (u32)loader->table);
                disc_read_start_pal(0, loader->buffer, entry->offset + loader->base, entry->size, 0, 0, 0);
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
