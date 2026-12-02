/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. The 280-byte compiled draft and 276-byte executable body differ in the prologue schedule, key construction and return. The listed 376-byte extent includes two further dispatch entries. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FE0C8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FE0C8.c --diff. */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s64 f8;
    u8 pad10[0x20];
} KeyRecord;

typedef struct {
    s32 f0;
    s32 f4;
    s64 f8;
    u8 pad10[0x18];
} DispatchRecord;

typedef s32 (*CmpFn)(void *, void *);

extern s32 D_004990C4[];
extern DispatchRecord D_00498F28[];
extern DispatchRecord *D_00466B30[];
extern void func_001203C0(void *, u32, u32, CmpFn);
extern void *func_L00_0051D060(void *, void *, s32, s32, CmpFn);
extern s32 func_L00_00500430(void *, void *);

// Finds the sorted record whose key matches the three bytes at arg0.
DispatchRecord *func_L00_004FE0C8(u8 *arg0) {
    KeyRecord key;
    KeyRecord *keyptr;
    DispatchRecord **found;
    DispatchRecord *record;
    DispatchRecord **slot;
    s32 count;

    keyptr = &key;
    if (D_004990C4[0] != 0) {
        D_004990C4[0] = 0;
        record = D_00498F28;
        slot = D_00466B30;
        record += 7;
        slot += 7;
        count = 7;
        do {
            *slot = record;
            count -= 1;
            slot -= 1;
            record -= 1;
        } while (count >= 0);
        func_001203C0(D_00466B30, 8, 4, func_L00_00500430);
    }
    key.f8 = ((s64)arg0[0] << 16) | arg0[2] | (((s64)arg0[1] << 8) | 0x02000000);
    found = func_L00_0051D060(&keyptr, D_00466B30, 8, 4, func_L00_00500430);
    if (found == NULL) {
        return NULL;
    }
    record = *found;
    if (record->f0 == 0) {
        return NULL;
    }
    return record;
}
