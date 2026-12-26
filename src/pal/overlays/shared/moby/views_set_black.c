#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad0[0xC8];
    s32 fC8;
    char padCC[0x3A4];
} CameraView;

extern s32 *hero_count_ptr;
extern CameraView player_camera_views[];
extern f32 view_black_fade;

/* Clears the word at +0xC8 of each entry and sets its scale to 1.0, for the *`hero_count_ptr` entries. */
void views_set_black(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        player_camera_views[i].fC8 = 0;
        (&view_black_fade)[i] = 1.0f;
    }
}
