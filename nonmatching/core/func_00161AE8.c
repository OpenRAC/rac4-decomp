/* SIZE ours 164 / disc 180: the asynchronous wait and state reset are scheduled differently.
 * The wait uses a volatile load to retain polling behavior.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00161AE8 nonmatching/core/func_00161AE8.c --diff
 */
#include "common.h"

s32 D_0021E070 = 0;
s32 D_0021E060 = 0;
extern s32 D_00173BB8[];
extern volatile s32 D_00173BBC[];
extern s32 func_00139940(void (*)(void));
extern void func_001599A8(void);
extern void func_0012D420(void);
extern void func_0012D470(void);

void func_00161AE8(void) {
    if (D_0021E070 != 0) {
        func_00139940(func_001599A8);
        func_0012D420();
        func_0012D470();
        if (D_00173BB8[4] != 0) {
            func_0012D420();
            func_0012D470();
            while (D_00173BBC[0] != 0) {
            }
            D_00173BB8[4] = 0;
            D_00173BB8[2] = 0;
            D_00173BB8[1] = 0;
            D_00173BB8[3] = 0;
        }
        D_0021E070 = 0;
        D_0021E060 = -1;
    }
}
