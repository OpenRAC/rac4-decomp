/* cflags: -fno-thread-jumps */
#include "pal/player_marker.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Sub {
    u8 _p0[4];
    f32 x4;
    u8 _p8[0x2C - 0x8];
    u8 x2C;
    u8 _p2D;
    s16 x2E;
    s32 x30;
} Sub;

typedef struct Moby {
    u8 _p0[0x31];
    u8 x31;
    u8 _p32[2];
    u16 mode_flags;
    u8 _p36[0xAC - 0x36];
    Sub *pvars;
} Moby;

typedef struct Player Player;
typedef struct PVTable {
    u8 _p0[0x4C];
    s32 (*x4C)(Player *);
} PVTable;

struct Player {
    u8 _p0[0x14];
    PVTable *vt;
    u8 _p18[0x19FC - 0x18];
    s32 x19FC;
    u8 _p1A00[0x1A20 - 0x1A00];
    f32 x1A20;
    u8 _p1A24[0x2660 - 0x1A24];
    u8 x2660;
    u8 _p2661[0x266D - 0x2661];
    u8 x266D;
    u8 _p266E[0x2E10 - 0x266E];
    s32 x2E10;
};

extern s32 D_0038EB24[];
extern int D_00222BA4;
extern s32 *hero_count_ptr;
extern s32 D_0024AFF0[];

extern void callback_list_append_pal(void *, void (*)(), Moby *);
extern void scoped_rifle_draw_scope_overlay();
extern s32 hero_current_weapon_has_ammo(Player *);

void scoped_rifle_update_aim(Moby *m, Player *p)
{
    Sub *s = m->pvars;

    if (p->x266D != 0) {
        m->x31 = 0;
        m->mode_flags |= 1;
    }
    if (p->x266D != 0 && D_0038EB24[0] == 0) {
        callback_list_append_pal(&D_00222BA4, scoped_rifle_draw_scope_overlay, m);
        if (*hero_count_ptr == 1) {
            D_0024AFF0[0] = *hero_count_ptr;
        }
    }
    if (p->x2660 == 0 && p->x1A20 >= 1.0f) {
        s->x2C = 1;
        s->x30 = p->x19FC;
    } else {
        s->x2C = 0;
        s->x30 = 0;
    }
    if (p->x2E10 == 0 && s->x2C != 0) {
        s->x2E++;
        if (s->x2E >= 0x1A) {
            s->x2E = 0;
        }
        if (s->x4 <= 0.0f && hero_current_weapon_has_ammo(p) != 0 && s->x2E >= 5 && p->x266D != 0) {
            target_marker_add(p->vt->x4C(p), m, 0x200000FF, NULL, 3, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (p->x266D != 0) {
        target_marker_add(p->vt->x4C(p), m, 0xA0FFFFFF, NULL, 3, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}
