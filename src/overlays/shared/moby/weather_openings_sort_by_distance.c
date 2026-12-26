#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 weather_opening_indices[];
extern f32 weather_opening_distances[];
extern u8 weather_opening_sides[];

/* sorts the key/id/byte triples in [lo, hi) by key, descending, with an explicit stack */
void weather_openings_sort_by_distance(s32 lo, s32 hi) {
    s32 stklo[32];
    s32 stkhi[32];
    s32 depth;
    s32 i;
    s32 j;
    f32 pivot;

    depth = 0;
    while (lo < hi) {
        pivot = weather_opening_distances[lo];
        i = lo + 1;
        j = hi;
        while (i < j) {
            f32 k = weather_opening_distances[i];
            if (k <= pivot) {
                i++;
            } else {
                j--;
                { s32 t = weather_opening_indices[i]; weather_opening_indices[i] = weather_opening_indices[j]; weather_opening_indices[j] = t; }
                weather_opening_distances[i] = weather_opening_distances[j];
                weather_opening_distances[j] = k;
                { u8 b = weather_opening_sides[i]; weather_opening_sides[i] = weather_opening_sides[j]; weather_opening_sides[j] = b; }
            }
        }
        i--;
        { s32 t = weather_opening_indices[lo]; weather_opening_indices[lo] = weather_opening_indices[i]; weather_opening_indices[i] = t; }
        { f32 k = weather_opening_distances[lo]; weather_opening_distances[lo] = weather_opening_distances[i]; weather_opening_distances[i] = k; }
        { u8 b = weather_opening_sides[lo]; weather_opening_sides[lo] = weather_opening_sides[i]; weather_opening_sides[i] = b; }
        if (lo < i) {
            if (depth == 32) {
                weather_openings_sort_by_distance(lo, i);
            } else {
                stklo[depth] = lo;
                stkhi[depth] = i;
                depth++;
            }
        }
        if (j < hi) {
            lo = j;
        } else {
            if (depth == 0) {
                return;
            }
            depth--;
            lo = stklo[depth];
            hi = stkhi[depth];
        }
    }
}
