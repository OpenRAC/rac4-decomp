/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 400/396. Compares tagged fields after the records report the same type. The paired address/length locals give the retail frame, with four bytes of extra code and register differences.
 * Reproduce with tools/check_func.py --version pal func_L00_0052E250 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0052E250
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0052E250.c --diff. */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    void *nested;
} PalComparedValue;

typedef struct {
    u8 pad00[0xC];
    PalComparedValue *value;
} PalComparedRecord;

extern s32 func_L00_0052D6C0(void *);
extern s32 func_L00_0051D438(PalComparedRecord *);
extern s32 func_L00_005262E0(void *, s32, s32 *, s32 *);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_L00_00538CE0(void *, void *);

s32 func_L00_0052E250(void *handle, PalComparedRecord *other)
{
    PalComparedRecord *record = (PalComparedRecord *)func_L00_0052D6C0(handle);
    s32 result = 0;
    s32 type = func_L00_0051D438(record);
    struct { s32 data, length; } first, second;
    s32 *firstLength = &first.length;
    s32 *secondLength = &second.length;

    if (type != func_L00_0051D438(other)) {
        return result;
    }
    switch (type) {
    case 6:
        if (func_L00_005262E0(record->value, 0x10, &first.data, firstLength) != 0 ||
            func_L00_005262E0(other->value, 0x10, &second.data, secondLength) != 0 ||
            *firstLength != *secondLength ||
            func_0011A2DC((const void *)first.data, (const void *)second.data, *firstLength) != 0) {
            return result;
        }
        if (func_L00_005262E0(record->value, 0x11, &first.data, firstLength) != 0 ||
            func_L00_005262E0(other->value, 0x11, &second.data, secondLength) != 0 ||
            *firstLength != *secondLength) {
            return result;
        }
        if (func_0011A2DC((const void *)first.data, (const void *)second.data, *firstLength) == 0) {
            result = 1;
        }
        break;
    case 0x74:
        if (func_L00_00538CE0(record->value->nested, other->value->nested) == 0) {
            result = 1;
        }
        break;
    case 0x1C:
        break;
    }
    return result;
}
