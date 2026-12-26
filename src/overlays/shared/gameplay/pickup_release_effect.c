#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void pickup_effect_release(void *object);
extern s32 pickup_gives_weapon(void *);
extern s32 pickup_is_variable_weapon(void *);
extern s32 func_L41_004114C8(void *);

// Releases the object held at +0xE8 of the owner's state block.
void pickup_release_effect(void *arg0) {
    char *s = *(char **)((char *)arg0 + 0xAC);
    char *obj;

    if (*(void **)(s + 0xE8) != 0) {
        if (pickup_gives_weapon(arg0) || func_L41_004114C8(arg0) || pickup_is_variable_weapon(arg0)) {
            func_L00_005DD4A0(*(void **)(s + 0xE8));
        } else {
            obj = *(char **)(s + 0xE8);
            if (*(s16 *)(obj + 0xBC) == 0x1AF3) {
                pickup_effect_release(obj);
            }
        }
        *(void **)(s + 0xE8) = 0;
    }
}
