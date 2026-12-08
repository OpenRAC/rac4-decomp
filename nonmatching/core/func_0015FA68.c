/* SIZE ours 892 / disc 932: record construction and copy code differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0015FA68 nonmatching/core/func_0015FA68.c --diff
 */
#include "vu0.h"

typedef struct {
    s32 f0;
    void *f4;
    s16 f8;
    s16 fA;
    u8 fC[0xAC4];
} Type1;

typedef union {
    u8 bytes[0xC0];
    vu0_q vec[12];
} Type2;

typedef struct {
    s32 values[10];
} Type3;

extern Type1 D_01F31380[];
extern Type2 D_002121A0[];
extern u8 D_00172160[];
extern u8 D_00171D38[];
extern Type3 D_00171E00[];
extern Type3 D_00171E78[];
extern Type3 D_00171EF0[];
extern s32 D_0021DBD4[];
extern char D_0021DFF8[];
s32 D_0021DE10 = 0;

extern void *func_0011A518(void *, s32, u32);
extern s32 func_0015C6E8(s32);
extern s32 func_01EC93E8(s32 *, s32, s32, s32, s32, s32, s32, Type2 *, char *, s32);
extern s32 func_01EC94C0(u8 **, s32);
extern s32 func_01EC96C0(s32, s32);
extern s32 func_01EC9530(s32);

s32 func_0015FA68(s32 index, const vu0_q *vector, const f32 *position,
                  s32 arg3, s32 arg4, s32 arg5, s32 arg6, Type1 **out, f32 scale) {
    Type1 *entry = &D_01F31380[index];
    Type2 info;
    s32 handle;
    u8 *record;
    s32 i;

    entry->fA = 1;
    entry->f8 = 1;
    if (out != NULL) {
        *out = NULL;
    }
    if (entry->f4 != NULL) {
        if (out != NULL) {
            *out = entry;
        }
        return 1;
    }
    func_0011A518(&info, 0, sizeof(info));
    *(s32 *)(info.bytes + 0x34) = *(s32 *)(D_00172160 + 0x34);
    *(s32 *)(info.bytes + 0x38) = func_0015C6E8(0);
    *(s32 *)(info.bytes + 0x3C) = arg3;
    *(s32 *)(info.bytes + 0x40) = arg4;
    *(f32 *)(info.bytes + 0x44) = scale;
    *(s32 *)(info.bytes + 0x48) = arg5;
    *(s32 *)(info.bytes + 0x1C) = *(s32 *)(D_00172160 + 0x218);
    info.vec[0] = *vector;
    for (i = 31; i >= 0; --i) {
        info.bytes[0x94 + i] = 0xFF;
    }
    *(u16 *)(info.bytes + 0xB8) = 0;
    *(u16 *)(info.bytes + 0xBA) = D_00171D38[0xA8 + index];
    for (i = 0; i < 3; i++) {
        ((s32 *)(info.bytes + 0x58))[i] = D_00171E00[i].values[index];
        ((s32 *)(info.bytes + 0x64))[i] = D_00171E78[i].values[index];
        ((s32 *)(info.bytes + 0x70))[i] = D_00171EF0[i].values[index];
    }
    *(f32 *)(info.bytes + 0x10) = position[0];
    *(f32 *)(info.bytes + 0x14) = position[1];
    *(f32 *)(info.bytes + 0x18) = position[2];
    *(s32 *)(info.bytes + 0x54) = index;
    __builtin_memcpy(info.bytes + 0x7C, D_00172160 + 0x164, 24);
    if (*(s32 *)(D_00172160 + 0x258) == 0) {
        s32 mode;

        if (func_01EC93E8(&handle, 1, 2, 0, 0, 0, 0, &info, D_0021DFF8,
                         D_0021DBD4[0]) != 0 ||
            func_01EC94C0(&record, handle) != 0 || record == NULL) {
            return 1;
        }
        entry->f4 = *(void **)(record + 0x1C);
        mode = D_0021DE10;
        if (mode <= 0 || (u32)(mode - 41) < 40 || mode == 0x1A0A || mode == 0x25EC) {
            func_01EC96C0(-1, handle);
        }
    } else {
        D_002121A0[index] = info;
        entry->f4 = &D_002121A0[index];
    }
    if (*(s32 *)(D_00172160 + 0x258) == 0) {
        s32 mode = D_0021DE10;
        if (mode <= 0 || (u32)(mode - 41) < 40 || mode == 0x1A0A || mode == 0x25EC) {
            func_01EC9530(handle);
        }
    }
    entry->f0 = *(s32 *)(D_00172160 + 0x10);
    if (out != NULL) {
        *out = entry;
    }
    return 0;
}
