/* SIZE ours 524 / disc 572: mode selection, iteration and call setup differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L41_0061F8E8 nonmatching/shared/func_L41_0061F8E8.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

typedef struct {
    u8 bytes[16];
} Type2;

extern s32 D_00245C90[];
extern s32 D_002234B8[];
extern Type1 D_0036D620[];
extern s32 D_00398218[];
extern Type2 *D_0021DFE8[];
extern char D_00220738[];

extern void func_00454350(s32);
extern void *func_0045E038(s32);
extern void func_0011D920(char *, const char *, Type2 *, void *, Type2 *);
extern u32 func_0011AB04(const char *);
extern void func_00457648(u64, const char *, s32, f32, f32, f32);

s32 *D_0021DDA4 = NULL;
s32 D_0021DEC4 = 0;

s32 func_L41_0061F8E8(void) {
    s32 y = 390;
    s32 step = 15;
    f32 scale = 1.0f;
    s32 restore;
    s32 *mode;
    s32 count;
    s32 skip;
    s32 index;
    char text[512];

    if (D_00245C90[0] != 0) {
        return 0;
    }
    mode = D_0021DDA4;
    switch (*mode) {
        case 1:
            y = 360;
            restore = D_0021DEC4;
            break;
        case 2:
            y = 156;
            step = 12;
            scale = 0.95f;
            restore = D_0021DEC4;
            break;
        default:
            if (*mode >= 3 && *mode < 5) {
                return 0;
            }
            restore = D_0021DEC4;
            break;
    }
    if (*mode >= 2) {
        func_00454350(0);
        mode = D_0021DDA4;
    }
    count = *mode > 2 ? 2 : 3;
    skip = D_002234B8[0];
    if (skip != 0) {
        y += skip * step;
        count -= skip;
        if (count < 0) {
            count = 0;
        }
    }
    for (index = 0; index < count; index++) {
        Type1 *row = &D_0036D620[index];
        if (row->f10 <= 0 && row->fC != 0 && row->f4 >= 0 && row->f0 >= 0) {
            f32 line = y;
            void *label;
            u32 length;

            y += step;
            label = func_0045E038(D_00398218[row->f8]);
            func_0011D920(text, D_00220738, &D_0021DFE8[0][row->f0], label,
                         &D_0021DFE8[0][row->f4]);
            length = func_0011AB04(text);
            func_00457648(0x90FFFFFF, text, length, 13.0f, line, scale);
        }
    }
    func_00454350(restore);
    return 0;
}
