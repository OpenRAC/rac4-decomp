/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 version; s32 f4; s32 f8; s32 application_id; char _p10[0x4C]; s32 f5C; s32 network_mode; } DmeConfig;
extern void libc_memset(void *, s32, s32);
extern void net_get_date_time(s32 *);
extern s32 dme_init_random_state(s32);
/* Clears the 0x6C-byte configuration, seeds the random generator and sets version 1 with an
   unset (-1) address. Returns 0, or 0x17 for null. */
s32 dme_default_config(DmeConfig *config) {
    s32 buf[12];
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x6C);
    net_get_date_time(buf);
    dme_init_random_state(buf[8]);
    config->version = 1;
    config->f8 = 1;
    config->network_mode = 0;
    config->f5C = 0;
    config->f4 = 0;
    config->application_id = -1;
    return 0;
}
