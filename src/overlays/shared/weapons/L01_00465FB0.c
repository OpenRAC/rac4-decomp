#include "common.h"

typedef struct SceneObject {
    u8 opaque[0xAC];
    u8 *state;
} SceneObject;
extern void func_L01_00465EF0(SceneObject *object, s32 index);

/* Removes entry index from the weapon's target list and lowers the count at vars+4. */
void func_L01_00465FB0(SceneObject *moby, s32 index)
{
    u8 *vars = moby->state;
    func_L01_00465EF0(moby, index);
    --vars[4];
}
