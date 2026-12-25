/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);

/* Frees a buffering filter's two buffers and state and clears the object's fields. Returns 1, or
   0 for a null object. */
s32 bio_buffer_free(u8 *bio) {
    u8 *state;
    s32 v;

    if (bio == 0) {
        return 0;
    }
    state = *(u8 **)(bio + 0x20);
    v = *(s32 *)(state + 0x8);
    if (v != 0) {
        func_004FAD28((void *)v);
    }
    v = *(s32 *)(state + 0x14);
    if (v != 0) {
        func_004FAD28((void *)v);
    }
    func_004FAD28(*(void **)(bio + 0x20));
    *(s32 *)(bio + 0x20) = 0;
    *(s32 *)(bio + 0xC) = 0;
    *(s32 *)(bio + 0x14) = 0;
    return 1;
}
