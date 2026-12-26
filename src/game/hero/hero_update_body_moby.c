/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 pos;
    u8 pad20[0x24 - 0x20];
    u8 *coll;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[0x55 - 0x2D];
    u8 f55;
    u8 pad56[0x66 - 0x56];
    u8 f66;
    u8 pad67[0x98 - 0x67];
    s32 f98;
    u8 pad9C[0xF0 - 0x9C];
    u128 rot;
} Obj;

typedef struct {
    u8 pad00[0x20];
    u8 matrix[0x30];
    u8 pad50[0xA0 - 0x50];
    u128 pos;
    u128 rot;
    u8 padC0[0x1F0 - 0xC0];
    f32 top;
    f32 bottom;
    u8 pad1F8[0x204 - 0x1F8];
    f32 radius;
    u8 pad208[0x3A0 - 0x208];
    s16 timer;
    u8 pad3A2[0x25D4 - 0x3A2];
    s32 state;
    u8 pad25D8[0x2EF0 - 0x25D8];
    Obj *obj;
} Hero;

extern void hero_update_moby_bob(Hero *);
extern void hero_update_moby_wobble(Hero *);
extern void copy_aligned(void *, const void *, s32);
extern void moby_update_bounds(Obj *);
extern void hero_apply_gravity(Hero *, void *, void *, f32);
extern void moby_set_collision_sphere(Obj *, s32, void *, f32, f32);
extern s32 func_00515740(Hero *);

/* Places the hero's body moby on the hero and, unless a timer runs, fits its two collision shapes between bottom and top. */
void hero_update_body_moby(Hero *hero)
{
    u128 point;
    Obj *moby;
    f32 height;
    f32 lift;

    hero->obj->f2C = 0xFF;
    hero->obj->pos = hero->pos;
    hero_update_moby_bob(hero);
    hero->obj->rot = hero->rot;
    hero_update_moby_wobble(hero);
    copy_aligned((u8 *)hero->obj + 0xC0, hero->matrix, 0x30);
    hero->obj->f55 &= 0x7F;
    hero->obj->f55 &= 0xDF;
    moby_update_bounds(hero->obj);
    moby = hero->obj;
    if (moby->coll != 0 && moby->coll[6] != 0) {
        moby->f66 = 16;
    } else {
        hero->obj->f66 = 16;
    }
    if (hero->timer != 0) {
        return;
    }
    if (hero->obj->f98 == 0) {
        return;
    }
    point = hero->pos;
    hero_apply_gravity(hero, &point, &point, -hero->bottom);
    height = hero->top - hero->bottom;
    height = height < 0.05f ? 0.05f : height;
    moby_set_collision_sphere(hero->obj, 0, &point, hero->radius, height);
    lift = hero->radius + 0.05f;
    if (hero->state == 4) {
        lift += 0.15f;
    }
    if (func_00515740(hero) != 0) {
        lift = hero->bottom;
    }
    point = hero->pos;
    hero_apply_gravity(hero, &point, &point, -lift);
    height = hero->top - lift;
    height = height < 0.05f ? 0.05f : height;
    moby_set_collision_sphere(hero->obj, 1, &point, hero->radius, height);
}
