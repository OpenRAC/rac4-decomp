/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Msg {
    s32 x0;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7[0x19];
} Msg;

extern u8 *match_setup_l00;
extern s32 D_0021DBD8;
extern s32 D_172160[];

extern void dme_send_app(s32, s32, s32, s32, s32, Msg *);

/* When a room exists and the network-state byte at 0x250 is set, walks slots 1 to 9 and, for
   each with a pending entry (not -1), sends a 0x20-byte app message holding the slot number and
   its queued byte, unless the word at 0x258 is set, then clears the entry. */
void func_L00_0075F078(void) {
    Msg message;
    s32 *g;
    s32 i;
    s32 t;

    if (match_setup_l00 != 0) {
        g = D_172160;
        t = *(u8 *)&g[0x94];
        if (t != 0) {
            for (i = 1; i < 10; i++) {
                if (D_172160[i + 0x191] != -1) {
                    message.x6 = D_172160[i + 0x19B];
                    message.x0 = i;
                    message.x5 = 0;
                    message.x4 = 0;
                    t = D_172160[0x96];
                    if (t == 0) {
                        dme_send_app(*(u8 *)&D_172160[0x1FE] | 0x50, D_172160[2], D_172160[i + 0x191], D_0021DBD8, 0x20, &message);
                    }
                    D_172160[i + 0x191] = -1;
                }
            }
        }
    }
}
