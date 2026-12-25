#include "common.h"
#include "names/level_00.h"

extern void func_0015DB88(void);
extern u8 mp_widget_vtable[];

/* Store address of `mp_widget_vtable` to arg0+0x58, then conditionally call func_0015DB88 if arg1 & 1 != 0 */
void func_L00_007107C0(void *arg0, s32 arg1) {
    *(void **)((char *)arg0 + 0x58) = mp_widget_vtable;

    if ((arg1 & 1) != 0) {
        func_0015DB88();
    }
}
