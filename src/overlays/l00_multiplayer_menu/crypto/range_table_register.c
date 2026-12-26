/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004FE328 (src/levels/39_multiplayer_menu/L39_004FE1C8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 range_table_count __attribute__((section(".data")));

typedef struct RangeTableObject {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct RangeTableObject *);
} RangeTableObject;

typedef struct IdRange {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} IdRange;
extern IdRange func_00476F88[];

/* Calls the getter to obtain a table object and runs its setup method, then registers an ID
   range for it (blocks of 64 unless flag 2 is set), inserting in order and trimming or removing
   overlapped entries. Returns nonzero on failure. */
s32 range_table_register(s32 getter, s32 low, s32 high, s32 flags) {
    RangeTableObject *(*get_object)(void) = (RangeTableObject *(*)(void))getter;
    RangeTableObject *object;
    s32 result;
    s32 i;
    s32 insert_position = -1;
    s32 f;
    s32 u;

    object = get_object();
    result = object->f8(object);
    if (result != 0) {
        return result;
    }
    if (!(flags & 2)) {
        if (low != -1) {
            low = low * 64 - 63;
        }
        if (high != -1) {
            high = high * 64;
        }
    }
    if (low == -1 || high == -1) {
        if (low == -1) {
            if (object->f0 != 0) {
                low = (object->f0 - 1) * 64 + 1;
            } else {
                low = 0;
            }
        }
        if (high == -1) {
            if (object->f0 != 0) {
                high = object->f0 * 64;
            } else {
                high = 0x7FFFFFFF;
            }
        }
    }
    flags |= 2;
    f = flags & 1;
    insert_position = -1;
    for (i = 0; i < range_table_count; i++) {
        u = func_00476F88[i].fC & 1;
        if (!u && insert_position == -1) {
            insert_position = i;
        }
        if ((f && u) == f) {
            if (!(func_00476F88[i].f4 < low)) {
                break;
            }
        }
    }
    if (i == range_table_count) {
        if (f) {
            i = (insert_position != -1) ? insert_position : 0;
        }
        return range_table_insert(getter, low, high, flags, i);
    }
    result = range_table_insert(getter, low, high, flags, i);
    if (result != 0) {
        return result;
    }
    i++;
    insert_position++;
    if (i == range_table_count) {
        return 0;
    }
    if (f) {
        while ((u = func_00476F88[i].fC & 1) == f) {
            if (high < func_00476F88[i].f8) {
                if (!(high < func_00476F88[i].f4)) {
                    func_00476F88[i].f4 = high + 1;
                    break;
                }
            } else {
                range_table_remove(i);
                insert_position--;
            }
            if (!(i < insert_position)) {
                break;
            }
        }
    } else {
        for (;;) {
            if (!(high < func_00476F88[i].f8)) {
                range_table_remove(i);
                if (!(i < range_table_count)) {
                    goto done;
                }
                continue;
            }
            if (!(high < func_00476F88[i].f4)) {
                func_00476F88[i].f4 = high + 1;
            }
            break;
        }
    }
done:
    return 0;
}
