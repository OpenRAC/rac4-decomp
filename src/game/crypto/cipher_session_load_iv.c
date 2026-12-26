/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void mem_copy_checked(s32 a0, s32 a1, s32 a2);
extern void cipher_chain_mark_iv_loaded(s32 *p);

/* Copies the IV in iv into the buffer of a and resets the object at +0x10. Returns 0x20D when
   their lengths differ, else 0. */
s32 cipher_session_load_iv(s32 session, s32 *destination, s32 *iv)
{
    s32 length = destination[1];

    if (length != iv[1]) {
        return 0x20D;
    } else {
        mem_copy_checked(destination[0], iv[0], length);
        cipher_chain_mark_iv_loaded((s32 *)(session + 0x10));
        return 0;
    }
}
