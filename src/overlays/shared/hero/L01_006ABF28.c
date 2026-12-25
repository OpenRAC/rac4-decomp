/* cflags: @ee29 -O2 -G0 -fno-schedule-insns */
#include "common.h"

typedef struct {
    u8 padding[0x1A0];
    u32 flags;
} FlagSource;

typedef struct {
    u8 padding[0x2F00];
    FlagSource *source;
} FlagContext;

typedef struct {
    u8 padding[0x22F8];
    u8 active;
    u8 reserved[7];
    u32 mask;
} FlagEntryView;

/* Sets or clears the active byte of the indexed 0x50-byte entry according to whether the source
   flags share a bit with its mask. */
void func_L01_006ABF28(FlagContext *hero, s32 index)
{
    FlagEntryView *entry = (FlagEntryView *)((u8 *)hero + index * 0x50);
    FlagSource *source = hero->source;
    u32 mask = entry->mask;

    if (source->flags & mask)
        entry->active = 1;
    else
        entry->active = 0;
}
