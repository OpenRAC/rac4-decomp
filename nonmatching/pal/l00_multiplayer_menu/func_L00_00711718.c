/* Not matched: PAL SCES_532.85.
 * BYTES 19/688 (9 words differ).
 * Retail keeps an `andi 0xFF` after the merge of the u8 "is host" helper;
 * the `&&` form here gives movn with the constant 1 in s3 and swaps the s1/s5 setup copies.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00711718 nonmatching/pal/l00_multiplayer_menu/func_L00_00711718.c --diff
 */
#include "common.h"
#include "pal/request_761c88.h"

typedef struct Slot {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    char name[0x18];
    s32 f28;
} Slot;

typedef struct Peer {
    s32 f0;
    char name[1];
} Peer;

typedef struct Session {
    u8 pad0[0x34];
    Peer *peer;
} Session;

typedef struct Join {
    s32 f0;
    s32 f4;
    s32 f8;
    char name[0xF];
    char text[8];
    u8 f23;
} Join;

extern Session *D_002234A4;
extern Slot D_003B1738[];
extern s32 D_003F41D0[];
extern char D_00220BF0[];
extern char D_00220BF8[];
extern char D_00220C00[];
extern char D_00220C10[];
extern char D_002234B8;
s32 D_00220BCC = 0;
s32 D_00220BD8 = 0;
s32 D_00220BDC = 0;
s32 D_00220BE0 = 0;
s32 D_00220BE4 = 0;
u8 D_00220BE8 = 0;

extern void func_L00_007106C0(void);
extern s32 func_L00_0070D508(void);
extern void func_L00_0070D1F0(void);
extern s32 func_L00_0070D8B0(PalRequest761C88 *);
extern void func_L00_00711B00(s32);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0011D9A8(void *, const char *, ...);

static inline u8 is_host(void)
{
    s32 id = D_002234A4->peer->f0;

    return id != -1 && id == D_003B1738[0].f0;
}

/* Join-request handler of the multiplayer menu: replies, then fills a free D_003B1738 slot. */
s32 func_L00_00711718(s32 mode, Join *join)
{
    PalRequest761C88 req;
    s32 id;
    Peer *peer = D_002234A4->peer;
    s32 result = 2;
    s32 slot;
    s32 count;
    s32 i;

    func_L00_007106C0();
    if (mode == 0) {
        result = 1;
    } else {
        req.word_08 = join->f8;
        req.word_04 = 1;
        req.word_00 = D_003F41D0[11];
        func_0011A9EC(req.text_1b, peer->name);
        slot = -1;
        count = 1;
        if (~D_003B1738[0].f0 && is_host()) {
            if (func_0011D9A8(join->text, D_00220BF0, &id) == count && id == D_00220BCC) {
                if (join->f23 == '2') {
                    count = 2;
                }
                if (func_L00_0070D508() + count < 6) {
                    for (i = 0; i < 5; i++) {
                        if (D_003B1738[i].f0 == -1) {
                            slot = i;
                        } else if (D_003B1738[i].f0 == join->f8) {
                            slot = -1;
                        }
                    }
                }
                if (slot == -1) {
                    req.word_00 = D_003F41D0[12];
                    func_0011A9EC(req.text_1b, peer->name);
                } else if (D_003B1738[slot].f0 == -1) {
                    func_L00_0070D1F0();
                    req.word_00 = D_003F41D0[10];
                    if (D_00220BD8 == 1) {
                        func_0011D920(req.text_1b, D_00220BF8, D_00220BDC);
                    } else if (D_00220BD8 == 2) {
                        if (D_00220BE8 != 0) {
                            func_0011D920(req.text_1b, D_00220C00, D_00220BE0, D_00220BE4, &D_002234B8);
                        } else {
                            func_0011D920(req.text_1b, D_00220C10, D_00220BE0, D_00220BE4);
                        }
                    }
                }
            }
        }
        if (func_L00_0070D8B0(&req) != 0 && slot != -1 && D_003B1738[slot].f0 == -1) {
            D_003B1738[slot].f0 = join->f8;
            func_0011A9EC(D_003B1738[slot].name, join->name);
            D_003B1738[slot].f8 = count;
            D_003B1738[slot].f28 = 4;
            func_L00_00711B00(join->f8);
        }
    }
    return result;
}
