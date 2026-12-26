#include "overlay_table_00358FA0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_006A9160(s32);
extern void flagged_tie_classes_set_bit();
extern s32 occlusion_mode;
extern s32 current_view;

typedef struct ActorTableTarget Type2;
typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Type2 *);
} Type3;
struct ActorTableTarget {
    u8 pad0[0x14];
    Type3 *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
};
typedef struct ActorTableMethods {
    s32 f0;
    u8 pad4[0xB8 - 4];
    s32 (*fB8)(s32);
} Type4;
typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x25D4 - 0x2F4];
    s32 f25D4;
    u8 pad25D8[0x2FEA - 0x25D8];
    u8 f2FEA;
} Type5;
/* Looks through all vehicles of class type 1 for one occupied or targeted by the hero numbered
   `current_view`. If one is found it clears `occlusion_mode` and calls `flagged_tie_classes_set_bit`; otherwise
   `occlusion_mode` stays 2. */
void vehicle_disable_occlusion_for_view(void) {
    ActorEntry *p;
    Type5 *hero;
    Type2 *a;
    Type4 *v;
    s32 seat_count;
    s32 found = 0;
    s32 i = 0;

    occlusion_mode = 2;
    if (vehicle_count > 0) {
    p = vehicle_list;
    do {
        v = p->f324;
        if (p == NULL) goto next;
        if (p->f2B0 == 0 || v->f0 != 1) goto next;
        if (v->fB8 != NULL) {
            seat_count = v->fB8(p->f2B0);
        } else {
            seat_count = p->f308;
        }
        if (seat_count > 0) {
            hero = func_006A9160(seat_count - 1);
            if (hero != NULL && hero->f2FEA == current_view) {
                if (hero->f2F0 == 0 || hero->f25D4 == 20) {
                    found = 1;
                    break;
                }
            }
        }
        a = p->f2B8;
        if (a != NULL && a->f266D != 0 && a->f14->f4C(a) == current_view) {
            found = 1;
            break;
        }
        a = p->f2BC;
        if (a != NULL && a->f266D != 0 && a->f14->f4C(a) == current_view) {
            found = 1;
            break;
        }
    next:
        i++;
        p++;
    } while (i < vehicle_count);
    }
    if (found) {
        occlusion_mode = 0;
        flagged_tie_classes_set_bit();
    }
}
