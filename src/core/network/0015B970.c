#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

struct Type0 {
    u8 pad0[0x2D5];
    u8 unk2D5;
    u8 pad2D6[0x1B2];
    u8 unk488;
    s32 unk48C;
};
extern struct Type0 online_session_state;
extern s32 match_setup;
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void func_0015B808(void);
extern s32 func_00161320(void);
extern s32 func_01ED7590(void *);

// When func_00161320 succeeds and the +0x2D5 flag of `online_session_state` is set: store
// value at +0x48C, clear +0x488, run func_0015B808 and `net_set_last_result` on the
// func_01ED7590 result for the +0x490 block, and return whether `net_get_last_result`
// gave zero. Otherwise 0. The counter loop at the top has no effect.
s32 func_0015B970(s32 value) {
    s32 result;
    s32 counter;
    if (match_setup != 0) {
        counter = 9;
        do {
            counter -= 1;
        } while (counter >= 0);
    }
    result = 0;
    if (func_00161320() != 0) {
        if (online_session_state.unk2D5 != 0) {
            online_session_state.unk48C = value;
            online_session_state.unk488 = 0;
            func_0015B808();
            net_set_last_result(func_01ED7590((u8 *)&online_session_state + 0x490));
            result = net_get_last_result() == 0;
        }
    }
    return result;
}
