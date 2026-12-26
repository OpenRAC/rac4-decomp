#include "common.h"
#include "names/levels.h"

// Return the first word of the table pointed to by the +0x10 field of the +4 link.
s32 x509_get_not_before(u8 *object) {
    return **(s32 **)(*(u8 **)(object + 4) + 0x10);
}
