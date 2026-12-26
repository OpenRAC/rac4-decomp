#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_L00_005DE048(void *, s32, void *);

/* Writes the start of the beam: the attachment's joint position while attached, which it also
   remembers, else the last one remembered. */
void link_beam_get_start(void *moby, u128 *out) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    void *attachment = *(void **)(vars + 0x88);
    if (attachment != 0) {
        func_L00_005DE048(attachment, *(s32 *)(vars + 0x8C), out);
        *(u128 *)(vars + 0xC0) = *out;
    } else {
        *out = *(u128 *)(vars + 0xC0);
    }
}
