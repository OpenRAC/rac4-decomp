/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5C58 (src/levels/39_multiplayer_menu/L39_004F5C58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct SizedBuffer { void *buf; u32 n; } SizedBuffer;

extern void mem_set_checked(void *, s32, u32);
extern void lib_free(void *);

/* Wipes (`mem_set_checked`) and frees the buffer of a pointer and length pair. A null record or null buffer is ignored. Returns 0. */
s32 ecb_buffer_free(SizedBuffer *rec) {
    if (rec == 0) {
        return 0;
    }
    if (rec->buf != 0) {
        mem_set_checked(rec->buf, 0, rec->n);
        lib_free(rec->buf);
    }
    return 0;
}
