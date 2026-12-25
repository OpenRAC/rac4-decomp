/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 func_01EAB210(u32 *out);
extern s32 dme_poll_transports(s32);
extern s32 func_01EA4970(void);
extern s32 func_01EA4B90(s32);
extern void dme_finish_delayed_close(void);
extern s32 func_01EAAE98(void);
extern s32 dme_map_transport_error(s32);
extern void func_01EABC10(s32);
extern s32 dme_runtime[];
extern u8 *net_object_context[];
extern s32 D_00167F58[];

// Runs the ready net object's two update hooks, then the net checks that may end the frame.
void func_01EA3E08(void) {
    u32 buf[4];
    u8 **pp;
    u8 *obj;
    s32 inner;

    func_01EAB210(buf);
    if (dme_poll_transports(1) != 0) {
        return;
    }
    if (D_00167F58[0] != 0) {
        func_01EABC10(dme_runtime[0] + 0x10);
    }
    pp = &net_object_context[0];
    obj = *pp;
    if (obj != 0) {
        inner = *(s32 *)(obj + 0x138);
        if (inner != 0 && *(s32 *)(inner + 0x454) == 1 && *(s32 *)(inner + 0x460) > *(s32 *)(inner + 0x404) && *(s32 *)(obj + 0x124) != 0) {
            ((void (*)(s32, u8 *))*(s32 *)(obj + 0x98))(inner, obj);
            ((void (*)(void))*(s32 *)(*pp + 0x9C))();
        }
    }
    if (func_01EA4970() != 0) {
        return;
    }
    if (func_01EA4B90(1) != 0) {
        return;
    }
    if (net_object_context[0] != 0 && ((s32 (*)(void))*(s32 *)(net_object_context[0] + 0xA0))() != 0) {
        return;
    }
    if (dme_map_transport_error(func_01EAAE98()) != 0) {
        return;
    }
    dme_finish_delayed_close();
}
