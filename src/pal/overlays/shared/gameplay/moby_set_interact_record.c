#include "common.h"
#include "names/pal/levels.h"
extern u8 *moby_get_interact_record(const u8 *);
extern void *func_L00_005EDEE8(void *);
extern s32 moby_enable_interaction(void *);
extern s32 moby_disable_interaction(const u8 *);
/* PAL callers supply a flag and an optional pointer that this implementation ignores. */
void moby_set_interact_record(void *object, s32 mode, s32 enable, s32 unusedFlag, void *unusedData)
{
    u8 *record=moby_get_interact_record(object);
    void *value=func_L00_005EDEE8(object);
    if(record){
        *(s16 *)(record+8)=mode;
        *(void **)record=value;
        if(enable)moby_enable_interaction(object);
        else moby_disable_interaction(object);
    }
}
