#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 position;
    u8 f10[0x380];
    u8 f390[0xA8];
    f32 f438;
    u8 f43C[0x34];
} ViewCamera;

typedef struct {
    u8 f0[0x2EFC];
    ViewCamera *view_camera;
    u8 f2F00[0x2F0];
} Hero;

extern u8 func_L00_005B5030(void *arg0);
extern s32 segment_test_cone(u128 arg0, u128 arg1, f32 arg2, f32 arg3, u128 arg4, void *arg5);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 current_view;
extern s32 *hero_count_ptr;
extern ViewCamera cameras_short[];
extern u128 camera_position_short[];
extern s32 D_242140[];
extern Hero hero_list_short[];

/* Tests a line against the view cone of the current view, of the first camera, or of each hero's
   camera in split screen, and returns the first result other than -1 (-1 when it passes all of
   them by). */
s32 camera_test_segment_in_view(s32 unused_context, u128 from, u128 to, f32 arg3, f32 radius) {
    s32 i;
    s32 rv;
    Hero *ptr;
    ViewCamera *p;

    if (func_L00_005B5030(D_242140)) {
        return segment_test_cone(from, to, radius, cameras_short[current_view].f438, camera_position_short[0], &camera_position_short[2]);
    }
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0) {
        return segment_test_cone(from, to, radius, cameras_short[0].f438, cameras_short[0].position, cameras_short[0].f390);
    }
    ptr = hero_list_short;
    for (i = 0; i < *hero_count_ptr; i++, ptr = &hero_list_short[i]) {
        p = ptr->view_camera;
        rv = segment_test_cone(from, to, radius, p->f438, p->position, p->f390);
        if (rv != -1) {
            return rv;
        }
    }
    return -1;
}
