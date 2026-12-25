/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; char _p10[0x4C]; s32 f5C; s32 f60; } Type1;
extern void libc_memset(void *, s32, s32);
extern void net_get_date_time(s32 *);
extern s32 func_01EA9988(s32);
/* Clears the 0x6C-byte configuration, seeds the random generator and sets version 1 with an
   unset (-1) address. Returns 0, or 0x17 for null. */
s32 func_01E9DDD0(Type1 *config) {
    s32 buf[12];
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x6C);
    net_get_date_time(buf);
    func_01EA9988(buf[8]);
    config->f0 = 1;
    config->f8 = 1;
    config->f60 = 0;
    config->f5C = 0;
    config->f4 = 0;
    config->fC = -1;
    return 0;
}
