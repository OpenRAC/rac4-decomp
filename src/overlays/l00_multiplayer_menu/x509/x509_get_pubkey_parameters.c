/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s64 evp_pkey_copy_parameters(void *arg0, void *arg1);
extern s32 evp_pkey_missing_parameters(s32);
extern s32 x509_get_pubkey(void *arg0);

// Resolve each entry of the list arg1 to an object, link them to the found one and arg0.
s32 X509_get_pubkey_parameters(s32 arg0, s32 *arg1) {
    s32 found = 0;
    s32 i;
    if (arg0 == 0 || evp_pkey_missing_parameters(arg0) != 0) {
        for (i = 0; i < arg1[0]; i++) {
            found = x509_get_pubkey(((void **)arg1[1])[i]);
            if (found == 0) {
                ERR_put_error(0xB, 0xDF, 0xA2, 0, 0);
                return 0;
            }
            if (evp_pkey_missing_parameters(found) == 0) break;
            found = 0;
        }
        i--;
        if (found == 0) {
            ERR_put_error(0xB, 0xDF, 0xA1, 0, 0);
            return 0;
        }
        for (; i >= 0; i--) {
            evp_pkey_copy_parameters((void *)x509_get_pubkey(((void **)arg1[1])[i]), (void *)found);
        }
        if (arg0 != 0) {
            evp_pkey_copy_parameters((void *)arg0, (void *)found);
        }
    }
    return 1;
}
