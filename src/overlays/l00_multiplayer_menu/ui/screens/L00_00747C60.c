#include "common.h"

typedef struct Type1 {
    u8 pad0[0x1A8];
    s32 f1A8;
    u8 pad1[0x5C0 - 0x1AC];
} Type1;

extern void func_L00_007180A0(s32 arg0, s32 arg1);
extern void func_L00_007647B0(s32 identifier);
extern Type1 D_1EE600[];

/* Lets each joined player who is not ready step their second choice with up or down, wrapping
   within the count at +0x260. Does nothing unless the byte at +0x299 is set. */
void func_L00_00747C60(u8 *menu) {
    u32 i;
    s32 *choice;
    s32 *pads;
    u8 *ready;
    Type1 *pad_records;
    s32 step;
    s32 buttons;

    if (menu[0x299] != 0) {
        i = 0;
        pad_records = D_1EE600;
        ready = menu + 0x294;
        choice = (s32 *)(menu + 0x284);
        pads = (s32 *)(menu + 0x264);
        for (; i < 4; i++) {
            s32 pad = pads[i];
            if (~pad != 0 && ready[i] == 0) {
                buttons = pad_records[pad].f1A8;
                if (buttons & 0x4000) {
                    step = -1;
                } else if (buttons & 0x1000) {
                    step = 1;
                } else {
                    step = 0;
                }
                if (step != 0) {
                    func_L00_007647B0(0x58);
                    choice[i] += step;
                    if (choice[i] < 0) {
                        choice[i] += *(s32 *)(menu + 0x260);
                    }
                    choice[i] %= *(s32 *)(menu + 0x260);
                    func_L00_007180A0(choice[i], i);
                }
            }
        }
    }
}
