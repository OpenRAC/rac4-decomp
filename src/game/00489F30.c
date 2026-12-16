#include "common.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[6];
    u16 serial;
    u16 f12;
    u32 f14;
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

extern AudioEntry D_00355DC0[];
extern void func_00489EF0(void *);
extern void func_0048A9F8(void *, AudioEntry *);
extern u32 func_0048A9A8(s32, AudioEntry *);
s32 func_0048A8B0(s32, AudioEntry **);

s32 D_0021F358 = 0;

/* Reset the three entries and mark them all available. */
void func_00489F30(void *manager)
{
    AudioEntry *entry;
    AudioEntry *end;

    D_0021F358 = 3;
    entry = D_00355DC0;
    end = entry + 3;
    do {
        func_0048A9F8(manager, entry);
        entry->state = 0;
        entry++;
    } while ((s32)entry < (s32)end);
}

/* Initialize and register an idle entry. */
u32 func_0048A170(s32 a0, s32 a1, s32 a2, u32 a3, s32 a4)
{
    u32 result = 0xFFFFFFFF;
    AudioEntry *p = NULL;

    if (func_0048A8B0(a0, &p) != 0) {
        func_0048A9F8((void *)a0, p);
        p->f12 = a4;
        p->kind = a2;
        p->id = a1;
        p->f14 = a3;
        p->state = 1;
        result = func_0048A9A8(a0, p);
    }
    return result;
}

/* Take the first idle entry and reset its tail block. */
s32 func_0048A8B0(s32 manager, AudioEntry **out)
{
    s32 found = 0;
    s32 i;
    AudioEntry *entry;

    for (i = 0; i < 3; i++) {
        entry = D_00355DC0 + i;
        if (entry->state == 0) {
            D_0021F358--;
            *out = entry;
            func_00489EF0(entry->pad30);
            found = 1;
            break;
        }
    }
    if (!found) {
        /* The failure path still counts down over all three slots. */
        for (i = 2; i >= 0; i--) {
        }
    }
    return found;
}

/* Return an entry to the pool and invalidate its serial number. */
void func_0048A950(void *arg0)
{
    AudioEntry *entry = arg0;

    D_0021F358++;
    entry->serial = 0xFFFF;
    entry->state = 0;
}
