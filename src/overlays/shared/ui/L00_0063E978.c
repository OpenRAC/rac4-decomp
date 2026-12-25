#include "common.h"

void func_00497980();                                 /* extern */
s32 func_004983E8();                               /* extern */
void func_0049B0D8(s32);                               /* extern */
void func_0049F478(s32);                               /* extern */
void func_L00_00620600();                              /* extern */

/* When menu button code 13 is pressed, sets the flag D_0021EEBF and probably plays menu sound 6.
   In every case closes the context's list and calls func_0049B0D8. */
void func_L00_0063E978(s32 context) {
    if (func_004983E8(6) == 0xD) {
        func_L00_00620600();
        func_00497980(6);
    }
    func_0049F478(context);
    func_0049B0D8(context);
}
