/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_des_encrypt.c (685e3d9f). */
typedef struct Request Request;

extern s32 func_L00_0050D430(u32 source, Request **request);
extern s32 func_L00_0050D930(Request *request, void *buffer, u32 position, u32 count);
extern s32 dnas_finish_decrypt_menu(Request *request);

/* Decrypts count units of the buffer with a single-key DES request. Returns 0, or -1. */
s32 dnas_des_decrypt_menu(void *buffer, u32 key, u32 position, u32 count) {
    Request *request;
    if (func_L00_0050D430(key, &request) != 0 ||
        func_L00_0050D930(request, buffer, position, count) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_menu(request) == 0 ? 0 : -1;
}
