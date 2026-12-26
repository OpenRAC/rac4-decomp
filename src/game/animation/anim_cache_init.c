#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    short start, joint_capacity;
    unsigned char in_use, next;
    char pad[2];
} AnimCacheBlock;
extern AnimCacheBlock anim_cache_blocks[];
extern int anim_cache_free_list_head, anim_cache_used_list_head;
/* Resets the cache of packed poses to one free block covering it all and chains the spare
   records. */
void anim_cache_init(void)
{
    int i;
    anim_cache_blocks[0].joint_capacity = 512;
    anim_cache_blocks[0].next = 255;
    anim_cache_free_list_head = 1;
    anim_cache_used_list_head = 0;
    anim_cache_blocks[0].in_use = 0;
    anim_cache_blocks[0].start = 0;
    for (i = 1; i < 31; i++) {
        anim_cache_blocks[i].next = i + 1;
    }
    anim_cache_blocks[i].next = 255;
}
