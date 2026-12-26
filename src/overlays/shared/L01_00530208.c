#include "common.h"
#include "names/level_01.h"

/* Data block at 0x23F600: two object pointers at +0x1F0 and +0x1F4. */
typedef struct {
    u8 pad[0x1F0];
    u8 *first_extra_moby;
    u8 *second_extra_moby;
} ScriptedSceneState;

extern ScriptedSceneState scripted_scene;
extern void func_005A8630(u8 *object, s32 flag);

/* Set the 0x1003 flag on two objects and notify func_005A8630 about each. */
void func_L01_00530208(void) {
    u8 *b = scripted_scene.second_extra_moby;
    u8 *a = scripted_scene.first_extra_moby;
    *(u16 *)(a + 0x74) = 0x1003;
    *(u16 *)(b + 0x74) = 0x1003;
    func_005A8630(a, 1);
    func_005A8630(b, 1);
}
