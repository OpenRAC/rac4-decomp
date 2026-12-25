#include "common.h"
#include "names/core.h"
#include "names/levels.h"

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

extern char *libc_strcpy(char *, char *);
extern s32 func_L00_0073B378(u8 *, s32, s32);
extern Type1 D_1E0D78[];

/* Returns the match record that holds the player names and ids. */
static inline Type1 *roster(void) {
    return D_1E0D78;
}

/* Copies the ten player names and ids into the screen, with -1 for empty slots, then sorts the
   slot order for the results table. */
void match_results_menu_sort_players(Type2 *menu) {
    s32 i;
    s32 j;
    s32 swap;
    u8 *name;

    for (i = 0; i < 10; i++) {
        name = roster()->f410[i];
        if (*name != 0) {
            menu->f300[i] = roster()->f810[i];
            libc_strcpy(menu->f260[i], (char *)name);
        } else {
            menu->f300[i] = -1;
            menu->f260[i][0] = 0;
        }
        menu->f328[i] = i;
    }
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (func_L00_0073B378((u8 *)menu, menu->f328[i], menu->f328[j]) != 0) {
                swap = menu->f328[i];
                menu->f328[i] = menu->f328[j];
                menu->f328[j] = swap;
            }
        }
    }
}
