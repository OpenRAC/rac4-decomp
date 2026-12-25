/* Store the result of the observed overlay helper in the 32-bit global. */
/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 weapon_overrides_checksum_value;
s32 func_L00_006FEDE8();

/* Stores the weapon override checksum in a global. */
void weapon_overrides_checksum_store(void) {
    weapon_overrides_checksum_value = func_L00_006FEDE8();
}
