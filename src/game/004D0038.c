#include "common.h"

extern s32 func_0045E038(s32);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00505238(s32 handle, u32 value);

extern u8 D_0021DE30[8];
extern u8 D_0021DE50[8];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    s32 f1C[21];
    s32 *f70;
} Type1;

/* Step a wrapped byte option value up or down and update its UI label if present. */
void func_004D0038(Type1 *arg0, s32 arg1) {
    u8 *p = &D_0021DE30[arg0->f0];

    if (arg1 != 0) {
        if (*p != 0) {
            (*p)--;
        } else {
            *p = arg0->f8 - 1;
        }
    } else {
        (*p)++;
        *p %= arg0->f8;
    }

    if (D_0021DE30[arg0->f0] != 0) {
        D_0021DE50[arg0->f0] = 1;
    }

    if (arg0->f70 != 0) {
        func_00505238(func_004A1A60(arg0->f70 + 1, 2), func_0045E038(arg0->f1C[D_0021DE30[arg0->f0]]));
    }
}
