#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_game_time[];
extern void *moby_active_list_tail;
extern void *func_006AA550(void *, void *, void *);

/* Once more than 260 ticks have passed since the entry's start time, calls its callback on its
   object. It does so when the object has a nonzero word at +0x28 or is `moby_active_list_tail`, or when
   func_006AA550 returns an object with a set byte at +0x2C. */
void guber_ref_expire(u8 *entry) {
    void *object = *(void **)(entry + 0x10);
    void *callback;
    void *found;

    if (object == 0) {
        return;
    }
    callback = *(void **)(entry + 0x14);
    if (callback == 0) {
        return;
    }
    if (level_game_time[0] <= *(s32 *)(entry + 0x18) + 0x104) {
        return;
    }
    if (*(s32 *)((u8 *)object + 0x28) != 0 || object == moby_active_list_tail) {
        ((void (*)(void *, s32))callback)(object, 0);
        return;
    }
    found = func_006AA550(object, object, callback);
    if (found != 0 && *(u8 *)((u8 *)found + 0x2C) != 0) {
        ((void (*)(void *, s32))*(void **)(entry + 0x14))(*(void **)(entry + 0x10), 0);
    }
}
