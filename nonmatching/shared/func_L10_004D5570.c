/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
/* SIZE ours 528 / disc 488. The nearest-object search uses different list termination control flow and fewer VU0 spills.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L10_004D5570 nonmatching/shared/func_L10_004D5570.c --diff
 */
#include "vu0.h"

extern s32 *D_002943C0[];
extern s16 *D_00288D20[];
extern u8 *D_00222914[];
extern s32 D_00222960;

u8 *func_L10_004D5570(u8 *object, f32 best_distance)
{
    u8 *p = *(u8 **)(object + 0xAC);
    f32 progress = *(f32 *)(p + 0x43C);
    s32 segment = (s32)progress;
    f32 fraction = progress - segment;
    s32 segment_count = *D_002943C0[*(s32 *)(p + 0x3FC)];
    s16 *entry = D_00288D20[object[0x21]];
    u8 *best = NULL;

    for (;;) {
        u8 list = object[0x21];
        u8 *other;
        u8 *other_p;
        f32 distance;
        f32 other_progress;
        s32 other_segment, direction;
        vu0_q delta, origin;

        if (list == 0xFF || D_00222960 < list || entry == NULL) {
            break;
        }
        if (entry != D_00288D20[list] && entry[-1] < 0) {
            break;
        }
        other = D_00222914[0] + (*entry++ & 0x7FFF) * 0x100;
        if (other == NULL) {
            break;
        }
        if (other[0x20] == 0xFE || other[0x20] == 0xFD ||
            *(s16 *)(other + 0xBC) != 0x209A || other[0x69] == 0 || other == object) {
            continue;
        }
        delta = *(vu0_q *)(object + 0x10);
        origin = *(vu0_q *)(other + 0x10);
        __asm__("vsub.xyz %0, %0, %1\n\tvmul.xyzw %0, %0, %0\n\tvaddy.x %0, %0, %0y"
                : "+&j"(delta) : "j"(origin));
        distance = vec_x(delta);
        if (!(distance < best_distance)) {
            continue;
        }
        other_p = *(u8 **)(other + 0xAC);
        direction = *(s32 *)(p + 0x444);
        if (*(s32 *)(other_p + 0x444) != direction) {
            continue;
        }
        other_progress = *(f32 *)(other_p + 0x43C);
        other_segment = (s32)other_progress;
        if (other_segment == segment) {
            f32 other_fraction = other_progress - other_segment;
            if (!(direction >= 2 ? other_fraction < fraction : fraction < other_fraction)) {
                continue;
            }
        } else {
            s32 forward = other_segment - segment;
            s32 reverse = segment - other_segment;
            if (segment < other_segment) {
                reverse += segment_count;
            } else {
                forward += segment_count;
            }
            if (!(direction == 1 ? reverse < forward : forward < reverse)) {
                continue;
            }
        }
        best_distance = distance;
        best = other;
    }
    return best;
}
