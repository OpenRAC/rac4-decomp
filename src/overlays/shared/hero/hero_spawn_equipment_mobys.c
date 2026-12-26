#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q aligned[11];
    struct {
        u8 pad00[0x20];
        s16 classId;
        u8 pad22[2];
        s16 privateSize;
        u8 pad26[8];
        u8 type;
        u8 pad2F[0x18];
        u8 selector;
    } fields;
} Descriptor;

typedef struct {
    u8 pad00[6];
    u8 enabled;
    u8 pad07[0x24 - 7];
    f32 scale;
} Model;

typedef struct Object Object;

typedef struct {
    u8 pad00[0x64];
    Object *other;
    u8 primary;
} Pair;

struct Object {
    u8 pad00[0x24];
    Model *model;
    u8 pad28[9];
    u8 active;
    u16 opacity;
    u16 flags;
    u8 pad36[2];
    u64 data;
    u8 pad40[0x15];
    u8 state;
    u8 pad56[0xE];
    u8 low, high, detail, paired;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x1C];
    s32 owner;
    u8 pad94[0x14];
    void *update;
    Pair *pair;
    u8 padB0[8];
    Object *parent;
};

typedef struct {
    s32 id;
    u8 pad04[0x3EC - 4];
    f32 cooldown;
    u8 pad3F0[0x22F0 - 0x3F0];
    Object *weapon_moby, *second_weapon_moby;
    u8 f22F8;
    u8 pad22F9[7];
    s32 flags, frame;
    u8 f2308;
    u8 pad2309[0xB];
    s32 mode, weapon_id;
    u8 pad231C[0x24];
    Object *extra[2];
    u8 pad2348[0x1C];
    s32 f2364, f2368;
    u8 pad236C[0x24];
    Object *stale_moby;
    u8 pad2394[0x4C];
    Object *accessory;
    u8 pad23E4[0xCC];
    s32 default_weapon;
    u8 pad24B4[0x2665 - 0x24B4];
    u8 f2665;
    u8 pad2666[7];
    u8 is_local;
    u8 pad266E[3];
    u8 type;
    u8 pad2672[2];
    s32 required;
    u8 pad2678[0x14];
    s32 requested_weapon;
    u8 pad2690[0x54];
    u8 *equipment;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Object *parent;
} EquipmentHero;

