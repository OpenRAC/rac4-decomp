#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void get_osd_config_param(s32 *);
extern s32 scf_is_t10k(void);
extern u8 scf_t10k_screen_type[];

// Get value from buffer or global
u8 scf_get_screen_type(void) {
    u32 buf[4];

    if (scf_is_t10k() == 0) {
        get_osd_config_param((s32 *)buf);
        return (buf[0] >> 1) & 3;
    }
    return scf_t10k_screen_type[0];
}
