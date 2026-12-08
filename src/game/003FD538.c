/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

void func_003FE538(Request *);
extern s32 func_00403440(void *);
void func_003FD538(Request **pp) {
    Request *o = *pp;
    if (func_003FD5F8(o) == 0) {
        o->self = 0;
        func_003FE538(o);
        func_00403440(o);
    }
    *pp = 0;
}
