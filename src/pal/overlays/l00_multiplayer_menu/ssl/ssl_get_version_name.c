/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char str_tlsv1_2[], str_sslv3_3[], str_sslv2_3[], str_unknown_3[];

// Returns the label for the current state.
const char *ssl_get_version_name(const s32 *state) {
    s32 status = *state;

    if (status == 0x301) {
        return str_tlsv1_2;
    }
    if (status == 0x300) {
        return str_sslv3_3;
    }
    if (status == 2) {
        return str_sslv2_3;
    }
    return str_unknown_3;
}
