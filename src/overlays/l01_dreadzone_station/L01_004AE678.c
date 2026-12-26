#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

struct Obj;
extern void *respawn_point_get(u8 *);
extern s32 cuboid_contains_point(s32, s32, void *);
extern void moby_set_state(struct Obj *, u8, s32);

typedef struct {
    f32 f0;
    s32 f4;
} Type1;

typedef void (*Callback)(void *, s32, s32, s32, s32);
typedef struct {
    u8 pad0[0xA8];
    f32 fA8;
} Type2;

extern Type2 *hero_pointers[];

/* Clamp the threshold on entry, then notify matching objects below it. */
void func_L01_004AE678(u8 *object)
{
    Type1 *inner = *(Type1 **)(object + 0xAC);
    s32 state = object[0x20];
    s32 i;
    f32 value;

    switch (state) {
    case 0:
        object[0x30] = 0xFF;
        value = 0.0f;
        if (inner->f0 < value)
            inner->f0 = value;
        moby_set_state((struct Obj *)object, 1, -1);
        break;
    case 1: {
        s32 no_key = -1;
        Type2 *entry = hero_pointers[0];
        Type2 **slot = hero_pointers;

        i = 9;
        do {
            if (entry != 0) {
                s32 match = 0;
                f32 threshold = inner->f0;

                value = entry->fA8;
                if (value < threshold) {
                    s32 key = inner->f4;
                    match = key == no_key || cuboid_contains_point((s32)((u8 *)entry + 0xA0), key, 0) != 0;
                }
                if (match & 0xFF) {
                    if (respawn_point_get((u8 *)entry)) {
                        u8 *vtable = *(u8 **)((u8 *)entry + 0x14);
                        Callback callback = *(Callback *)(vtable + 0x3C);
                        callback(entry, 0x92, 1, 0, 1);
                    } else {
                        u8 *vtable = *(u8 **)((u8 *)entry + 0x14);
                        Callback callback = *(Callback *)(vtable + 0x3C);
                        callback(entry, 0x92, 1, 0, 1);
                    }
                }
            }
            slot++;
            i--;
            entry = *slot;
        } while (i >= 0);
        break;
    }
    }
}
