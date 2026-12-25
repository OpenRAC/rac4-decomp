/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    f64 f0;
    f64 f8;
} Type3;
typedef struct {
    s32 f0;
    void *f4;
    void (*f8)(f64, s32);
} Type1;
extern s32 rt_socket_read_endpoint(void *, s32 *, s32, s32);
extern Type1 rt_address_discovery;

/* Reads the waiting address discovery results and hands each one to the registered callback.
   Returns 0, 5 when discovery is not running or the read error. */
/* Drains the pending events of the queue, handing each one to the registered callback. */
s32 func_01EA8CF0(void) {
    Type3 result;
    s32 found;
    s32 extra;
    s32 error;

    extra = 0;
    found = 0;
    if (rt_address_discovery.f0 == 0) {
        return 5;
    }
    do {
        error = rt_socket_read_endpoint(rt_address_discovery.f4, &found, (s32)&result, (s32)&extra);
        if (error != 0) {
            return error;
        }
        if (found == 0) {
            break;
        }
        if (rt_address_discovery.f8 != 0) {
            rt_address_discovery.f8(result.f0, extra);
        }
    } while (found != 0);
    return 0;
}
