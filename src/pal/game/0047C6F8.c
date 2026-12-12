/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
typedef struct { u8 pad[0x14]; s32 count; } State;
/* Camera slot layout shared with func_0043D988. */
typedef struct { vu0_q inverse[3]; vu0_q pos; } CameraView;
typedef struct { u8 pad[0x3C0]; CameraView view; u8 rest[0x70]; } Camera;
typedef struct { u8 pad[0x2EFC]; u8 *view; } Player;
extern State D_001721E0;
extern Camera D_00229D80[];
extern s32 D_0021EE54, D_0021EE58;
extern Player *func_00510BE8(s32);
extern int func_004545C0(vu0_q *, u8 *, f32, f32 *);
extern int func_004544C8(vu0_q *, f32);

int func_0047C6F8(vu0_q pos, f32 radius, f32 *out)
{
    vu0_q temp[1];
    vu0_q point = pos;
    f32 dist;
    int i, best, result;
    f32 min;
    if (D_0021EE54 || D_0021EE58) {
        best = -1;
        min = 1024.0f;
        for (i = 0; i < D_001721E0.count; i++) {
            Player *p = func_00510BE8(i);
            if (p && p->view) {
                result = func_004545C0(&point, p->view + 0x3C0, radius, &dist);
                if (result != -1) {
                    if (result > best) best = result;
                    if (dist < min) min = dist;
                }
            }
        }
        if (out) *out = min * min;
        return best;
    }
    result = func_004544C8(&point, radius);
    min = 1048576.0f;
    if (result != -1) {
        vu0_q d = vu0_sub_xyz(point, (&D_00229D80[0].view)->pos);
        temp[0] = vu0_dot_xyz(d, d);
        if (vec_x(temp[0]) < min) min = vec_x(temp[0]);
    }
    if (out) *out = min;
    return result;
}
