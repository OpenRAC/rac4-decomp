/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"

extern char D_0019D240[];
extern void func_01F0C090(char *arg0, s32 arg1);
extern void func_01EFA118(void *, s8, s32);

void func_01EFB128(u8 *arg0)
{
    NetTextContext *context = (NetTextContext *)arg0;
    s32 temp_v0;
    s32 temp_a1;
    s32 temp_v1;

    temp_v0 = *(s32 *)(arg0 + 0xE8);
    *(s32 *)(arg0 + 0xD4) = temp_v0;
    if (temp_v0 < 0) {
        func_01F0C090(D_0019D240, 0x63C);
    }
    temp_a1 = *(s32 *)(arg0 + 0xF4);
    if (*(s16 *)(*(s32 *)(arg0 + 0x118) + temp_a1 * 0xC + 2) < *(s32 *)(arg0 + 0xE8)) {
        temp_v1 = *(s32 *)(arg0 + 0xF0);
        if (temp_a1 < temp_v1 + *(s32 *)(arg0 + 0xFC) - 1) {
            if (temp_a1 == temp_v1 + *(s32 *)(arg0 + 0x100)) {
                func_01EFA118(arg0, 0x7F, 1);
                return;
            }
            *(s32 *)(arg0 + 0xF4) = temp_a1 + 1;
            if (*(s32 *)(arg0 + 0xF4) >= *(s32 *)(arg0 + 0xBC)) {
                func_01F0C090(D_0019D240, 0x649);
            }
            func_01EFAA2C(context, (s32)context->f80->f0);
            return;
        }
        return;
    }
    func_01EFAA2C(context, (s32)context->f80->f0);
    temp_v0 = *(s32 *)(arg0 + 0xE8);
}
