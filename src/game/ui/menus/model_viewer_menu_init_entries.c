#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0x23];
    u8 alpha;
} Moby;

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 id;
    Moby *obj;
    s32 picture_index;
    s32 f10, f14, f18, f1C, f20;
} ModelViewerEntry;

extern ModelViewerEntry model_viewer_entries[];
extern s32 text_get(s32);
extern Moby *hud_moby_create(s32, s32, const vu0_q *);
extern s32 bonus_goal_try_award(s32, s32 *, s32 *);

/* Fills in the six template entries (texts and ids), creates their objects and marks which are available. */
void model_viewer_menu_init_entries(void)
{
    vu0_q place;
    s32 known;
    s32 waiting;
    s32 i;
    s32 count = 2;

    model_viewer_entries[0].id = 0x26FA;
    model_viewer_entries[0].f10 = text_get(0x3247);
    model_viewer_entries[0].f1C = text_get(0x3259);
    model_viewer_entries[0].f20 = text_get(0x325F);
    model_viewer_entries[0].f14 = text_get(0x324D);
    model_viewer_entries[0].f18 = text_get(0x3253);
    model_viewer_entries[0].picture_index = 4;
    model_viewer_entries[1].id = 0x26FB;
    model_viewer_entries[1].f10 = text_get(0x3246);
    model_viewer_entries[1].f1C = text_get(0x3258);
    model_viewer_entries[1].f20 = text_get(0x325E);
    model_viewer_entries[1].f14 = text_get(0x324C);
    model_viewer_entries[1].f18 = text_get(0x3252);
    model_viewer_entries[1].picture_index = 3;
    model_viewer_entries[2].id = 0x26FC;
    model_viewer_entries[2].f10 = text_get(0x3245);
    model_viewer_entries[2].f1C = text_get(0x3257);
    model_viewer_entries[2].f20 = text_get(0x325D);
    model_viewer_entries[2].f14 = text_get(0x324B);
    model_viewer_entries[2].f18 = text_get(0x3251);
    model_viewer_entries[2].picture_index = count;
    count = 5;
    model_viewer_entries[3].id = 0x26FD;
    model_viewer_entries[3].f10 = text_get(0x3244);
    model_viewer_entries[3].f1C = text_get(0x3256);
    model_viewer_entries[3].f20 = text_get(0x325C);
    model_viewer_entries[3].f14 = text_get(0x324A);
    model_viewer_entries[3].f18 = text_get(0x3250);
    model_viewer_entries[3].picture_index = 1;
    model_viewer_entries[4].id = 0x26FE;
    model_viewer_entries[4].f10 = text_get(0x3249);
    model_viewer_entries[4].f1C = text_get(0x325B);
    model_viewer_entries[4].f20 = text_get(0x3261);
    model_viewer_entries[4].f14 = text_get(0x324F);
    model_viewer_entries[4].f18 = text_get(0x3255);
    model_viewer_entries[4].picture_index = 6;
    model_viewer_entries[5].id = 0x2716;
    model_viewer_entries[5].f10 = text_get(0x3248);
    model_viewer_entries[5].f1C = text_get(0x325A);
    model_viewer_entries[5].f20 = text_get(0x3260);
    model_viewer_entries[5].f14 = text_get(0x324E);
    model_viewer_entries[5].f18 = text_get(0x3254);
    model_viewer_entries[5].picture_index = count;

    place = vu0_pack(vu0_pair_const(0xBF933333, 0x3CCCCCCD), vu0_pair_const(0x3C23D70A, 0));
    for (i = 0; i <= count; i++) {
        s32 id = model_viewer_entries[i].id;
        Moby *obj = hud_moby_create(i, id, &place);

        if (obj != 0) {
            model_viewer_entries[i].obj = obj;
            obj->alpha = 0;
        }
        waiting = 0;
        known = model_viewer_entries[i].enabled;
        model_viewer_entries[i].enabled = bonus_goal_try_award(id, &known, &waiting);
    }
}
