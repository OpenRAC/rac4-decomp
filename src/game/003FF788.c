/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

void func_003FD4D8(void *);
s32 func_003FE7F0(u8 *);
extern s32 func_00403440(void *);
void func_003FF788(PalRecordObject **pp) {
    PalRecordObject *o = *pp;
    if (o == 0) {
        return;
    }
    if (func_003FF868(o) != 0) {
        *pp = 0;
        return;
    }
    o->f2C = 0;
    func_003FD4D8(o->f14);
    func_003FE7F0((u8 *)o);
    func_00403440(o);
    *pp = 0;
}
