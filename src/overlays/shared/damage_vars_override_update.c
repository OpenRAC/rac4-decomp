#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef void (*Handler)(void *, void *);

typedef struct Moby Moby;
struct Moby {
    u8 pad00[0x28];
    Moby *next;
    u8 pad2C[0xB4 - 0x2C];
    s16 fB4;
    u16 fB6;
    u8 padB8[0xBC - 0xB8];
    s16 oclass;
};

typedef struct {
    f32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
} DamageVars;

typedef struct {
    s16 oclass;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
} DamageOverride;

typedef struct {
    DamageOverride entries[20];
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
} DamageOverrideTable;

extern Moby *moby_active_list_head;
extern u8 D_003AA270[];
extern void *moby_get_damage_vars(void *object);
extern s32 game_is_challenge_mode(void);
extern void moby_scale_damage_vars_arena(void *moby);

/* For each moby whose class has an entry in the 20-entry table at self+0xAC, apply the entry's non -1 overrides to its `moby_get_damage_vars` record and to 0xB6/0xB4, scale them by the table floats when `game_is_challenge_mode`() is nonzero, and call the 0x2090 handler for class 0x205C. */
void damage_vars_override_update(u8 *self)
{
    Moby *moby;
    DamageOverrideTable *table = *(DamageOverrideTable **)(self + 0xAC);
    DamageVars *anim;
    Handler *h;
    s32 i;

    for (moby = moby_active_list_head; moby != NULL; moby = moby->next) {
        anim = moby_get_damage_vars(moby);
        if (anim == NULL) {
            continue;
        }
        for (i = 0; i < 20; i++) {
            if (table->entries[i].oclass == -1 || table->entries[i].oclass != moby->oclass) {
                continue;
            }
            if (table->entries[i].f2 != -1) {
                anim->f0 = anim->f4 = table->entries[i].f2;
                moby_scale_damage_vars_arena(moby);
            }
            if (table->entries[i].f4 != -1) {
                anim->f8 = table->entries[i].f4;
            }
            if (table->entries[i].f6 != -1) {
                anim->f9 = table->entries[i].f6;
            }
            if (table->entries[i].f8 != -1) {
                anim->fA = table->entries[i].f8;
            }
            if (table->entries[i].fA != -1) {
                moby->fB6 = table->entries[i].fA;
            }
            if (table->entries[i].fC != -1) {
                moby->fB4 = table->entries[i].fC;
            }
            if (game_is_challenge_mode()) {
                if (table->f140 != -1.0f) {
                    anim->f4 = anim->f4 * table->f140;
                    anim->f0 = anim->f4;
                }
                if (table->f144 != -1.0f) {
                    anim->f8 = anim->f8 * table->f144;
                    anim->f9 = anim->f9 * table->f144;
                    anim->fA = anim->fA * table->f144;
                }
                if (table->f148 != -1.0f) {
                    moby->fB6 = moby->fB6 * table->f148;
                }
                if (table->f14C != -1.0f) {
                    moby->fB4 = moby->fB4 * table->f14C;
                }
            }
            if (moby->oclass == 0x205C) {
                h = class_vtable_get(0x2090, 0, 4);
                if (h != NULL) {
                    (*h)(self, D_003AA270);
                }
            }
            break;
        }
    }
}
