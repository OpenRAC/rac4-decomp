/* cflags: @ee29 -O2 -G8 */
/* PAL SCES_532.85 near miss.
 * SIZE 120/128 with @ee29. The compiler removes the redundant null test before the failure-path free.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0051A850 nonmatching/pal/l00_multiplayer_menu/func_L00_0051A850.c --diff
 */
#include "common.h"

extern void *func_L00_004FB1D8(s32 size);
extern void func_L00_004FB228(void *memory);
extern s32 func_L00_0051A758(u8 *obj);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

// Allocate a 0x90-byte object, clear its owned fields, and reset it.
void *func_L00_0051A850(void) {
    u8 *obj;

    obj = func_L00_004FB1D8(0x90);
    if (obj != 0) {
        *(s32 *)(obj + 0x00) = 0;
        *(s32 *)(obj + 0x78) = 0;
        *(s32 *)(obj + 0x74) = 0;
        *(s32 *)(obj + 0x7C) = 0;
        *(s32 *)(obj + 0x80) = 0;
        *(s64 *)(obj + 0x88) = 0;
        if (func_L00_0051A758(obj) != 0) {
            return obj;
        }
        if (obj != 0) {
            func_L00_004FB228(obj);
        }
    }
    func_L00_004F89C8(6, 0x6D, 0x21, 0, 0);
    return 0;
}
