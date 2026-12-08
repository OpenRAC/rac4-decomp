/* cflags: @ee29 -O2 -G0 */
/* SIZE ours 124 / disc 128: the asynchronous wait uses a different load/branch sequence.
 * The SN route rejects branch padding; this alternate route retains volatile polling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00161C70 nonmatching/core/func_00161C70.c --diff
 */
#include "common.h"

s32 D_0021E074 = 0;
extern s32 D_00173BB8[];
extern volatile s32 D_00173BBC[];
extern void func_0012D420(void);
extern void func_0012D470(void);
extern void func_001269F0(s32);
extern void func_001269B0(s32);

void func_00161C70(void) {
    if (D_0021E074 != 0) {
        func_0012D420();
        func_0012D470();
        while (D_00173BBC[0] != 0) {
        }
        func_001269F0(D_00173BB8[0]);
        func_001269B0(D_00173BB8[0]);
        D_0021E074 = 0;
        D_00173BB8[0] = -1;
    }
}
