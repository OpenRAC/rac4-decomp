#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    char name[15][16];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[0x1A4 - 0x104];
    s16 f1A4;
    u8 count;
} Setup;

typedef struct {
    u8 pad0[0x58];
} Block;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[8];
    s32 f20;
} Front;

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    s32 e[8];
    s32 f[8];
    s32 g[8];
    s32 h[8];
    s32 i[8];
    u8 j[8];
    u8 k[8];
    s32 slot[4];
} Players;

typedef struct {
    u8 pad0[0x18];
    s32 a[4];
    s32 b[4];
    s32 c[4];
    s32 d[4];
    s32 e[4];
    s32 f[4];
    s32 g[4];
    s32 h[4];
    s32 i[4];
    u8 j[4];
    u8 pad[8];
    u8 k[8];
} Picks;

typedef struct {
    u8 pad0[0x5C0];
} Record;

typedef struct Menu Menu;

typedef struct {
    u8 pad0[0x140];
    void (*refresh)(Menu *);
} MenuVtable;

struct Menu {
    u8 pad0[0x58];
    MenuVtable *vt;
    u8 pad5C[0x264 - 0x5C];
    s32 ids[4];
    s32 f274[4];
    s32 f284[4];
    u8 f294[4];
};

extern char *text_get(s32);
extern s32 func_L00_00747A20(Menu *);
extern char *libc_strcpy(char *, char *);
extern void func_L00_00707A98(void);
extern void func_0045CA60(s32, s32, s32);

extern Setup *match_setup;
extern Block *match_rules;
extern Block net_game_settings;
extern char D_00221288[];
extern Front online_session_state;
extern Players D_001DFAB0;
extern Picks D_00171D38;
extern Record main_pad[];
extern Record *D_0021DDD8[2];
extern s32 control_layout[];
extern s32 *hero_count_ptr;

/* Leaves the player menu: clears the names of the empty slots, copies each chosen player's name, team and stored settings
 * into the game tables, marks the remaining slots free and starts the next screen. */
void func_L00_00747F28(Menu *menu) {
    char *labels[4] = {text_get(0xFF5), text_get(0xFF6), text_get(0xFF7), text_get(0xFF8)};
    s32 i;
    s32 slot;
    s32 n;
    s32 id;
    Record *rec;
    s32 time;
    s32 count;

    for (i = 0; i < 4; i++) {
        if (~menu->ids[i] == 0 || menu->f294[i] == 0) {
            *match_setup->name[i] = D_00221288[0];
        }
    }
    slot = -1;
    n = 0;
    count = func_L00_00747A20(menu);
    online_session_state.f14 = count;
    online_session_state.f20 = count;
    match_setup->count = count;
    for (; n < match_setup->count; n++) {
        do {
            slot++;
        } while (menu->ids[slot] == -1);
        libc_strcpy(match_setup->name[n], labels[n]);
        match_setup->fF0[n] = menu->f274[slot];
        match_setup->fFA[n] = menu->f284[slot];
        match_setup->f104[n] = 0;
        *match_rules = net_game_settings;
        id = menu->ids[slot];
        rec = &main_pad[id];
        D_00171D38.a[n] = D_001DFAB0.a[id];
        D_00171D38.b[n] = D_001DFAB0.b[id];
        D_00171D38.c[n] = D_001DFAB0.c[id];
        D_00171D38.d[n] = D_001DFAB0.d[id];
        D_00171D38.e[n] = D_001DFAB0.e[id];
        D_00171D38.f[n] = D_001DFAB0.f[id];
        D_00171D38.g[n] = D_001DFAB0.g[id];
        D_00171D38.h[n] = D_001DFAB0.h[id];
        D_00171D38.i[n] = D_001DFAB0.i[id];
        D_00171D38.j[n] = D_001DFAB0.j[id];
        D_0021DDD8[n] = rec;
        control_layout[n] = D_001DFAB0.j[id];
        D_00171D38.k[id] = D_001DFAB0.k[id];
        D_001DFAB0.slot[n] = id;
    }
    for (; n < 4; n++) {
        D_001DFAB0.slot[n] = -1;
    }
    func_L00_00707A98();
    menu->vt->refresh(menu);
    time = match_setup->f1A4;
    if (*hero_count_ptr >= 2 && time <= 59) {
        time += 20;
    }
    func_0045CA60(time, 0, -1);
}
