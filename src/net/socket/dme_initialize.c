/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_start_client(s32 *a0, void *a1);
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_lock_init(void *arg0);
extern s32 *dme_runtime[];
extern s32 dme_config_version[];
extern s32 dme_init_count[];

/* Checks the config version and fills in result. Shares the runtime if it already exists,
   otherwise sets up the lock and starts it. Returns 0 or a configuration, lock or startup error. */
s32 dme_initialize(s32 *config, s32 *result) {
    s32 version;
    s32 start_status;
    s32 status;

    *(s32 *)((u8 *)dme_runtime[0] + 0x24) = 0;
    if (result == 0) {
        return 0x17;
    }
    result[1] = 0x12;
    result[0] = 1;
    if (config == 0) {
        result[1] = 0x17;
        return 0x17;
    }
    version = config[0];
    if (version != 1) {
        result[1] = 0x26;
        return 0x17;
    }
    if (dme_init_count[0] != 0) {
        dme_init_count[0] += 1;
        result[1] = 0;
        return 0;
    }
    if (*(s32 *)((u8 *)dme_runtime[0] + 0x24) != 0 || dme_lock_init((u8 *)dme_runtime[0] + 0x28) != 0) {
        result[1] = 0x2B;
        return 0x2B;
    }
    *(s32 *)((u8 *)dme_runtime[0] + 0x24) = version;
    dme_config_version[0] = version;
    status = dme_map_transport_error(dme_lock());
    if (status != 0) {
        return status;
    }
    start_status = dme_start_client(config, result);
    status = dme_map_transport_error(dme_unlock());
    if (status != 0) {
        return status;
    }
    if (start_status != 0) {
        dme_init_count[0] = version;
        dme_config_version[0] = 0;
        return start_status;
    }
    dme_init_count[0] = version;
    dme_config_version[0] = version;
    return status;
}
