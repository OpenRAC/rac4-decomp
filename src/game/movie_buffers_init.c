#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void mem_clear_even_range(s32, s32);
s32 movie_second_region_address = 0;
s32 movie_second_region_size = 0;
s32 movie_third_region_address = 0;
s32 movie_third_region_size = 0;
s32 movie_first_region_address = 0;
s32 movie_first_region_size = 0;
s32 movie_third_region_used = 0;
s32 movie_second_region_used = 0;
s32 movie_first_region_used = 0;

/* Stores three address and size pairs, clears a related set of counters and calls `mem_clear_even_range`
   on each pair. */
void movie_buffers_init(s32 first_address, s32 first_size, s32 second_address, s32 second_size, s32 third_address, s32 third_size) {
    movie_second_region_address = second_address;
    movie_second_region_size = second_size;
    movie_third_region_address = third_address;
    movie_third_region_size = third_size;
    movie_first_region_address = first_address;
    movie_first_region_size = first_size;
    movie_third_region_used = 0;
    movie_second_region_used = 0;
    movie_first_region_used = 0;
    mem_clear_even_range(first_address, first_size);
    mem_clear_even_range(movie_second_region_address, movie_second_region_size);
    mem_clear_even_range(movie_third_region_address, movie_third_region_size);
}
