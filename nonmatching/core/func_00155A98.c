/* cflags: @ee29 -O2 -G0 */
/* SIZE ours 72 / disc 304: the catalogue includes a second body after this tail call.
 * Within the 72-byte prefix, allocation and arithmetic scheduling still differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00155A98 nonmatching/core/func_00155A98.c --diff
 */
#include "common.h"

extern s32 func_00155670(void);
extern s32 func_001556C8(void);
extern void func_00155A08(u8 *clock, s32 offset);

void func_00155A98(u8 *clock) {
    s32 minutes = func_00155670();
    s32 daylight = func_001556C8();

    func_00155A08(clock, minutes + (daylight * 60 - 540));
}
