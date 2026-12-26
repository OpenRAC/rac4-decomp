/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A880 (NTSC-U func_0013A880, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 scf_is_t10k(void);
extern void get_osd_config_param(u32 *);
extern u8 scf_t10k_language[];
/* Returns the console's language setting. */
s32 scf_get_language(void) {
    u32 config[4];
    s32 language;
    get_osd_config_param(config);
    if (scf_is_t10k() != 0) {
        language = scf_t10k_language[0];
    } else {
        get_osd_config_param(config);
        if (((config[0] >> 13) & 7) == 0) {
            language = (config[0] >> 4) & 1;
        } else {
            language = (config[0] >> 16) & 0x1F;
        }
    }
    return language;
}
