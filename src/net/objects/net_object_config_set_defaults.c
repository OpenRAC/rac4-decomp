/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct ObjectLimits {
    s32 max_object_types;
    s32 max_fields;
    s32 max_objects;
    s32 fC;
    s32 f10;
} ObjectLimits;

s32 libc_memset(void *, s32, s32);

/* Fills the configuration with the default limits (0x10, 0x40, 0x1000, 0x10, 0x800). Returns
   0x17 for NULL. */
s32 net_object_config_set_defaults(ObjectLimits *config)
{
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x14);
    config->max_object_types = 0x10;
    config->max_fields = 0x40;
    config->max_objects = 0x1000;
    config->fC = 0x10;
    config->f10 = 0x800;
    return 0;
}
