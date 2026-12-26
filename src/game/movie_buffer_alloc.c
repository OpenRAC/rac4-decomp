#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 movie_first_region_address = 0;
s32 movie_first_region_size = 0;
s32 movie_first_region_used = 0;
s32 movie_second_region_address = 0;
s32 movie_second_region_size = 0;
s32 movie_second_region_used = 0;
s32 movie_third_region_address = 0;
s32 movie_third_region_size = 0;
s32 movie_third_region_used = 0;

/* Three-region bump allocator: align the offset, then try each region in turn. */
s32 movie_buffer_alloc(s32 arg0, s32 arg1) {
    s32 mask = -arg1;
    s32 base;
    s32 off;
    u32 end;

    base = movie_first_region_address + movie_first_region_used - 1;
    off = (base + arg1) & mask;
    end = off + arg0;
    if (end < (u32)(movie_first_region_address + movie_first_region_size)) {
        movie_first_region_used = end - movie_first_region_address;
    } else {
        s32 base2;
        u32 end2;
        base2 = movie_second_region_address + movie_second_region_used - 1;
        off = (base2 + arg1) & mask;
        end2 = off + arg0;
        if (end2 < (u32)(movie_second_region_address + movie_second_region_size)) {
            movie_second_region_used = end2 - movie_second_region_address;
        } else {
            s32 base3;
            u32 end3;
            base3 = movie_third_region_address + movie_third_region_used - 1;
            off = (base3 + arg1) & mask;
            end3 = off + arg0;
            if (end3 < (u32)(movie_third_region_address + movie_third_region_size)) {
                movie_third_region_used = end3 - movie_third_region_address;
            }
        }
    }
    return off;
}
