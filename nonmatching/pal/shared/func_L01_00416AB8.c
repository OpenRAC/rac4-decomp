/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 30/340 (16 words differ).
 * First differing words at +0xA0, +0xA8, +0xB4, +0xB8.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00416AB8 nonmatching/pal/shared/func_L01_00416AB8.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[8];
    s32 id;
    u8 p[0x20C];
    s32 value;
    u8 q[0x3C];
    s32 busy;
    u8 r[0x59C];
    u8 channel;
} Net;
extern Net D_001721E0;
extern s32 func_00512370(u8 *);
extern s32 func_005492C0(s32, s32);
extern s32 D_L01_002206E8;
extern s32 D_002121B0[];
extern void func_01E9E270(s32, s32, s32, s32, s32, u8 *);
void func_L01_00416AB8(u8 *obj, u8 *other) {
    u8 msg[0x28];
    u8 *state = *(u8 **)(obj + 0xAC);
    u8 *data = *(u8 **)(state + 0x64);
    vu0_q v;
    *(s32 *)(msg + 8) = D_001721E0.value;
    *(u16 *)msg = 5;
    msg[3] = 8;
    msg[2] = data[0x2F10] | 0x40;
    if (state[0x48] == 1)
        msg[2] |= 0x80;
    *(s32 *)(msg + 12) = func_00512370(other);
    msg[4] = func_005492C0(*(s32 *)(data + 0x26E4), 5);
    if (*(s32 *)(msg + 12) != D_L01_002206E8 && other) {
        v = vu0_sub_xyz(*(vu0_q *)(obj + 16), *(vu0_q *)(other + 16));
    } else {
        v = *(vu0_q *)(obj + 16);
    }
    vec_unpack((f32 *)(msg + 28), v);
    vec_unpack((f32 *)(msg + 16), *(vu0_q *)(state + 16));
    if (!D_001721E0.busy)
        func_01E9E270(D_001721E0.channel, D_001721E0.id, -1, D_002121B0[0], 40, msg);
    state[0x4B] = 1;
}
