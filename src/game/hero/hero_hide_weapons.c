#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Moby {
    char pad0[0x20];
    u8 state;
    char pad21[0x13];
    u16 mode_flags;
    char pad36[0x62];
    s32 collision_data;
    char pad9C[0x20];
    s16 class_id;
} Moby;

typedef struct WeaponSlot {
    Moby *a;
    Moby *b;
    char pad8[0x48];
} WeaponSlot;

typedef struct Hero {
    char pad0[0x634];
    Moby *obj;
    char pad638[0x22F0 - 0x638];
    WeaponSlot slots[6];
    char pad24D0[0x25CC - 0x24D0];
    s32 state;
    char pad25D0[0x2663 - 0x25D0];
    u8 weapons_disabled;
    u8 item_switch_blocked;
    char pad2665[3];
    u8 unk2668;
    char pad2669[0x2F10 - 0x2669];
    s32 index;
} Hero;

typedef struct Info {
    char pad0[0x86];
    s16 kind;
} Info;

typedef struct Ent {
    char pad0[0x50];
    Info *info;
    char pad54[0x470 - 0x54];
} Ent;

typedef struct List {
    char pad0[0x84];
    s16 count;
    char pad86[0x1F0 - 0x86];
    Moby *items[1];
} List;

extern void hero_show_weapons(Hero *hero);
extern s32 func_00525190(Hero *hero);
extern s32 game_state;
extern s32 is_online_game;
extern Ent cameras[];
extern List level_load_state[];

/* Hides the hero's held objects by setting flag bit 0, with exceptions for weapons 0xF and 1.
   With certain camera kinds it shows them instead. */
void hero_hide_weapons(Hero *hero)
{
    s32 i;

    if (is_online_game != 1 && game_state != 2) {
        s16 camera_kind = ((Ent *)(hero->index * sizeof(Ent) + (char *)cameras))->info->kind;
        if (camera_kind == 0x17 || camera_kind == 0x13) {
            hero_show_weapons(hero);
            return;
        }
    }
    hero->obj->mode_flags |= 1;
    if (hero->state != 0x1D && hero->state != 1 && func_00525190(hero) == 0) {
        hero->obj->collision_data = 0;
    }
    for (i = 0; i < 6; i++) {
        if (i == 0 && func_00525190(hero) == 2 && game_state != 2) {
            continue;
        }
        if (game_state == 2) {
            s32 found = 0;
            s32 k;
            for (k = 0; k < level_load_state[0].count; k++) {
                Moby *o = level_load_state[0].items[k];
                if (o != 0 && o->class_id == 0) {
                    found = 1;
                }
            }
            if (found) {
                continue;
            }
        }
        {
            Hero *slot_hero = (Hero *)(i * sizeof(WeaponSlot) + (char *)hero);
            if (slot_hero->slots[0].a != 0) {
                slot_hero->slots[0].a->mode_flags |= 1;
            }
            if (slot_hero->slots[0].b != 0) {
                slot_hero->slots[0].b->mode_flags |= 1;
            }
        }
    }
    if (*(s32 *)((char *)hero + 0x2318) == 0xF) {
        Moby *o = hero->slots[0].a;
        if (o != 0 && game_state == 0 && hero->weapons_disabled == 0 && hero->unk2668 == 0 && hero->item_switch_blocked == 0) {
            o->mode_flags &= 0xFFBE;
        }
    }
    if (*(s32 *)((char *)hero + 0x2318) == 1) {
        Moby *o = hero->slots[0].a;
        if (o != 0 && game_state == 0 && o->state != 0) {
            o->mode_flags &= 0xFFBE;
        }
    }
}
