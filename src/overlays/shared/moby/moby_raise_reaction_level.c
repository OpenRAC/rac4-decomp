#include "common.h"
#include "names/levels.h"

extern void *func_00595D00(void *);
extern void *func_00595D70(void *);
extern void func_L00_005F6C28(void *, int, int);

/* Moves the object's record up to a stronger reaction level if its state and flags allow it;
   returns 1 when the level was taken. */
s32 moby_raise_reaction_level(void *moby, s32 level) {
    u8 *record = func_00595D00(moby);

    if (record == 0) {
        return 0;
    }
    if (func_00595D70(moby) == 0) {
        return 0;
    }
    if ((*(s32 *)record & 0x40) == 0) {
        return 0;
    }
    if (*(s32 *)(record + 4) & 0x80) {
        return 0;
    }
    if (level <= record[0x32]) {
        return 0;
    }
    if (level < 5 && *(f32 *)(record + 0x104) <= 0.0f) {
        return 0;
    }
    if (level == 4 && (*(s32 *)(record + 4) & 0xE000) == 0) {
        return 0;
    }
    if (level == 3 && (*(s32 *)(record + 4) & 0x6000) == 0) {
        return 0;
    }
    if (level == 2 && (*(s32 *)(record + 4) & 0x2000) == 0) {
        return 0;
    }
    if (record[0x33] != 0) {
        func_L00_005F6C28(moby, record[0x33], 1);
    }
    record[0x32] = level;
    *(s32 *)(record + 0xC) = 1;
    record[0x35] = 0;
    return 1;
}
