/* PAL SCES_532.85 near miss. BYTES 10/180 (5 words differ).
 * First differing words at +0x4C, +0x58, +0x5C, +0x68.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_00161AF8 nonmatching/pal/core/func_00161AF8.c --diff
 */
#include "common.h"
typedef struct {
    s32 pad, busy, a, b, active;
} State;
extern State D_00173C38;
s32 D_0021E0E8 = -1;
s32 D_0021E0F8 = 0;
extern void func_001599D8(void);
extern s32 func_00139940(s32);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
void func_00161AF8(void) {
    s32 *active;
    State *state;
    if (D_0021E0F8) {
        active = &D_00173C38.active;
        func_00139940((s32)func_001599D8);
        func_0012D420();
        func_0012D470();
        if (*active) {
            state = &D_00173C38;
            func_0012D420();
            func_0012D470();
            for (;;) {
                if (!state->busy)
                    break;
            }
            D_00173C38.a = 0;
            D_00173C38.busy = 0;
            D_00173C38.b = 0;
            D_00173C38.active = 0;
        }
        D_0021E0F8 = 0;
        D_0021E0E8 = -1;
    }
}
