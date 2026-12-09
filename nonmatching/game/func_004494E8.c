/* cflags: -mno-split-addresses */
/* SIZE ours 488 / disc 504.
 * The division, per-frame counter loop, and packet cursor updates are scheduled differently and the compiler uses fewer saved registers.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004494E8 nonmatching/game/func_004494E8.c --diff
 */
#include "common.h"

extern s32 D_00171FC8[6];
extern u8 D_00171340[];
extern u32 *D_00221E20;
extern s32 D_002211CC;
extern void func_004E7830(s32);
extern s32 func_00138D70(s32);
extern void func_004E7638(void);
extern void func_004E0858(void);
extern void func_00459430(void);
extern void func_004594C8(s32);
extern void func_004596E0(void);
extern void func_004E7990(s32, u64, s32);
extern void func_004E7708(void);
extern void func_004E7688(void);

void func_004494E8(s32 frames, s32 update)
{
    s32 i;
    s32 step;

    func_004E7830(1);
    func_00138D70(0);
    D_002211CC++;
    func_004E7638();
    step = 1024 / frames;

    for (i = frames - 1; i >= 0; i--) {
        if (update) {
            s32 j;
            for (j = 0; j < 6; j++) {
                s32 value = D_00171FC8[j] - step;
                if (value < 0)
                    value = 0;
                D_00171FC8[j] = value;
            }
            func_004E0858();
        }

        func_00459430();
        func_004594C8(1);
        func_004596E0();
        func_004E7990(0x42, 0x8000000044UL, 0);
        func_004E7990(1, (u64)(128 - (i * 128) / (i + 1)) << 24, 0);
        D_00221E20[0] = 0x30000014;
        D_00221E20[1] = (u32)D_00171340;
        D_00221E20[2] = 0;
        D_00221E20[3] = 0x50000014;
        D_00221E20 += 4;
        func_004E7830(1);
        func_00138D70(0);
        D_002211CC++;
        func_004E7708();
        func_004E7688();
    }

    func_004E7830(1);
    func_00138D70(0);
    D_002211CC++;
    func_004E7638();
    func_00459430();
    func_004594C8(1);
}
