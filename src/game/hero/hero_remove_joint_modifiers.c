#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad00;
    u8 active;
    u8 pad02[0x3E];
    u128 v0;
    u8 pad50[0x10];
    u128 v1;
    u8 pad70[0x20];
    u128 v2;
    u8 padA0[2];
    s16 part_index;
    u8 padA4[8];
    f32 scale;
} JointModifier;

typedef struct {
    u8 pad0[0x820];
    JointModifier joint_modifiers[18];
    u8 pad1480[0x19D6];
    s16 modifiers_removed;
} Hero;

extern void moby_remove_joint_modifier(void *owner, void *entry);
extern void *hero_get_part_moby(void *owner, s32 index);

// Once per object: unlinks every active entry (18 of them) from its owner and resets its vectors and scale.
void hero_remove_joint_modifiers(Hero *obj) {
    s32 i;
    JointModifier *e;

    if (obj->modifiers_removed == 0) {
        e = obj->joint_modifiers;
        for (i = 0; i < 18; i++, e++) {
            if (obj->joint_modifiers[i].active) {
                void *owner = hero_get_part_moby(obj, obj->joint_modifiers[i].part_index);
                if (owner) {
                    moby_remove_joint_modifier(owner, e);
                }
            }
            qzero_r(&obj->joint_modifiers[i].v0);
            qzero_r(&obj->joint_modifiers[i].v1);
            qzero_r(&obj->joint_modifiers[i].v2);
            obj->joint_modifiers[i].scale = 1.0f;
        }
        obj->modifiers_removed = 1;
    }
}
