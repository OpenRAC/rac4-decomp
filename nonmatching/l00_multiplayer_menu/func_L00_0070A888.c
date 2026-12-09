/* cflags: -mno-split-addresses */
/*
 * SIZE ours 364 / disc 460. Factoring repeated message setup changes branch layout and stack allocation.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0070A888 nonmatching/l00_multiplayer_menu/func_L00_0070A888.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0, f4, f8;
    char padC[0xF];
    char message[0x185];
} Type1;

typedef struct {
    s32 id;
    char name[1];
} Type2;

typedef struct {
    u8 pad0[0x3C];
    Type2 *selection;
} Type3;

Type3 *D_002233A4 = 0;
s32 D_00220A48 = 0, D_00220A44 = 0, D_00220A58 = 0, D_00220A54 = 0, D_00220A4C = 0;
u8 D_00220A60 = 0, D_00220A5C = 0;
extern s32 D_003F3D58[];
extern char D_003F3D78[];

extern void func_L00_0070ADF0(void);
extern const char *func_0045E038(s32);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_L00_00709AC8(void *);

/* Choose and submit a menu message based on the selection state. */
s32 func_L00_0070A888(s32 action, const Type1 *input) {
    Type1 record;
    s32 text;

    if (action == 1) {
        func_L00_0070ADF0();
        D_00220A5C = 0;
        return 2;
    }
    if (action == 0) {
        return 1;
    }
    if (D_002233A4->selection->id == -1) {
        record.f0 = D_003F3D58[3];
        record.f4 = 1;
        record.f8 = input->f8;
        func_0011A9EC(record.message, func_0045E038(0x33E3));
    } else {
        if (D_00220A48 != -1 && D_00220A44 != -1) {
            text = 0x33E2;
        } else if (D_00220A60 || (D_00220A58 != -1 && D_00220A54 != -1)) {
            text = 0x33E5;
        } else {
            if (D_00220A5C) {
                return D_00220A4C == input->f8 ? 2 : 1;
            }
            D_00220A5C = 1;
            D_00220A4C = input->f8;
            func_0011D920(D_003F3D78, func_0045E038(0x33E6), input->message);
            return 0;
        }
        record.f0 = D_003F3D58[3];
        record.f4 = 1;
        record.f8 = input->f8;
        func_0011D920(record.message, func_0045E038(text), D_002233A4->selection->name);
    }
    func_L00_00709AC8(&record);
    return 2;
}

