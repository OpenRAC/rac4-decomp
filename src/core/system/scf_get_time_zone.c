/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A930 (NTSC-U func_0013A930, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s16 scf_t10k_time_zone[];
extern s32 scf_is_t10k(void);
extern void get_osd_config_param(u32 *);
/* Returns the console's time zone as an offset in minutes; 540 (Japan) when the settings are in
   the old format. */
s32 scf_get_time_zone(void) {
 u32 config[4];
s32 time_zone; if (scf_is_t10k() != 0) { time_zone = scf_t10k_time_zone[0]; } else { get_osd_config_param(config); time_zone = (s32)config[0] >> 21; if (((config[0] >> 13) & 7) == 0) { time_zone = 0x21C; } } return time_zone;
}
