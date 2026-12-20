#include "pal/l41_tower_slots.h"
#include "object_record_lookup.h"

typedef struct {
    u8 pad0[4];
    s32 (*accept)(u8 *entry);
} ActionHook;

typedef struct {
    u8 pad0[0xAC];
    u8 *state;
} TowerObject;

extern s8 *D_0021E078__pal;
extern u8 *D_002214F4;

static ActionHook *D_L41_00220FF4 = 0;

/* Check the selected group for each active slot. Missing entries and
 * inactive objects do not veto the action. */
s32 func_L41_003E3898(TowerObject *object)
{
    u8 *state = object->state;
    s32 accepted = 1;
    s32 count;
    s32 i;

    if (D_0036D600.indices == 0) {
        return 1;
    }
    if (D_L41_00220FF4 == 0) {
        D_L41_00220FF4 = func_0046D428(0x1C2F, 0, 8);
    }
    if (D_L41_00220FF4 && D_L41_00220FF4->accept) {
        count = D_0021E078__pal[0x36];
        if (count <= 0) {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            TowerSlots *base = &D_0036D600;
            s32 index = -1;
            u8 *entry;

            switch (*state) {
            case 0:
                index = base->indices->slots[i];
                break;
            case 1: {
                s32 *row = base->indices->slots + 2;
                index = row[i];
                break;
            }
            case 2: {
                s32 *row = base->indices->slots + 4;
                index = row[i];
                break;
            }
            case 3: {
                s32 *row = base->indices->slots + 6;
                index = row[i];
                break;
            }
            }
            if (index == -1) {
                continue;
            }
            entry = (u8 *)(((u32)index << 8) + (u32)D_002214F4);
            /* The game reads the status before guarding the callback argument. */
            if (entry[0x20] == 0xFE) {
                continue;
            }
            if (entry[0x20] == 0xFD) {
                continue;
            }
            if (entry && !D_L41_00220FF4->accept(entry)) {
                accepted = 0;
                break;
            }
        }
    }
    return accepted;
}
