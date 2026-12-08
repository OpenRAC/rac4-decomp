/* cflags: -mno-split-addresses */
/*
 * SIZE ours 404 / disc 396. Snapshot loops reuse globals and update record pointers with different register allocation and branch scheduling.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00703588 nonmatching/shared/func_L00_00703588.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    void *data;
} Type1;

typedef struct {
    u8 pad0[0x2F28];
    Type1 *record;
} Type2;

typedef struct {
    u8 pad0[0x10];
    s32 selection;
    u8 pad14[0x23C];
    u8 f250;
    u8 pad251[7];
    s32 f258;
} Type3;

extern Type3 D_00172160;
extern s32 D_0021E734;
extern u8 D_00171D38[];
s32 *D_0021DDA4 = 0;
u8 *D_0021DFE8 = 0;
extern u8 D_002124F0[], D_002121A0[][0xC0];

extern void func_00453718(void *, const void *, s32);
extern Type2 *func_00510BE8(s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void func_01E9E798(void);
extern void func_0015C760(void);

/* Snapshot the active records and refresh menu state when the selection matches. */
s32 func_L00_00703588(s32 unused0, s32 unused1, s32 unused2, const u8 *input) {
    u8 selection;
    s32 i;
    func_00453718(&selection, input, 1);
    if ((selection == 0xFF ? -1 : (s32)(selection & 0xF)) == D_00172160.selection) {
        D_0021E734 = 1;
        D_00171D38[5] = 0;
        for (i = 0; i < *D_0021DDA4; ++i) {
            Type2 *object = func_00510BE8(i);
            if (object && object->record && object->record->data) {
                func_00453718(D_002121A0[i], object->record->data, 0xC0);
            }
        }
        func_00453718(D_002124F0, D_0021DFE8, 0x1C4);
        D_0021DFE8 = D_002124F0;
        func_0015C750(D_00172160.selection);
        func_0015B370();
        func_01E9E798();
        func_0015C760();
        D_00172160.f250 = 1;
        D_00172160.f258 = 1;
        for (i = 0; i < *D_0021DDA4; ++i) {
            Type2 *object = func_00510BE8(i);
            if (object && object->record) {
                object->record->data = D_002121A0[i];
            }
        }
    }
    return 1;
}

