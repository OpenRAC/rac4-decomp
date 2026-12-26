#include "common.h"
#include "names/game.h"

/* Returns the address of entry index of a counted word list, or 0 when index is past the count. */
s32 gui_id_list_at(s32 *list,s32 index) {
    if(index<*list) return (s32)&list[index+1];
    return 0;
}
