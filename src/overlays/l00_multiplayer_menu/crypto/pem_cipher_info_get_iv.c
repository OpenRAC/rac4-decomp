#include "common.h"
#include "names/levels.h"

// Return the address 0x2C bytes past the base.
s32 pem_cipher_info_get_iv(s32 base) {
    return base + 0x2C;
}
