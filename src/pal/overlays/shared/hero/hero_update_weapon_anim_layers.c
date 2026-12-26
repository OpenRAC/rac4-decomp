/* PAL version of func_L00_006B82D0: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Tail shape (dead else-if arm) follows rac3-decomp func_L39_0062BF58. */
typedef struct {
    u8 *handle[2];
} HandlePair;

typedef struct {
    u8 pad0[0x644];
    s32 f644;
    u8 pad648[8];
    s32 f650;
    u8 pad654[0x7E0 - 0x654];
    u8 *weapon_layers[2];
    HandlePair anim_layer_handles;
    u8 pad7F0[4];
    s32 f7F4;
    u8 pad7F8[4];
    s32 layer_weapon_id;
    s32 restart_layer[2];
    u8 pad808[0x2318 - 0x808];
    s32 weapon_id;
    u8 pad231C[0x25CC - 0x231C];
    s32 state;
    u8 pad25D0[0x268C - 0x25D0];
    s32 f268C;
    u8 pad2690[0x2E20 - 0x2690];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    u8 *moby;
} Hero;

extern s32 func_L00_006BB8B0(void *, s32, s32);
extern void moby_fade_out_anim_layer(void *, void *, s32);
extern void hero_get_weapon_anim(void *, s32);
extern s32 hero_anim_item_pitch(const u8 *owner, s32 selector, f32 *output);
extern void hero_add_weapon_anim_layer_ntsc(void *, s32, s32, s32, s32, s32);
extern s32 hero_weapon_anim_start_frames[2];

/* Keeps the two weapon animation layers in step with the weapon and animation: adds the wanted
   ones, releases the rest, restarts finished ones and sets their frame. */
void hero_update_weapon_anim_layers(Hero *hero) {
    s32 slot;
    for (slot = 0; slot < 2; slot++) {
        s32 made = 0;
        f32 out;
        s32 wanted = func_L00_006BB8B0(hero, slot, hero->moby[0x54]);
        s32 bits = wanted & 0x40;
        s32 alt = bits != 0;
        u8 *layer;
        HandlePair *other;

        if (wanted != 0 && hero->weapon_id != hero->layer_weapon_id) {
            if (hero->weapon_layers[slot] != 0) {
                if (hero->state == 0x7D) {
                    if (hero->f268C == 2) goto kept;
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 1);
                } else {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 6);
                }
                hero->weapon_layers[slot] = 0;
            kept:;
            }
            hero_add_weapon_anim_layer_ntsc(hero, slot, alt, hero->moby[0x54], 0,
                              hero->f650 < 0 ? hero->f644 : hero_weapon_anim_start_frames[hero->f650]);
        } else if (wanted != 0 && hero->weapon_layers[slot] == 0 && hero->anim_layer_handles.handle[slot] == 0) {
            made = 1;
            if (wanted & 0x20) {
                hero_add_weapon_anim_layer_ntsc(hero, slot, alt, 0, 0, 0x11);
            } else {
                hero_add_weapon_anim_layer_ntsc(hero, slot, alt, hero->moby[0x54], 0,
                                  hero->f650 < 0 ? hero->f644 : hero_weapon_anim_start_frames[hero->f650]);
            }
        } else if (wanted == 0) {
            if (hero->weapon_layers[slot] != 0) {
                if (hero->weapon_id == 5) {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 7);
                }
                if (hero->weapon_id == 15) {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 7);
                } else {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 0x19);
                }
                hero->weapon_layers[slot] = 0;
            } else {
                continue;
            }
        }
        layer = hero->weapon_layers[slot];
        if (layer != 0) {
            u32 a54 = hero->moby[0x54];
            u32 b54;
            if (a54 >= 5) hero_get_weapon_anim(hero, 0);
            if (hero->restart_layer[slot] != 0 || hero->weapon_layers[slot][0x16] == 0 || hero->weapon_layers[slot][0x16] == 0xFF) {
                hero->restart_layer[slot] = 0;
                moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 8);
                hero->weapon_layers[slot] = 0;
                hero_add_weapon_anim_layer_ntsc(hero, slot, alt, hero->moby[0x54], 0, 8);
            }
            other = &hero->anim_layer_handles;
            if (other->handle[slot] != 0 || hero->f7F4 != 0) {
                if (hero->weapon_layers[slot] != 0) {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 6);
                    hero->weapon_layers[slot] = 0;
                }
            } else if ((b54 = hero->moby[0x54]) == 0x73 || hero->health <= 0.0f) {
                if (hero->weapon_layers[slot] != 0) {
                    moby_fade_out_anim_layer(hero->moby, hero->weapon_layers[slot], 6);
                    hero->weapon_layers[slot] = 0;
                }
            }
            hero_anim_item_pitch((u8 *)hero, hero->moby[0x54], &out);
            if (!made) {
                u16 anim = hero->moby[0x54];
                s32 i;
                s32 t;
                s32 cur = layer[0x14];
                if (cur != 0xFF) {
                    for (i = 0; i < 2; i++) { t = hero->moby[0x54]; layer[0x14] = t; }
                    cur = t;
                } else if (layer[0x14] != anim && anim != 0 && wanted != 0) {
                    made = 1; alt = 0;
                }
                if (cur != 0xFF) {
                    *(s32 *)(layer + 8) = 0;
                    *(s16 *)(layer + 0xC) = hero->f644;
                }
            }
        }
    }
}
