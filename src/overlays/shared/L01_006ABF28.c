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

void func_L01_006ABF28(FlagContext *context, s32 index)
{
    FlagEntryView *entry = (FlagEntryView *)((u8 *)context + index * 0x50);
    FlagSource *source = context->source;
    u32 mask = entry->mask;

    if (source->flags & mask)
        entry->active = 1;
    else
        entry->active = 0;
}
