/* BYTES 51/484 (17 words differ). The differences are in the setup and the first clearing loop. Not part of the build.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004E0638 nonmatching/game/func_004E0638.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C0];
    s32 f2C0;
    u8 pad2C4[0xC];
    u8 f2D0;
} Type1;

extern s32 D_001D2200[], D_00171D38[];
extern vu0_q D_001D2250[];
extern void func_00157D60(s32);
extern void func_001586A8(s32);
extern void func_00158730(s32);
extern void func_001586F0(s32, s32, s32);
extern void func_001585F8(s32, s32);
extern void func_00158630(s32, s32 *);
extern void func_004E04E0(void);
extern void func_004E2568(void);

/* Reset audio state and initialize the channel configuration. */
void func_004E0638(void)
{
    s32 i;
    u8 *channel = (u8 *)D_001D2200;
    s32 record[5];
    vu0_q *clear = D_001D2250 + 3;

    for (i = 3; i >= 0; --i, --clear)
        *clear = 0;

    D_001D2200[0x48 / 4] = 0;
    D_001D2200[0x4C / 4] = 0;
    for (i = 51; i >= 0; --i, channel += 0x80) {
        ((Type1 *)channel)->f2C0 = 0;
        ((Type1 *)channel)->f2D0 = 0;
    }

    func_00157D60(2);
    func_001586A8(D_00171D38[2] == 0);
    func_00158730(1);
    func_001586F0(1, 24, 47);
    func_001586F0(2, 24, 47);
    func_001586F0(4, 24, 47);
    func_001586F0(5, 24, 47);
    func_001586F0(6, 24, 47);
    func_001586F0(7, 24, 47);
    func_004E04E0();
    func_001585F8(0, D_001D2200[0]);
    func_001585F8(1, D_001D2200[1]);
    func_001585F8(2, D_001D2200[2]);
    func_001585F8(3, D_001D2200[3]);
    func_001585F8(4, D_001D2200[4]);
    func_001585F8(5, D_001D2200[5]);
    func_001585F8(6, D_001D2200[2]);
    func_001585F8(7, D_001D2200[2]);
    record[0] = 6;
    record[1] = 59;
    record[2] = 0x6666;
    record[3] = 0x8000;
    record[4] = 0x8000;
    func_00158630(0, record);
    record[0] = 7;
    record[1] = 59;
    record[2] = 0x8CCC;
    record[3] = 0x8000;
    record[4] = 0x8000;
    func_00158630(1, record);
    func_004E2568();
}
