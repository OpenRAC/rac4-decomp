#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"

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
} Anim;

typedef struct {
    s16 oclass;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
} Entry;

typedef struct {
    Entry entries[20];
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
} Table;

extern Moby *D_L01_00222E34;
extern u8 D_003AA270[];
extern void *func_00476690(void *object);
extern s32 func_0045CB50(void);
extern void func_L00_006969F0(void *moby);

/* For each moby whose class has an entry in the 20-entry table at self+0xAC, apply the entry's non -1 overrides to its func_00476690 record and to 0xB6/0xB4, scale them by the table floats when func_0045CB50() is nonzero, and call the 0x2090 handler for class 0x205C. */
void func_L01_0049BCF8(u8 *self)
{
    Moby *moby;
    Table *table = *(Table **)(self + 0xAC);
    Anim *anim;
    Handler *h;
    s32 i;

    for (moby = D_L01_00222E34; moby != NULL; moby = moby->next) {
        anim = func_00476690(moby);
        if (anim == NULL) {
            continue;
        }
        for (i = 0; i < 20; i++) {
            if (table->entries[i].oclass == -1 || table->entries[i].oclass != moby->oclass) {
                continue;
            }
            if (table->entries[i].f2 != -1) {
                anim->f0 = anim->f4 = table->entries[i].f2;
                func_L00_006969F0(moby);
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
            if (func_0045CB50()) {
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
