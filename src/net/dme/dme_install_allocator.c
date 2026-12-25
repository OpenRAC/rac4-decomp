#include "common.h"
#include "names/net.h"

/* Returns a status code for a network object: 0x17 if the pointer is NULL, 0x16 on failure, 0 on success. */
extern s32 dme_heap_set_hooks(s32 a0, s32 a1);
extern s32 func_01EA9780(s32 a0);

struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
};

/* Installs the allocation hooks taken from a record. Returns 0, 0x16 when either is rejected or
   0x17 for null. */
s32 dme_install_allocator(struct Type1 *hooks) {
    s32 status;

    status = 0x17;
    if (hooks != 0) {
        if (dme_heap_set_hooks(hooks->f0, hooks->f8) != 0) {
            status = 0x16;
        } else {
            status = (func_01EA9780(hooks->f4) == 0) ? 0 : 0x16;
        }
    }
    return status;
}
