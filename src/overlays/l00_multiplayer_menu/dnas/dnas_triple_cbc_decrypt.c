/* cflags: @ee296 -O2 -G0 */
#include "common.h"
/* Donor: src/overlays/l00_multiplayer_menu/dnas/dnas_triple_cbc_encrypt.c at 3e23bca0. */

#include "pal/menu_transfer.h"
#include "names/levels.h"

extern s32 dnas_init_triple_cbc_decrypt(const void *, s32, s32, s32, Request **);
extern s32 dnas_update_triple_decrypt_menu(Request *, void *, u32, u32);
extern s32 dnas_finish_triple_decrypt(Request *);

/* Decrypts count units of the buffer with a three-key CBC request. Returns 0, or -1. */
s32 dnas_triple_cbc_decrypt(void *buffer, const void *key1, s32 key2, s32 key3, u32 position, s32 mode, u32 count) {
    Request *request;

    if (dnas_init_triple_cbc_decrypt(key1, key2, key3, mode, &request) != 0 ||
        dnas_update_triple_decrypt_menu(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_finish_triple_decrypt(request) == 0 ? 0 : -1;
}
