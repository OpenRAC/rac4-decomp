/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5880 (src/levels/39_multiplayer_menu/L39_004F5880.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct AllocatedBuffer { void *buf; u32 n; } AllocatedBuffer;

extern void *lib_malloc(u32 n);

/* Allocates a buffer of *len bytes (`lib_malloc`), stores pointer and length in out. The middle argument is unused.
 * Returns 0, or 0x10 when the allocation fails. */
s32 buffer_alloc(AllocatedBuffer *out, s32 unused, u8 *length_in) {
    u32 size = *length_in;
    void *ptr = lib_malloc(size);
    out->buf = ptr;
    if (ptr == 0) {
        return 0x10;
    }
    out->n = size;
    return 0;
}
