#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 a[4];
} Q16 __attribute__((aligned(16)));

typedef struct {
    s16 start0;
    s16 len0;
    s16 start1;
    s16 len1;
    s16 start2;
    s16 len2;
    s16 *base;
    u8 pad[0x20];
} Row30;

typedef struct {
    u8 pad[0x10];
    Q16 q;
} Row20;

extern u8 *func_006753F8(void *, void *, s32, Q16 *);
extern u8 *point_light_add_to_shrubs(void *, void *, s32, Q16 *);
extern u8 *point_light_add_to_tfrags(void *, void *, s32, Q16 *);
extern s32 *hero_count_ptr;
extern u8 *tie_instances;
extern u8 *split_view_tie_instances[];
extern Row20 point_lights[];
extern Row30 point_light_state[];

/* Builds the three lists of instances lit by one point light into its 1 KB buffer and copies a
   per-instance halfword from the first buffer into the others. */
void point_light_collect_instances(s32 light_index) {
    Row30 *lists = &point_light_state[light_index];
    Row20 *light = &point_lights[light_index];
    u8 *write_pos = (u8 *)lists->base;
    u8 *buffer_end = write_pos + 0x400;
    s32 i;
    s32 j;
    Q16 *qp = &light->q;
    Q16 tmp = *qp;

    if (write_pos < buffer_end) {
        s16 *s;
        lists->start0 = 0;
        write_pos = func_006753F8(write_pos, buffer_end, light_index, qp);
        lists->len0 = (write_pos - (u8 *)lists->base) >> 1;
        if (*hero_count_ptr >= 2) {
            for (i = 1; i < *hero_count_ptr; i++) {
                u8 *dst = split_view_tie_instances[i];
                s = lists->base + lists->start0;
                for (j = 0; j < lists->len0; j++) {
                    *(u16 *)(dst + *s * 32 + 0x1A) = *(u16 *)(tie_instances + *s * 32 + 0x1A);
                    s++;
                }
            }
        }
        if (write_pos < buffer_end) {
            s32 n;
            lists->start1 = (write_pos - (u8 *)lists->base) >> 1;
            write_pos = point_light_add_to_shrubs(write_pos, buffer_end, light_index, &light->q);
            n = (write_pos - (u8 *)lists->base) >> 1;
            lists->len1 = n - lists->start1;
            if (write_pos < buffer_end) {
                lists->start2 = n;
                write_pos = point_light_add_to_tfrags(write_pos, buffer_end, light_index, &light->q);
                lists->len2 = ((write_pos - (u8 *)lists->base) >> 1) - lists->start2;
            }
        }
    }
}
