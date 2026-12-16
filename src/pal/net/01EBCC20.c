/* cflags: @ee296 -O2 -G0 -fno-expensive-optimizations */
#include "pal/net_peers.h"

extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EA98C0(u8 *input, u32 *out);
extern s32 func_01EABC10(u32 *out);
extern s32 func_01EABC68(u32 *out);
extern void func_01EABCD0(s32 value);
extern s32 func_01EABCE0(u32 delta, s32 value);

/* Updates the clock from the active peer or answers another peer's clock request. */
s32 func_01EBCC20__pal(PalNetPeerState *state, u16 index, u8 *input)
{
    u8 response[10];
    PalNetSpans spans;
    u32 timestamp;
    u32 local;
    u8 *second_field;
    s32 result;

    if (state == NULL) {
        return 2;
    }

    func_01EA98C0(input + 2, &timestamp);
    if (index == state->f1A2) {
        u32 first = timestamp;
        u32 diff;
        u32 value;

        func_01EABC68(&local);
        diff = local - first;
        func_01EA98C0(input + 6, &timestamp);
        value = timestamp;
        if (state->f1E8 == 0) {
            state->f1E8 = 1;
            func_01EABCD0(value);
        } else {
            func_01EABCE0(diff, value);
        }
    } else {
        func_01EA9888(response + 2, timestamp);
        second_field = response + 6;
        func_01EABC10(&timestamp);
        func_01EA9888(second_field, timestamp);
        func_01EA9828(response, func_01EB8E98(15, sizeof(response)));
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].data = response;
        spans.v[spans.count].size = sizeof(response);
        spans.total += sizeof(response);
        spans.count++;
        result = func_01EBAE58(state, &state->peers[index], 0xF000, &spans);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
