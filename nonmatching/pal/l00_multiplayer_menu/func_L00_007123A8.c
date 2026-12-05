/* SCES_532.85 near miss.
 * SIZE 452/444. Prologue register allocation and the reset store order differ.
 * The payload remains a reference to D_L00_004B79F0. The GP definitions
 * are standalone compilation placeholders. Integration needs to retain
 * existing storage owners, including the definition associated with 00220BCC.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_007123A8 nonmatching/pal/l00_multiplayer_menu/func_L00_007123A8.c --diff
 */
#include "common.h"
#include "pal/request_761c88.h"

typedef struct {
    s32 id;
    u8 active;
    u8 pad05[3];
    s32 f08;
    s32 f0C;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} MenuPeerSlot;

extern MenuPeerSlot D_003B1738[5];

extern s32 D_L00_003F41D0[];
extern s32 D_L00_003F41B8[5];
extern char D_L00_003F40B8[];
extern char D_L00_004B79F0[22];
extern char D_002234B8[];

s32 D_L00_00220BC4 = 4;
u8 D_L00_00220BCA = 0;
s32 D_L00_00220BCC = -1;
u8 D_L00_00220BD4 = 0;
u8 D_L00_00220BD5 = 0;
u8 D_L00_00220BD6 = 0;
s32 D_L00_00220BD8 = 0;
s32 D_L00_00220BDC = -1;
u32 D_L00_00220BE0 = (u32)-1;
u32 D_L00_00220BE4 = (u32)-1;
u8 D_L00_00220BE8 = 0;

extern s32 func_L00_0070D8B0(PalRequest761C88 *request);

static inline void clear_slot(MenuPeerSlot *peer)
{
    peer->id = -1;
    peer->f28 = D_L00_00220BC4;
    peer->active = 0;
    peer->f08 = 0;
    peer->f0C = -1;
    peer->f10 = 0;
    peer->f20 = 0;
    peer->f24 = -1;
}

s32 func_L00_007123A8(void)
{
    PalRequest761C88 request;
    MenuPeerSlot *peer;
    s32 all_sent = 1;
    s32 i;

    peer = &D_003B1738[1];
    do {
        if (peer->id != -1) {
            request.word_08 = peer->id;
            request.word_00 = D_L00_003F41D0[7];
            request.word_04 = 1;
            __builtin_memcpy(request.text_1b, D_L00_004B79F0, sizeof(D_L00_004B79F0));
            if (func_L00_0070D8B0(&request)) {
                clear_slot(peer);
            } else {
                all_sent = 0;
            }
        }
        peer++;
    } while ((s32)peer < (s32)&D_003B1738[5]);
    D_003B1738[0].f28 = D_L00_00220BC4;
    D_003B1738[0].id = -1;
    D_003B1738[0].f24 = -1;
    D_L00_003F40B8[0] = 0;
    D_003B1738[0].active = 0;
    D_003B1738[0].f08 = 0;
    D_003B1738[0].f0C = -1;
    D_003B1738[0].f10 = 0;
    D_003B1738[0].f20 = 0;
    D_L00_00220BCA = 0;
    for (i = 4; i >= 0; i--) {
        D_L00_003F41B8[i] = -1;
    }

    D_L00_00220BCC = -1;
    D_L00_00220BD5 = 0;
    D_L00_00220BD6 = 0;
    D_L00_00220BD8 = 0;
    D_L00_00220BDC = -1;
    D_L00_00220BE0 = (u32)-1;
    D_L00_00220BE4 = (u32)-1;
    D_L00_00220BE8 = 0;
    D_002234B8[0] = 0;
    return all_sent;
}
