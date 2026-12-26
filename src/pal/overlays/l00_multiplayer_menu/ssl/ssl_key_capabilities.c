/* cflags: @ee29 */
#include "common.h"
#include "names/pal/levels.h"

s32 ssl_key_size_pal(s32 *arg0);

s32 evp_pkey_base_id_forward(s32 *);                       /* extern */

/* Builds capability flags for a certificate from its key type and signature type, with bit
   0x1000 set when the key size is at most 0x200. */
s32 ssl_key_capabilities(s32 signature_type, s32 *pkey) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    if (pkey == NULL) {
        return 0;
    }
    temp_v0 = evp_pkey_base_id_forward(pkey);
    switch (temp_v0) {                              /* switch 1; irregular */
    case 0x6:                                       /* switch 1 */
        var_s0 = 0x31;
        break;
    case 0x74:                                      /* switch 1 */
        var_s0 = 0x12;
        break;
    case 0x1C:                                      /* switch 1 */
        var_s0 = 0x44;
        break;
    }
    switch (signature_type) {                                 /* switch 2; irregular */
    case 0x6: var_s0 |= 0x100; break;
    case 0x200: var_s0 |= 0x200; break;
    }
    return (ssl_key_size_pal(pkey) > 0x200) ? var_s0 : (var_s0 | 0x1000);
}
