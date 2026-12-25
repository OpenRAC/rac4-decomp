/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x24]; s32 f24; char _p28[4]; } Ctx_2c;
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();
extern s32 func_01EA4150(void);
extern s32 dme_lock_destroy(void *);
extern void dme_clear_interfaces(void);
extern u32 dme_init_count;
extern Ctx_2c *dme_runtime;
extern s32 D_00167F00;
/* Drops one runtime reference; on the last one stops the runtime, destroys the lock and clears
   the interfaces. Returns 0x11 when not initialized. */
s32 dme_shutdown(void) {
    s32 status;
    s32 stop_status;
    if (dme_init_count == 0) {
        return 0x11;
    }
    if (dme_init_count >= 2) {
        dme_init_count--;
        return 0;
    }
    status = dme_map_transport_error(dme_lock());
    if (status != 0) {
        return status;
    }
    stop_status = func_01EA4150();
    status = dme_map_transport_error(dme_unlock());
    if (status != 0) {
        return status;
    }
    if (stop_status == 0) {
        status = dme_map_transport_error(dme_lock_destroy(&dme_runtime->_p28));
        if (status != 0) {
            return status;
        }
        dme_runtime->f24 = 0;
        D_00167F00 = 0;
        dme_init_count = 0;
    }
    dme_clear_interfaces();
    return stop_status;
}
