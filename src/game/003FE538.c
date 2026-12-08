/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

void func_003FD4D8(void *);
extern s32 func_00403440(void *);
s32 func_003FE7F0(u8 *);
void func_003FE538(Request *o) {
    func_003FD4D8(o->state);
    if (o->resource != 0) {
        o->resource->release(o->resource);
        func_00403440(o->resource);
    }
    func_003FE7F0((u8 *)o);
}
