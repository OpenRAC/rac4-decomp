/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5540 (src/levels/39_multiplayer_menu/L39_004F5540.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct BufferCopy { void *src; void *dst; s32 pad; u32 n; } BufferCopy;

extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* Copies p->n bytes from p->src to p->dst (`mem_copy_checked`) and returns 0. */
s32 copy_buffer(BufferCopy *copy) {
    mem_copy_checked(copy->dst, copy->src, copy->n);
    return 0;
}
