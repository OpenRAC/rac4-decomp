/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();
extern s32 func_01ECF658();

/* Under the library lock, returns the result of func_01ECF658, or the lock or unlock error. */
s32 func_01EC9238(void) {
    s32 value;
    s32 unlock_result;
    s32 result;

    result = dme_map_transport_error(dme_lock());
    if (result == 0) {
        value = func_01ECF658();
        unlock_result = dme_map_transport_error(dme_unlock());
        result = (unlock_result == 0) ? value : unlock_result;
    }
    return result;
}
