/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004FAAB0 (src/levels/39_multiplayer_menu/L39_004FA638.c, GPL-3.0), the same code in both games. */

typedef struct { s32 a; s32 entries; s32 modified; s32 bytes; } X509Name;
extern void *crypto_malloc(s32);
extern s32 sk_new(s32);
extern s32 func_L00_00516F10(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
/* Allocates an empty distinguished name with its entry stack and encoded-bytes buffer, marked
   modified. Returns it, or null when out of memory. */
X509Name *X509_NAME_new(void) {
    X509Name *name;
    s32 err[12];
    name = crypto_malloc(0x18);
    if (name == 0) {
        err[11] = 0xDB;
        goto fail;
    }
    name->a = 0;
    name->entries = sk_new(0);
    if (name->entries == 0) {
        err[11] = 0xDE;
        goto fail;
    }
    name->bytes = func_L00_00516F10();
    if (name->bytes == 0) {
        return 0;
    }
    name->modified = 1;
    return name;
fail:
    ERR_put_error(0xD, 0xD4, 0x21, 0, 0);
    return 0;
}
