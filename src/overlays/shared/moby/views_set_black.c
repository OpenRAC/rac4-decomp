#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xC8];
    s32 fC8;
    u8 padCC[0x470 - 0xCC];
} CameraView;

extern s32 *hero_count_ptr;
extern char view_black_fade;
extern u8 player_camera_views[];

// For each of *`hero_count_ptr` entries, clear a record field and set its scale to 1.
void views_set_black(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        ((CameraView *)player_camera_views)[i].fC8 = 0;
        ((f32 *)&view_black_fade)[i] = 1.0f;
    }
}
