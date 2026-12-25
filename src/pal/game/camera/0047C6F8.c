/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct { u8 pad[0x14]; s32 count; } State;
/* Camera slot layout shared with `camera_update_view_matrix`. */
typedef struct { vu0_q inverse[3]; vu0_q pos; } CameraView;
typedef struct { u8 pad[0x3C0]; CameraView view; u8 rest[0x70]; } Camera;
typedef struct { u8 pad[0x2EFC]; u8 *view; } Player;
extern State D_001721E0;
extern Camera cameras[];
extern s32 is_online_game, D_0021EE58;
extern Player *local_hero_get(s32);
extern int func_004545C0(vu0_q *, u8 *, f32, f32 *);
extern int func_004544C8(vu0_q *, f32);

/* Tests a sphere against every player's camera view (only the main camera in the single-player
   case) and returns the highest result, or -1 when none sees it. The output gets a squared
   distance. */
int func_0047C6F8(vu0_q position, f32 radius, f32 *distance_squared_out)
{
    vu0_q temp[1];
    vu0_q point = position;
    f32 distance;
    int i, best_result, result;
    f32 nearest;
    if (is_online_game || D_0021EE58) {
        best_result = -1;
        nearest = 1024.0f;
        for (i = 0; i < D_001721E0.count; i++) {
            Player *p = local_hero_get(i);
            if (p && p->view) {
                result = func_004545C0(&point, p->view + 0x3C0, radius, &distance);
                if (result != -1) {
                    if (result > best_result) best_result = result;
                    if (distance < nearest) nearest = distance;
                }
            }
        }
        if (distance_squared_out) *distance_squared_out = nearest * nearest;
        return best_result;
    }
    result = func_004544C8(&point, radius);
    nearest = 1048576.0f;
    if (result != -1) {
        vu0_q d = vu0_sub_xyz(point, (&cameras[0].view)->pos);
        temp[0] = vu0_dot_xyz(d, d);
        if (vec_x(temp[0]) < nearest) nearest = vec_x(temp[0]);
    }
    if (distance_squared_out) *distance_squared_out = nearest;
    return result;
}
