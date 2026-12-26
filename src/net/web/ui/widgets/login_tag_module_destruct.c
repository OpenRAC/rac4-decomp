/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 login_tag_module_free(s32);
extern s32 D_0016FF28[];

/* Destructor: sets the base virtual table D_0016FF28 and frees the object when bit 0 of flag is
   set. */
void login_tag_module_destruct(void **self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    *self = D_0016FF28;
    if (temp_a1 != 0) {
        login_tag_module_free(self);
    }
}
