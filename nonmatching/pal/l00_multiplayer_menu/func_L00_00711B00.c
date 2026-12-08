/* Not matched: PAL SCES_532.85.
 * BYTES 7/744 (3 words differ).
 * Retail loads -1 once into v1 and copies it into the slot register before movn;
 * ours loads the -1 constant twice for slot = (i == 5) ? -1 : i.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00711B00 nonmatching/pal/l00_multiplayer_menu/func_L00_00711B00.c --diff
 */
#include "common.h"
#include "pal/request_761c88.h"

typedef struct Slot {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    char name[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

typedef struct Text3 {
    char c[3];
} Text3;

extern Slot D_003B1738[];
extern s32 D_003F41D0[];
extern char D_00220BF0[];
extern char D_00220C20[];
extern char D_00220C28[];
extern char D_00220C30[];
extern char D_00220C38[];
s32 D_00220BCC = 0;
s32 D_00220BD8 = 0;

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_L00_0070D8B0(PalRequest761C88 *);

static inline void set_state(s32 slot, s32 state, u64 time)
{
    D_003B1738[slot].f20 = state;
    D_003B1738[slot].f24 = time;
}

/* Slot status broadcast of the multiplayer menu. */
s32 func_L00_00711B00(s32 id)
{
    PalRequest761C88 req;
    char *text;
    char *p;
    s32 ok = 0;
    s32 slot;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        if (id == D_003B1738[i].f0) {
            break;
        }
    }
    slot = (i == 5) ? -1 : i;
    if (slot != -1) {
        req.word_08 = id;
        text = req.text_1b;
        req.word_00 = D_003F41D0[13];
        req.word_04 = 1;
        if (D_00220BD8 == 1) {
            *(Text3 *)text = *(Text3 *)D_00220C28;
            p = text + 2;
        } else if (D_00220BD8 == 2) {
            *(Text3 *)text = *(Text3 *)D_00220C30;
            p = text + 2;
        } else {
            *(Text3 *)text = *(Text3 *)D_00220C38;
            p = text + 2;
        }
        func_0011D920(p, D_00220C20, D_00220BCC);
        p += 9;
        for (i = 0; i < 5; i++) {
            if (D_003B1738[i].f4) {
                *p = '+';
            } else {
                *p = '-';
            }
            p++;
            if (D_003B1738[i].f8 == 1) {
                *p = '1';
            } else {
                *p = '2';
            }
            p++;
            func_0011D920(p, D_00220BF0, D_003B1738[i].f0);
            p += 8;
        }
        ok = func_L00_0070D8B0(&req);
        if (ok) {
            set_state(slot, 1, func_0012FEB0(func_0012E370(), 0x24000));
        } else {
            set_state(slot, 0, func_0012FEB0(func_0012E370(), 0x24000));
            D_003B1738[slot].f28--;
        }
        req.word_00 = D_003F41D0[14];
        p = text;
        for (j = 0; j < 5; j++) {
            func_0011D920(p, D_00220C20, D_003B1738[j].fC);
            p += 9;
        }
        func_L00_0070D8B0(&req);
    }
    return ok;
}
