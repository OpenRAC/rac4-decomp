#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    u8 f20;
} Type1;

extern void func_L00_005F15B8(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *);

/* Update a non-final object, conditionally start effect 2, and queue it. */
s32 func_L01_004C45A0(Type1 *object) {
    if (object->f20 == 2) {
        return 0;
    }
    if (moby_handle_hit(object) != 0) {
        sound_play_moby(2, 0, object);
    }
    func_L01_00593D50(object, 32.0f, -1.0f, 0.0f);
    func_L00_005F15B8(object);
    return 0;
}
