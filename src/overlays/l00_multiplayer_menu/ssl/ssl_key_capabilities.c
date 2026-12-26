/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CC0B0). */
extern s32 evp_pkey_base_id_forward(void *);

/* Builds capability flags for a certificate from its key type and signature type, with bit
   0x1000 set when the key size is at most 0x200. */
s32 ssl_key_capabilities(void *signature_type, void *pkey) {
    s32 flags = 0;
    if (pkey == 0) {
        return 0;
    }
    switch (evp_pkey_base_id_forward(pkey)) {
    case 6: flags = 0x31; break;
    case 0x74: flags = 0x12; break;
    case 0x1C: flags = 0x44; break;
    }
    switch ((s32)signature_type) {
    case 6: flags |= 0x100; break;
    case 0x200: flags |= 0x200; break;
    }
    if (ssl_key_size(pkey) <= 0x200) {
        flags |= 0x1000;
    }
    return flags;
}
