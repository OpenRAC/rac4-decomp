#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0015DB88(void);
extern u8 web_input_vtable[];

/* Store address of `web_input_vtable` to arg0+0xD8, then conditionally call func_0015DB88 if arg1 & 1 != 0 */
void web_input_destructor_mp_menu(void *arg0, s32 arg1) {
    *(void **)((char *)arg0 + 0xD8) = web_input_vtable;

    if ((arg1 & 1) != 0) {
        func_0015DB88();
    }
}
