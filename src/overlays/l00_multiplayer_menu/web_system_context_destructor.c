#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0015DB88(void);
extern u8 system_context_vtable[];

/* Store address of `system_context_vtable` to arg0+0x10, then conditionally call func_0015DB88 if arg1 & 1 != 0 */
void web_system_context_destructor(void *arg0, s32 arg1) {
    *(void **)((char *)arg0 + 0x10) = system_context_vtable;

    if ((arg1 & 1) != 0) {
        func_0015DB88();
    }
}
