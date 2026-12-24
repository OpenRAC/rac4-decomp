#include "common.h"

typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} PlayerSlot;

extern s32 func_0011D920(char *, const char *, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_00709AC8(Request *request);

extern char D_00220B30[];
extern char D_00220B60[];
extern char D_00220B68[];
extern char D_00220B70[];
extern char D_00220B78[];
extern PlayerSlot D_003B1738[];
extern s32 D_003F41D0[];
s32 D_00220B0C = 0xffffffff;
s32 D_00220B18 = 0;

static __inline__ s32 find_slot(s32 id) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (id == D_003B1738[i].f0) {
            break;
        }
    }
    if (i == 5) {
        i = -1;
    }
    return i;
}

/* Tells a player who joined about the game: its mode, its map and the state of every slot; then sends the names of the slots. */
s32 func_L00_0070DCE0(s32 id) {
    Request request;
    s32 result = 0;
    s32 slot = find_slot(id);

    if (slot != -1) {
        char *base = request.text_1b;
        char *text;
        s32 i;

        request.word_00 = D_003F41D0[13];
        request.word_04 = 1;
        request.word_08 = id;
        if (D_00220B18 == 1) {
            __builtin_memcpy(base, D_00220B68, 3);
            text = base + 2;
        } else if (D_00220B18 == 2) {
            __builtin_memcpy(base, D_00220B70, 3);
            text = base + 2;
        } else {
            __builtin_memcpy(base, D_00220B78, 3);
            text = base + 2;
        }
        func_0011D920(text, D_00220B60, D_00220B0C);
        text += 9;
        for (i = 0; i < 5; i++) {
            if (D_003B1738[i].f4) { *text = '+'; } else { *text = '-'; }
            text++;
            if (D_003B1738[i].f8 == 1) {
                *text = '1';
            } else {
                *text = '2';
            }
            text++;
            func_0011D920(text, D_00220B30, D_003B1738[i].f0);
            text += 8;
        }
        result = func_L00_00709AC8(&request);
        if (result) {
            s32 time = func_0012FEB0(func_0012E370(), 0x24000);
            D_003B1738[slot].f20 = 1;
            D_003B1738[slot].f24 = time;
        } else {
            s32 time = func_0012FEB0(func_0012E370(), 0x24000);
            D_003B1738[slot].f20 = 0;
            D_003B1738[slot].f24 = time;
            D_003B1738[slot].f28--;
        }
        request.word_00 = D_003F41D0[14];
        text = base;
        for (i = 0; i < 5; i++) {
            func_0011D920(text, D_00220B60, D_003B1738[i].fC);
            text += 9;
        }
        func_L00_00709AC8(&request);
    }
    return result;
}
