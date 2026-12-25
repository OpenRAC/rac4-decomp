#include "common.h"
#include "names/core.h"

extern char *libc_strcpy(char *, char *);

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x3F0];
    u8 f410[10][16];
} Type1;

typedef struct {
    u8 pad0[0x260];
    u8 names[10][16];
    u8 pad360[0x168];
    s32 order[10];
} Type2;

extern s32 func_L00_00745360(Type2 *arg0, s32 arg1, s32 arg2);
extern Type1 D_1E0D78[];

/* Copies the ten player names into the results screen and, when there is a winning team, sorts
   the slot order for the scoreboard. */
void func_L00_007454A0(Type2 *menu) {
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (D_1E0D78->f410[i][0] != 0) {
            libc_strcpy((char *)menu->names[i], (char *)D_1E0D78->f410[i]);
        } else {
            menu->names[i][0] = 0;
        }
        menu->order[i] = i;
    }
    if (D_1E0D78->f1C != -1) {
        for (i = 0; i < 10; i++) {
            for (j = i + 1; j < 10; j++) {
                if (func_L00_00745360(menu, menu->order[i], menu->order[j])) {
                    s32 swap = menu->order[i];
                    menu->order[i] = menu->order[j];
                    menu->order[j] = swap;
                }
            }
        }
    }
}
