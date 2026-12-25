/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/crypto/alg_vt8_call_checked_menu.c (685e3d9f). */
typedef struct {
    u8 pad0[8];
    s32 (*call)(s32, s32, s32, s32, s32, s32, s32);
} DispatchTable;

typedef struct {
    u8 pad0[0x10];
    DispatchTable *table;
    u8 pad14[0xC];
    s32 context;
} Dispatcher;

extern s32 crypto_error_to_status(s32 status);

/* Calls the method at offset 8 of the object table with its context; turns a failure into a
   status, else returns 0. */
s32 alg_vt8_call_checked_b_menu(Dispatcher *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 status = self->table->call(self->context, arg1, arg2, arg3, arg4, arg5, arg7);
    if (status != 0) {
        return crypto_error_to_status(status);
    }
    return 0;
}
