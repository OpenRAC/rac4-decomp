#include "common.h"
#include "names/levels.h"

typedef struct SceneObject {
    u8 opaque[0xAC];
    u8 *state;
} SceneObject;
extern void beam_weapon_clear_target_slot(SceneObject *object, s32 index);

/* Removes entry index from the weapon's target list and lowers the count at vars+4. */
void beam_weapon_remove_target(SceneObject *moby, s32 index)
{
    u8 *vars = moby->state;
    beam_weapon_clear_target_slot(moby, index);
    --vars[4];
}
