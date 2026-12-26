#include "menu_lookup.h"
#include "names/pal/levels.h"

extern MenuLookupSpec D_L00_004A3940;

/* Returns the address of the second decoder specification. */
MenuLookupSpec *rsa_public_key_decode_spec(void)
{
    return &D_L00_004A3940;
}
