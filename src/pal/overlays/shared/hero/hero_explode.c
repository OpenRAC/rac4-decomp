/* cflags: @divpad -G16 */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(u8 *, s32, s32, s32, s32);
} PlayerMethods;

extern s32 D_0021E734;
extern s32 session_host_client_id[];
extern PalEffectQuad D_L00_00222390;
extern void hero_reset_inventory(u8 *);
extern void hero_restore_current_weapon(u8 *, s32);
extern PalEffectQuad vector_limit_length(PalEffectQuad, f32);
extern void moby_spawn_particles_pal(void *, s32, PalEffectQuad, s32, s32, u8, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 sound_play_class_on_moby(s32, s32, s32, s32);
extern void vehicle_event_send(char *, u32, u16, s32);

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

/* Reset the attached object and auxiliary states, then emit the position effect. */
void hero_explode(u8 *p)
{
    u8 *obj = F(p, u8 *, 0x2EF0);
    u8 *aux;

    if (obj) {
        PalEffectQuad direction;
        obj[0x30] = 0xFF;
        F(obj, u16, 0x32) = 64;
        obj[0x31] = 1;
        F(obj, PalEffectQuad, 0x10) = F(p, PalEffectQuad, 0xA0);
        F(obj, PalEffectQuad, 0xF0) = F(p, PalEffectQuad, 0xB0);
        F(obj, u16, 0x34) |= 1;
        F(obj, s32, 0xA8) = 0;
        obj[0x31] = 0;
        F(p, PlayerMethods *, 0x14)->f3C(p, 0, 1, 0, 1);
        if (D_0021E734 == 1) {
            hero_reset_inventory(p);
            if (F(p, s32, 0x2EE8)) hero_restore_current_weapon(p, 0);
        }
        p[0x2663] = 1;
        F(p, s16, 0x3BA) = 0xA7;
        F(p, s16, 0x414) = 0;
        F(p, s16, 0x416) = 0;
        F(p, s16, 0x40A) = 0;
        F(p, s16, 0x408) = 0;
        if (D_0021E734 != 1) F(p, f32, 0x2E20) = 0.0f;
        F(F(p, u8 *, 0x2EF0), u16, 0x34) &= 0xEFFF;
        F(F(p, u8 *, 0x2EF0), s32, 0x98) = 0;
        direction = vector_limit_length(F(p, PalEffectQuad, 0x150), 0.10000001f);
        if (D_0021E734 == 1) {
            f32 base = F(F(obj, u8 *, 0x24), f32, 0x24);
            f32 scale = F(obj, f32, 0x70) / base;
            F(obj, f32, 0x70) = base + base;
            moby_spawn_particles_pal(obj, 0x7FFF, direction, 1, 20, 255, 180, 0, -0.2f, 3.0f, 6.0f, 5.0f, 15.0f, -1.0f, -1.0f, 0);
            F(obj, f32, 0x70) = F(F(obj, u8 *, 0x24), f32, 0x24) * scale;
            sound_play_class_on_moby(0x3D, 0, F(p, s32, 0x2EF0), 0x251C);
        }
    }
    p[0x2662] = 2;
    aux = F(p, u8 *, 0x2DF0);
    if (aux && aux[0x20] != 0xFE && aux[0x20] != 0xFD) {
        aux = F(aux, u8 *, 0xAC);
        if (aux) F(aux, s32, 0x2B0) = 1;
    }
    aux = F(p, u8 *, 0x2EF4);
    if (aux && p[0x266D]) {
        F(aux, s32, 0x2E8) = 0;
        aux = F(aux, u8 *, 0x2B0);
        if ((u32)(aux[0x67] - 9) >= 3)
            vehicle_event_send(F(p, char *, 0x2EF4), 0xFFFFFFFF, 6, session_host_client_id[0]);
    }
    if (D_0021E734 == 1) {
        explosion_spawn(F(p, PalEffectQuad, 0xA0), 1, 15, 10, 4, 8, 25, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      D_L00_00222390);
    } else {
        explosion_spawn(F(p, PalEffectQuad, 0xA0), 1, 15, 10, 4, 8, 25, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 1, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      D_L00_00222390);
    }
    p[0x2ED6] = 1;
}
