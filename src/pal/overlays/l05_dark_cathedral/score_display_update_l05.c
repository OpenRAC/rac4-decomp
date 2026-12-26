#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xFA];
    u8 xFA[10];
    u8 x104[10];
    u8 pad10E[0x1A9 - 0x10E];
    u8 x1A9;
} Net;

typedef struct {
    u8 pad0[0x19];
    u8 x19;
    u8 x1A;
    u8 pad1B[0x1D - 0x1B];
    u8 x1D;
    u8 pad1E[0x22 - 0x1E];
    s8 x22;
    u8 pad23[0x32 - 0x23];
    s8 x32;
} Opts;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x4CC - 0x8];
    f32 x4CC[10];
} Score;

typedef struct {
    u8 b;
    u8 pad1[15];
} Cell;

typedef struct {
    Cell e[10];
    u8 x[10];
} Grid;

typedef struct {
    u8 pad0[0x2F14];
    s32 x2F14;
} Pl;

extern Net *D_L00_0021E070;
extern Opts *match_rules;
extern Score D_0038BA00;
extern s32 level_game_time_pal[];
extern Grid D_001729E3;
extern Pl *hero_list[];
extern u8 D_0038C04C[];

extern void ui_menu_enter_pending_page_level(s32);
extern void ui_widgets_destroy_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l05(void) {
    s32 mode = D_L00_0021E070->x1A9;
    Opts *o;
    s32 i, j, n, next;
    s32 b, c, cj, cnext, d, e;
    f32 sum;
    s32 total;

    if (D_0038BA00.x0 == -1) {
        ui_menu_enter_pending_page_level(-1);
    } else {
        n = D_0038BA00.x0 - (level_game_time_pal[0] - D_0038BA00.x4);
        if (n < 0) {
            n = 0;
        }
        ui_menu_enter_pending_page_level(n);
    }
    o = match_rules;
    if (o->x1D != 0 || mode == 3) {
        if (o->x22 != 0) {
            Grid *g = &D_001729E3;
            for (i = 0; i < 10; i = next) {
                j = 0;
                sum = 0.0f;
                next = i + 1;
                for (; j < 10; j++) {
                    if ((D_L00_0021E070->x104[j] != 0xFF && D_L00_0021E070->xFA[j] == i) ||
                        (g->e[j].b != 0 && D_001729E3.x[j] == i)) {
                        sum += D_0038BA00.x4CC[j];
                    }
                }
                ui_widgets_destroy_level(i, (s32)sum);
            }
        } else {
            for (b = 0; b < 10; b++) {
                if (D_L00_0021E070->x104[b] != 0xFF && hero_list[b] != NULL) {
                    ui_widgets_destroy_level(hero_list[b]->x2F14, (s32)D_0038BA00.x4CC[b]);
                }
            }
        }
    } else if (o->x19 != 0 || mode == 2 || mode == 4) {
        if (match_rules->x22 != 0 && match_rules->x32 == 0) {
            Grid *g2 = &D_001729E3;
            for (c = 0; c < 10; c = cnext) {
                total = 0;
                cj = 0;
                cnext = c + 1;
                for (; cj < 10; cj++) {
                    if ((D_L00_0021E070->x104[cj] != 0xFF && D_L00_0021E070->xFA[cj] == c) ||
                        (g2->e[cj].b != 0 && D_001729E3.x[cj] == c)) {
                        total += match_get_player_score(cj);
                    }
                }
                ui_widgets_destroy_level(c, total);
            }
        } else {
            for (d = 0; d < 10; d++) {
                if (D_L00_0021E070->x104[d] != 0xFF && hero_list[d] != NULL) {
                    ui_widgets_destroy_level(func_00513820(hero_list[d]), match_get_player_score(d));
                }
            }
        }
    } else if (o->x1A != 0 || mode == 1) {
        for (e = 0; e < 10; e++) {
            ui_widgets_destroy_level(e, D_0038C04C[e]);
        }
    }
}
