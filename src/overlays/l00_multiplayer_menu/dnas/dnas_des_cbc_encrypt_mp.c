/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_des_cbc_encrypt_menu.c (685e3d9f). */
typedef struct Request Request;

extern s32 func_L00_00559DD0(u32 source, u32 options, Request **request);
extern s32 func_L00_0055A058(Request *request, void *buffer, u32 position, u32 count);
extern s32 func_L00_0055A0D0(Request *request);

/* Encrypts a buffer in CBC mode: sets up a context from the key and options, processes and
   finishes. Returns 0 or -1. */
s32 dnas_des_cbc_encrypt_mp(void *buffer, u32 source, u32 position, u32 options, u32 count) {
    Request *request;
    if (func_L00_00559DD0(source, options, &request) != 0 ||
        func_L00_0055A058(request, buffer, position, count) != 0) {
        return -1;
    }
    return func_L00_0055A0D0(request) == 0 ? 0 : -1;
}
