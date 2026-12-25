/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004DA968 (src/levels/39_multiplayer_menu/L39_004DA968.c, GPL-3.0), the same code in both games. */

void *crypto_malloc(s32);
void crypto_free(void *);
void ERR_put_error(s32, s32, s32, s32, s32);
s32 bio_init(void *, s32);
/* Allocates a 0x48-byte stream object and initializes it with the given method table. Returns
   null and records an error on failure. */
void *bio_new(s32 method) {
    void *bio = crypto_malloc(0x48);
    if (bio == 0) {
        ERR_put_error(0x20, 0x67, 0x21, 0, 0);
        return 0;
    }
    if (bio_init(bio, method) == 0) {
        crypto_free(bio);
        bio = 0;
    }
    return bio;
}
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
