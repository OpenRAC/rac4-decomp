#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 *(*get_record)(u8 *);
    void *unk4;
    void (*fn8)(u8 *, u8 *, u8 *);
    void (*fnC)(u8 *, u8 *, u8 *);
} SpawnClassTable;

extern s32 text_id_remap(s32);
extern SpawnClassTable *class_vtable_get(s32, s32, s32);
extern u8 *moby_pvar_header_word0c(u8 *);
extern u8 *moby_get_motion_vars(u8 *);
extern u8 *moby_get_reaction_vars(u8 *);
extern void spawn_link_assign(u8 *, u8 *, u8 *, u8 *);

/* Sets up a newly spawned or adopted member: copies the spawn slot's and wave's settings into
   its spawn record and private data, runs its class's setup callbacks and links it to the
   encounter. */
void encounter_member_setup(u8 *moby, s32 activate, u8 *slot, u8 *wave, u8 *encounter) {
    SpawnClassTable *table;
    u8 *record;

    if (moby == 0) {
        return;
    }
    table = class_vtable_get(text_id_remap(*(s16 *)(moby + 0xBC)), 0xE, 0x1C);
    record = table->get_record(moby);
    if (record != 0) {
        if (wave != 0) {
            *(u16 *)(record + 0x4E) = *(u16 *)(wave + 0x1B8);
        }
        if (record[0x20] == 0) {
            if (slot != 0) {
                s32 i = 0;
                u8 *dst = record + 0x44;
                u8 *src = slot + 0x1D;
                for (; i < 6; i++) {
                    dst[i] = src[i];
                }
                *(s32 *)(record + 0x30) = *(s32 *)(slot + 0x10);
                *(s32 *)(record + 0x24) = *(s32 *)(slot + 0xC);
                *(s32 *)(record + 0x34) = *(s32 *)(slot + 0x14);
            }
            {
                u8 *v1 = moby_pvar_header_word0c(moby);
                if (v1 != 0) {
                    *(f32 *)(v1 + 0x38) = (wave != 0) ? *(f32 *)(wave + 0x194) : 10.0f;
                }
            }
            if (wave != 0) {
                *(s32 *)(record + 0x28) = *(s32 *)(wave + 0x18C);
                *(s32 *)(record + 0x2C) = *(s32 *)(wave + 0x190);
            } else {
                *(s32 *)(record + 0x28) = -1;
                *(s32 *)(record + 0x2C) = -1;
            }
            {
                u8 *v2 = moby_get_motion_vars(moby);
                if (v2 != 0) {
                    if (wave != 0) {
                        *(s32 *)(v2 + 0x48) = *(s32 *)(wave + 0x1A4);
                    } else {
                        *(s32 *)(v2 + 0x48) = -1;
                    }
                }
            }
        }
    }
    if (record != 0) {
        record[0x4C] = 1;
    }
    if (table != 0 && table->fn8 != 0) {
        table->fn8(moby, wave, slot);
    }
    if (activate != 0 && table != 0 && table->fnC != 0) {
        table->fnC(moby, wave, slot);
    }
    if (*(f32 *)(encounter + 0x400) > 0.0f) {
        u8 *v = moby_get_reaction_vars(moby);
        if (v != 0) {
            *(f32 *)(v + 0x28) = *(f32 *)(encounter + 0x400);
        }
    }
    spawn_link_assign(moby, encounter, wave, slot);
}
