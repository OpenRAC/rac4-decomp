/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_des_cbc_encrypt_menu.c (685e3d9f). */
typedef struct Request Request;

extern s32 dnas_init_des_cbc_decrypt_mp_menu(u32 source, u32 options, Request **request);
extern s32 dnas_decrypt_blocks_menu(Request *request, void *buffer, u32 position, u32 count);
extern s32 dnas_finish_decrypt_menu(Request *request);

/* Decrypts count units of the buffer with a single-key DES CBC request set up with an IV.
   Returns 0, or -1. */
s32 dnas_des_cbc_decrypt(void *buffer, u32 key, u32 position, u32 iv, u32 count) {
    Request *request;
    if (dnas_init_des_cbc_decrypt_mp_menu(key, iv, &request) != 0 ||
        dnas_decrypt_blocks_menu(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_menu(request) == 0 ? 0 : -1;
}
