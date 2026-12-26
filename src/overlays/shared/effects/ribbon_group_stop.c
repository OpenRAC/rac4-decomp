#include "common.h"
#include "names/levels.h"

/* Sets the word at +0xAC of the set and, when asked, the stop byte of every member. */
void ribbon_group_stop(void *context, u8 *set, s32 stop_members)
{
    s32 index;

    *(s32 *)(set + 0xAC) = 1;
    if (stop_members != 0) {
        for (index = 0; index < *(s32 *)(set + 0xA4); index++) {
            u8 *member = ((u8 **)(set + 0x10))[index];
            member[0xB] = 1;
        }
    }
}
