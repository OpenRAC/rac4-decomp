#include "common.h"
#include "names/pal/game.h"

typedef void (*Callback)(void *, s32);
extern void *moby_get_motion_vars_pal(void *);

typedef struct Descriptor {
    u8 unknown0[5];
    u8 action;
    u8 unknown6[2];
    u32 flags;
} Descriptor;

static inline Descriptor *getDescriptor(void *object)
{
    u32 address = (u32)object;
    u32 index = *(u8 *)(address + 0x54);
    u32 table = *(u32 *)(address + 0x24);
    u32 asset = *(u32 *)(table + (index << 2) + 0x48);
    u32 metadata = *(u32 *)(asset + 0x18);
    return *(Descriptor **)(metadata + 4);
}

/* Ends action `action` on a moby if it is the current one and calls its callback with event 4;
   `lock` nonzero keeps the moby locked for the length of that call. Returns 0 without
   motion data, else 1. */
s32 moby_stop_action(void *moby, s32 action, s32 lock)
{
    u32 motion;
    Callback callback;
    Descriptor *descriptor;
    u32 anim_flags;

    motion = (u32)moby_get_motion_vars_pal(moby);
    if (motion == 0) {
        return 0;
    }
    if (*(u8 *)(motion + 0x33) != action) {
        return 1;
    }
    if (action <= 0) {
        return 1;
    }
    *(s32 *)(motion + 0x4) &= -0x81;
    *(s32 *)(motion + 0x4) &= 0xFFFDFFFF;
    *(s32 *)(motion + 0x4) &= -0x1001;
    callback = *(Callback *)(motion + 0x6C);
    *(s32 *)(motion + 0xC) = 1;
    *(u8 *)(motion + 0x33) = 0;
    *(Callback *)(motion + 0x6C) = 0;
    descriptor = getDescriptor(moby);
    if (descriptor->action == 0 || *(void **)(motion + 0x5C) == 0) {
        anim_flags = descriptor->flags;
    } else {
        descriptor = getDescriptor(*(void **)(motion + 0x5C));
        anim_flags = descriptor->flags;
    }
    if ((anim_flags & 2) != 0) {
        *(s32 *)(motion + 0x4) |= 0x800;
    }
    if (lock != 0) {
        *(s32 *)(motion + 0x4) |= 0x80;
    }
    if (callback != 0) {
        callback(moby, 4);
    }
    if (lock != 0) {
        *(s32 *)(motion + 0x4) &= -0x81;
    }
    return 1;
}
