/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void des_set_key_decrypt();
extern void des_set_key_schedule(void *, void *);

s32 des3_set_encrypt_key(void *arg0, void *arg1) {
    des_set_key_schedule(arg0, arg1);
    des_set_key_decrypt((u8 *)arg0 + 0x80, (u8 *)arg1 + 8);
    des_set_key_schedule((u8 *)arg0 + 0x100, (u8 *)arg1 + 0x10);
    return 0;
}
