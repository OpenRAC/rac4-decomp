#include "common.h"

typedef struct {
    s32 id;
    u8 ready;
    u8 pad05[3];
    s32 score;
} Player;

typedef struct {
    s32 f0, frame, value, fC, slots[3];
} Panel;

typedef struct {
    s32 name, icon;
} Labels;

typedef struct {
    s32 f0;
    Labels labels;
} Row;

typedef struct {
    u8 pad00[8];
    char text[0x1C];
    s32 slots[3];
    s32 count;
} Team;

typedef struct {
    u8 pad00[0xC];
    s32 rows;
} Board;

typedef struct {
    u8 pad00[0xA];
    u8 fA;
} Menu;

extern s32 D_00221718;
extern char D_0021F780[];
extern Menu *D_0021DFF0;
extern Panel D_003D1AC8[];
extern Row D_003D1B00[];
extern Team D_003095D0[];
extern Board D_003095B0;
extern void func_004B01F0(Player **, Player **);
extern u32 func_00498918(s32, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_005056C8(s32, u32, u32, u32, u32);
extern s32 func_00505328(s32, u32);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00504F68(s32, s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_0011D920(char *, const char *, ...);

static __inline__ void draw_row(s32 i, u32 main, u32 light, u32 shade) {
    func_005056C8(func_004A1A60(&D_00221718, D_003D1B00[i].labels.icon), shade, main, main, light);
    func_00505328(func_004A1A60(&D_00221718, D_003D1B00[i].labels.name), light);
}

typedef struct {
    u8 on;
} Flag;

static __inline__ s32 shown(const Player *player) {
    Flag flag;

    flag.on = 0;
    if (player->ready) {
        flag.on = D_0021DFF0->fA == 0;
    }
    return flag.on;
}

/* Draws the two team panels of the scoreboard: coloured rows for each player and each team's score. */
void func_004B0290(void) {
    Player *players[2];
    u32 c0, c1, c2;
    s32 count;
    s32 i, j;

    func_004B01F0(&players[0], &players[1]);
    c0 = func_00498918(players[0]->id, 0);
    c2 = func_00498918(players[0]->id, 2);
    c1 = func_00498918(players[0]->id, 1);
    count = D_003095D0[0].count;
    func_005056C8(func_004A1A60(&D_00221718, D_003D1AC8[0].frame), c2, c0, c0, c1);
    for (i = 0; i < count; i++) {
        draw_row(i, c0, c2, c1);
    }
    c0 = func_00498918(10, 0);
    c2 = func_00498918(10, 2);
    c1 = func_00498918(10, 1);
    count = D_003095B0.rows - D_003095D0[1].count;
    for (; i < count; i++) {
        draw_row(i, c0, c2, c1);
    }
    c0 = func_00498918(players[1]->id, 0);
    c2 = func_00498918(players[1]->id, 2);
    c1 = func_00498918(players[1]->id, 1);
    count = D_003095B0.rows;
    func_005056C8(func_004A1A60(&D_00221718, D_003D1AC8[1].frame), c2, c0, c0, c1);
    for (; i < count; i++) {
        draw_row(i, c0, c2, c1);
    }
    for (i = 0; i < 2; i++) {
        if (players[i]->score >= 1000) {
            func_005058E0(func_004A1A60(&D_00221718, D_003D1AC8[i].value), 0.8f, 0.8f);
        }
        func_0011D920(D_003095D0[i].text, D_0021F780, players[i]->score);
        func_00504F68(func_004A1A60(&D_00221718, D_003D1AC8[i].f0), shown(players[i]));
        for (j = 0; j < 3; j++) {
            if (D_003095D0[i].slots[j] != 0) {
                func_005054F8(func_004A1A60(&D_00221718, D_003D1AC8[i].slots[j]), D_003095D0[i].slots[j]);
            } else {
                func_005054F8(func_004A1A60(&D_00221718, D_003D1AC8[i].slots[j]), 0x754B);
            }
        }
    }
}
