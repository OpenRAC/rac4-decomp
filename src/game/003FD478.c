/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

void *func_004033B0(s32);
void func_003FE500(u8 *);
extern char D_003CBCCC[];
s32 func_003FD478(Request **pp) {
    Request *o = func_004033B0(0x38);
    *pp = o;
    if (o == 0) {
        return 0x206;
    }
    func_003FE500((u8 *)o);
    o->self = o;
    o->value = D_003CBCCC;
    return 0;
}
