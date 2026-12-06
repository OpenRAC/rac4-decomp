#include "common.h"

typedef struct {
    u8 pad0[0x410];
    u8 f410[10][16];
    u8 pad4B0[0x360];
    s32 f810[10];
} Type1;

typedef struct {
    u8 pad0[0x260];
    char f260[10][16];
    s32 f300[10];
    s32 f328[10];
} Type2;

extern char *func_0011A9EC(char *, char *);
extern s32 func_L00_0073B378(u8 *, s32, s32);
extern Type1 D_1E0D78[];

static inline Type1 *roster(void) {
    return D_1E0D78;
}

// Copy player names and IDs, then sort the slot indices.
void func_L00_0073B4E8(Type2 *arg0) {
    s32 i;
    s32 j;
    s32 t;
    u8 *src;

    for (i = 0; i < 10; i++) {
        src = roster()->f410[i];
        if (*src != 0) {
            arg0->f300[i] = roster()->f810[i];
            func_0011A9EC(arg0->f260[i], (char *)src);
        } else {
            arg0->f300[i] = -1;
            arg0->f260[i][0] = 0;
        }
        arg0->f328[i] = i;
    }
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (func_L00_0073B378((u8 *)arg0, arg0->f328[i], arg0->f328[j]) != 0) {
                t = arg0->f328[i];
                arg0->f328[i] = arg0->f328[j];
                arg0->f328[j] = t;
            }
        }
    }
}
