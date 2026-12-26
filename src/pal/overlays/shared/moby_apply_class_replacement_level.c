#include "common.h"
#include "pal/l01_0046DD08.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 pair_index;
    s32 level;
    s32 challenge_id;
} ClassReplacementRule;

typedef struct {
    s32 from_class;
    s32 to_class;
} ClassPair;

typedef struct {
    u8 pad00[0x14];
    s32 (*condition)(void);
} RuleCallback;

typedef struct {
    u8 pad00[0xBC];
    u16 classId;
} SceneObject;

extern s32 text_id_remap_pal(s32 id);
extern s32 challenge_id_get_set_index(s32 id, s32 *value);
extern s32 moby_change_class_level_pal(void *object, s32 to, s32 from);
extern s32 current_level;
extern s32 current_mission;
extern ClassPair moby_class_replacement_pairs[];
extern ClassReplacementRule moby_class_replacement_rules[];
s32 D_0021E8A4 = 0;
s32 coop_campaign_active = 0;

void moby_apply_class_replacement_level(SceneObject *object)
{
    RuleCallback *callback;
    s32 found;
    s32 i;
    s32 t;

    callback = class_vtable_get(0x20A3, 0x10, 0x1C);
    if (callback != NULL && callback->condition != NULL && callback->condition() != 0)
        return;
    if (object->classId == 0x2726 || object->classId == 0x2727)
        return;
    found = 0;
    i = 0;
    text_id_remap_pal((s16)object->classId);
    for (; moby_class_replacement_rules[i].pair_index != -1; i++) {
        ClassReplacementRule *rule = &moby_class_replacement_rules[i];
        if ((s16)object->classId == moby_class_replacement_pairs[rule->pair_index].from_class) {
            t = rule->level;
            if (D_0021E8A4 == 0 && coop_campaign_active == 1 ? current_level - 0x14 == t : current_level == t) {
                if (rule->challenge_id == 0 || challenge_id_get_set_index(rule->challenge_id, NULL) == current_mission) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (found)
        moby_change_class_level_pal(object, moby_class_replacement_pairs[moby_class_replacement_rules[i].pair_index].to_class,
                          moby_class_replacement_pairs[moby_class_replacement_rules[i].pair_index].from_class);
}
