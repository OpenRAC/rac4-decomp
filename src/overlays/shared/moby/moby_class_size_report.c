#include "common.h"
#include "names/levels.h"

typedef struct {
    f32 x;
    f32 y;
} P_00425170;

/* Collects the moby classes with data, turns their addresses into sizes in KB and sorts them
   largest first; the report loop at the end is empty. From rac3-decomp's func_L01_00427F18. */
void moby_class_size_report(s32 *classes, s32 class_count, s32 *data_end) {
    P_00425170 sizes[512];
    s32 used_count;
    s32 m;
    s32 i;
    s32 k;
    s32 l;
    s32 j;
    s32 sorted;
    f32 tx;
    f32 ty;
    used_count = 0;
    for (i = 0; i < class_count; i++) {
        if (classes[0] != 0) {
            sizes[used_count].x = classes[1];
            sizes[used_count].y = classes[0];
            used_count++;
        }
        classes += 8;
    }
    for (l = 0; l < used_count - 1; l++) {
        sizes[l].y = (sizes[l + 1].y - sizes[l].y) * 0.0009765625f;
    }
    m = used_count - 1;
    sizes[m].y = (*data_end - sizes[m].y) * 0.0009765625f;
    do {
        sorted = 1;
        for (j = 0; j < used_count - 1; j++) {
            if (sizes[j].y < sizes[j + 1].y) {
                tx = sizes[j].x;
                ty = sizes[j].y;
                sizes[j].x = sizes[j + 1].x;
                sizes[j].y = sizes[j + 1].y;
                sizes[j + 1].x = tx;
                sizes[j + 1].y = ty;
                sorted = 0;
            }
        }
    } while (sorted == 0);
    for (k = 0; k < used_count; k++) {
    }
}
