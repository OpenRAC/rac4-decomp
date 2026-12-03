/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss.
 * SIZE ours 272 / disc 276. Forwarding through the existing dispatch record layout
 * and filling slots by index avoids forming pointers before either array.
 * Aligned differences fall from 40 to 21. The key construction and return
 * schedule still differ. The wider 376-byte extent includes two further entries.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_004FE0C8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FE0C8.c --diff
 */
#include "common.h"

#include "pal/menu_dispatch.h"

typedef s32 (*CmpFn)(void *, void *);

extern s32 D_004990C4[];
extern PalMenuDispatchRecord D_00498F28[];
extern PalMenuDispatchRecord *D_00466B30[];
extern void func_001203C0(void *, u32, u32, CmpFn);
extern void *func_L00_0051D060(void *, void *, s32, s32, CmpFn);
extern s32 func_L00_00500430(void *, void *);

// Finds the sorted record whose key matches the three bytes at arg0.
PalMenuDispatchRecord *func_L00_004FE0C8(u8 *arg0) {
    PalMenuDispatchRecord key;
    PalMenuDispatchRecord *keyptr;
    PalMenuDispatchRecord **found;
    PalMenuDispatchRecord *record;
    s32 count;

    keyptr = &key;
    if (D_004990C4[0] != 0) {
        D_004990C4[0] = 0;
        count = 7;
        do {
            D_00466B30[count] = &D_00498F28[count];
        } while (--count >= 0);
        func_001203C0(D_00466B30, 8, 4, func_L00_00500430);
    }
    key.f08 = ((s64)arg0[0] << 16) | arg0[2] | (((s64)arg0[1] << 8) | 0x02000000);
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
