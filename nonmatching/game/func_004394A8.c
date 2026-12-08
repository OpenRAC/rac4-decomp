/* cflags: -fno-gcse */
/* BYTES 17/208 (9 words differ).
 * The return address is saved earlier, and the pending-state pointer is moved before the conditional branch rather than in its delay slot.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004394A8 nonmatching/game/func_004394A8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 pending;
} Type1;

typedef struct {
    u8 fields[0x1C];
} Type2;

extern Type1 D_00206DC0;
extern Type2 D_002298A0[];
extern void func_001598B0(u32, s32, s32, s32, s32, s32, s32);
extern void func_00157F98(void);
extern s32 func_00138D70(s32);
extern s32 func_00159870(u32, s32, s32, s32, s32, s32, s32);
extern void func_004393D0(Type2 *);

void func_004394A8(s32 wait)
{
    s32 attempts = 300;
    Type2 *entry;
    Type2 *end;

    func_001598B0(0xBFE87362, 7, 0, 0, 0, 0, 0);
    func_00157F98();
    if (wait != 0) {
        Type1 *state = &D_00206DC0;
        if (state->pending != 0) {
            do {
                attempts--;
                func_00138D70(0);
                state->pending = func_00159870(0xBFE87362, 5, 0, 0, 0, 0, 0);
            } while (state->pending != 0 && attempts != 0);
        }
    }

    entry = D_002298A0;
    end = entry + 16;
    do {
        func_004393D0(entry);
        entry++;
    } while (entry < end);
}
