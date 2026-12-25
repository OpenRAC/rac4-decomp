/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5C58 (src/levels/39_multiplayer_menu/L39_004F5C58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct S { void *buf; u32 n; } S;

extern void func_00403308(void *, s32, u32);
extern void lib_free(void *);

/* Wipes (func_00403308) and frees the buffer of a pointer and length pair. A null record or null buffer is ignored. Returns 0. */
s32 func_003FE278(S *rec) {
    if (rec == 0) {
        return 0;
    }
    if (rec->buf != 0) {
        func_00403308(rec->buf, 0, rec->n);
        lib_free(rec->buf);
    }
    return 0;
}
