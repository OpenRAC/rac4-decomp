#include "common.h"

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

extern E_001F1480 D_001F1480[];
extern u32 D_0021DAF0;
extern s32 D_0021DE98;

extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);

s32 func_L01_00572AD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
    E_001F1480 *e;
    u32 v;

    e = &D_001F1480[arg1];
    if (e->count >= arg2) {
        return func_0045DFC8(arg0, arg1, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    if (e->count <= 0xFFFE) {
        e->count++;
    }
    v = D_0021DAF0;
    if (e->unk4 < v) {
        e->unk4 = v;
    }
    e->unk8 = e->unk8 | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
    return 0;
}
