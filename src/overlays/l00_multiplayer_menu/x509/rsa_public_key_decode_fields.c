/* cflags: @ee29 -O2 -G0 */
#include "menu_lookup.h"
#include "names/levels.h"

extern MenuLookupSpec *rsa_public_key_decode_spec(void);

/* Runs the decoder with the second specification and the four arguments. */
s32 rsa_public_key_decode_fields(s32 a, s32 b, s32 c, s32 d)
{
    return run_menu_lookup(rsa_public_key_decode_spec, a, b, c, d);
}
