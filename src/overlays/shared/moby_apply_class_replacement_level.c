#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void *class_vtable_get(s32, s32, s32);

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

extern s32 text_id_remap(s32 id);
extern s32 challenge_id_get_set_index(s32 id, s32 *value);
extern s32 moby_change_class_level(void *object, s32 to, s32 from);
extern s32 current_level;
extern s32 current_mission;
extern ClassPair moby_class_replacement_pairs[];
extern ClassReplacementRule moby_class_replacement_rules[];
s32 multiplayer_match_mode = 0;
s32 coop_campaign_active = 0;

/* Unless a mode callback takes over or the object is class 0x2726/0x2727, looks up the object class
 * in the replacement rules for the current level and swaps its class when a rule applies. */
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
    text_id_remap((s16)object->classId);
    for (; moby_class_replacement_rules[i].pair_index != -1; i++) {
        ClassReplacementRule *rule = &moby_class_replacement_rules[i];
        if ((s16)object->classId == moby_class_replacement_pairs[rule->pair_index].from_class) {
            t = rule->level;
            if (multiplayer_match_mode == 0 && coop_campaign_active == 1 ? current_level - 0x14 == t : current_level == t) {
                if (rule->challenge_id == 0 || challenge_id_get_set_index(rule->challenge_id, NULL) == current_mission) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (found)
        moby_change_class_level(object, moby_class_replacement_pairs[moby_class_replacement_rules[i].pair_index].to_class,
                          moby_class_replacement_pairs[moby_class_replacement_rules[i].pair_index].from_class);
}
