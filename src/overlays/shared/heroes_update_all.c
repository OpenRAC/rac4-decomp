#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 hero_list[];

// Invoke the +0xC callback of every active entry's +0x14 object.
void heroes_update_all(void) {
    s32 i = 0;
    if (*hero_count_ptr > 0) {
        u8 *entry = hero_list;
        do {
            u8 *handler = *(u8 **)(entry + 0x14);
            ((void (*)(void *))( *(s32 *)(handler + 0xC) ))(entry);
            i++;
            entry += 0x31F0;
        } while (i < *hero_count_ptr);
    }
}
