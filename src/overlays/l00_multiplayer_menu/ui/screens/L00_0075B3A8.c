#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C4];
    s32 f1C4;
    u8 pad1C8[0x559 - 0x1C8];
    u8 f559;
    u8 pad55A[0x5C0 - 0x55A];
} Pad;

extern Pad main_pad[8];
extern Pad *D_0021DDD8[2];

extern void func_L00_0075C8F8(u8 *, s32);

/* Takes the first joined pad after the first one that has a button down. */
static __inline__ void find_second(u8 *menu) {
    Pad *pads = main_pad;
    Pad *pad = pads + 1;
    s32 i = 1;

    while (pad->f559 == 0 || !(pad->f1C4 & 0x6F)) {
        i++;
        if (i >= 8) {
            return;
        }
        pad++;
    }
    D_0021DDD8[1] = pad;
    *(s32 *)(menu + 0x2A0) = i;
}

/* The pad of the first or second player; looks for a second one with a button down while there is none. */
Pad *func_L00_0075B3A8(u8 *menu, s32 player, s32 arg) {
    Pad *pad = NULL;

    if (player == 0) {
        if (D_0021DDD8[0] == NULL) {
            D_0021DDD8[0] = main_pad;
        }
        pad = D_0021DDD8[0];
    } else if (player == 1) {
        if (D_0021DDD8[1] != NULL && D_0021DDD8[1]->f559 == 0) {
            func_L00_0075C8F8(menu, arg);
            D_0021DDD8[1] = NULL;
        }
        if (D_0021DDD8[1] == NULL) {
            find_second(menu);
        }
        pad = D_0021DDD8[1];
    }
    return pad;
}
