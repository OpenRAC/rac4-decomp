/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5630 (src/levels/39_multiplayer_menu/L39_004F55A0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct SizedBuffer { void *buf; s32 pad[2]; u32 n; } SizedBuffer;
typedef struct ByteString { void *buf; u32 n; } ByteString;

extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* Copies source into a when both have the same length, otherwise returns 6.
 * Parameters: a (destination buffer and its length at +0xC), source (source pointer and length). Returns 0 or 6. */
s32 buffer_copy_checked(SizedBuffer *destination, ByteString *source) {
    if (destination->n != source->n) {
        return 6;
    }
    mem_copy_checked(destination->buf, source->buf, destination->n);
    return 0;
}
