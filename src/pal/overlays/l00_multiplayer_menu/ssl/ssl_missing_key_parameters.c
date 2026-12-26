/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct MenuRecord MenuRecord;

extern s32 ssl_test_algorithms(s32);
extern s32 evp_pkey_missing_parameters(MenuRecord *);
extern void evp_pkey_free(s32 object);

// Checks whether a record needs an update while the feature is enabled.
s32 ssl_missing_key_parameters(MenuRecord *record) {
    if (ssl_test_algorithms(2)) {
        return evp_pkey_missing_parameters(record);
    }
    return 0;
}

void evp_pkey_free_forward(s32 object)
{
    evp_pkey_free(object);
}
