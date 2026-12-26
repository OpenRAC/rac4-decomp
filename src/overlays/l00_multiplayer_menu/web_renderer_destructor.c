#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0015DB88(int *arg0, int arg1);
extern u8 web_renderer_vtable[];

/* Store the address of `web_renderer_vtable` through arg0, then call func_0015DB88 when arg1 has bit 0 set. */
void web_renderer_destructor(void **arg0, s32 arg1) {
    s32 temp = arg1 & 1;
    *arg0 = web_renderer_vtable;
    if (temp != 0) {
        func_0015DB88((int *)arg0, temp);
    }
}