extern s32 level_frame_count_l00;
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 is_multiplayer;
extern Descriptor *weapon_def_get(s32, s32);
extern Object *moby_spawn(s32, s32);
extern s16 weapon_get_level(void *, s32);
extern void weapon_set_upgraded_appearance(Object *, s32, s32);
extern s32 func_L00_006FFE50(u8 *, s32);
extern f32 weapon_get_fire_interval(s32);
extern s32 weapon_has_ammo(u8 *, s32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void moby_delete(void *);
extern s32 func_L00_006BEC80(s32, Object *);

/* Sets a new item moby's two level-of-detail bytes by whether the hero is local and the player
   count setting, and byte 16 when its model has the flag. */
static inline void set_detail(EquipmentHero *p, Object *obj)
{
    if (!p->is_local || *hero_count_ptr >= 2) {
        obj->low = 0;
        obj->high = 10;
    } else {
        obj->low = 10;
        obj->high = 32;
    }
    if (obj->model && obj->model->enabled) obj->detail = 16;
}

/* Initializes a new weapon moby from its definition, stores it as the first or second weapon and
   works out the weapon's remaining cooldown in seconds. */
static inline void setup(EquipmentHero *p, Object *obj, s32 id, Descriptor *def, s32 secondary)
{
    s32 frames_since_use;
    f32 seconds_left;

    obj->opacity = 255;
    obj->active = 1;
    obj->data = p->parent->data;
    obj->parent = p->parent;
    if (secondary) obj->flags |= 0x8000;
    obj->scale = obj->model->scale * 1.2f;
    obj->state |= 0x10;
    weapon_set_upgraded_appearance(obj, def->fields.selector, weapon_get_level(p->equipment, def->fields.selector));
    set_detail(p, obj);
    if (secondary) p->second_weapon_moby = obj;
    else p->weapon_moby = obj;
    p->f2308 = 0;
    p->mode = 2;
    frames_since_use = game_frame_count - func_L00_006FFE50(p->equipment, id);
    if (frames_since_use >= 0) {
        if (frames_since_use > (s32)(weapon_get_fire_interval(id) * 60.0f)) {
            p->cooldown = 0.0f;
        } else {
            seconds_left = ((s32)(weapon_get_fire_interval(id) * 60.0f) - frames_since_use) * (1.0f / 60.0f);
            if (seconds_left == 1275627648.0f) p->cooldown = 0.0f;
            else p->cooldown = seconds_left;
        }
    }
    p->f2665 = 0;
    if (secondary) p->f22F8 = 0;
    if (weapon_has_ammo(p->equipment, id) && !weapon_has_ammo(p->equipment, id))
        p->f2308 = 255;
    if (id == 1) {
        obj->owner = p->id;
        p->flags = 0x80;
        p->mode = 2;
        obj->state &= ~0x10;
        moby_set_anim(obj, 1, 1, 0.0f);
    } else if (is_multiplayer != 1) {
        p->flags = 0x20;
    } else if (!secondary) {
        p->flags = 0;
    }
    p->type = weapon_def_get(p->weapon_id, 0)->fields.type;
}

/* Creates the mobys the hero is missing: the requested weapon (two for class 0x1094), an
   accessory outside multiplayer and two class 0x262D mobys; it also deletes a stale moby. */
void hero_spawn_equipment_mobys(void *hero_ptr)
{
    EquipmentHero *hero = hero_ptr;
    Descriptor desc;
    Object *obj;
    Pair *pair;
    s32 id;

    if (!hero->weapon_moby && level_frame_count_l00 > hero->frame && (!hero->required || hero->required == hero->requested_weapon)) {
        id = hero->requested_weapon;
        if (!id) {
            id = 1;
            if (hero->default_weapon) id = hero->default_weapon;
        }
        weapon_def_get(id, 0);
        hero->weapon_id = id;
        desc = *weapon_def_get(id, 0);
        obj = moby_spawn(desc.fields.classId, desc.fields.privateSize);
        if (obj) setup(hero, obj, id, &desc, 0);
        if (desc.fields.classId == 0x1094) {
            obj = moby_spawn(desc.fields.classId, desc.fields.privateSize);
            if (obj) {
                setup(hero, obj, id, &desc, 1);
                pair = hero->weapon_moby->pair;
                pair->other = hero->second_weapon_moby;
                pair->primary = 1;
                pair = hero->second_weapon_moby->pair;
                pair->other = hero->weapon_moby;
                pair->primary = 0;
            }
            hero->weapon_moby->paired = 1;
        }
    }
    if (!hero->accessory) {
        if (is_multiplayer != 1) {
            Object *obj = moby_spawn(0x246B, 0x80);
            if (obj) {
                obj->active = 1;
                obj->opacity = 32;
                obj->data = hero->parent->data;
                if (obj->model && obj->model->enabled) obj->detail = 16;
                hero->accessory = obj;
            }
        }
    } else {
        hero->accessory->flags |= 0x80;
    }
    if (hero->stale_moby) {
        moby_delete(hero->stale_moby);
        hero->stale_moby = NULL;
    }
    {
        Object *current = NULL;

        if (hero->mode == 2) current = hero->weapon_moby;
        if (func_L00_006BEC80((s32)hero, current)) current->state |= 0x10;
    }
    hero->f2368 = 17;
    if (!hero->extra[0]) {
        Object *obj = moby_spawn(0x262D, 0x80);
        if (obj) {
            obj->opacity = 128;
            obj->active = 1;
            obj->data = hero->parent->data;
            obj->flags |= 0x8000;
            obj->update = NULL;
            set_detail(hero, obj);
            hero->extra[0] = obj;
            hero->f2364 = 2;
        }
        obj = moby_spawn(0x262D, 0x80);
        if (obj) {
            obj->opacity = 128;
            obj->active = 1;
            obj->data = hero->parent->data;
            obj->update = NULL;
            set_detail(hero, obj);
            hero->extra[1] = obj;
            hero->f2364 = 2;
        }
    }
}
