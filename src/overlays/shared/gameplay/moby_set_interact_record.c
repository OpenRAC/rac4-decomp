#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern u8 *func_005A3780(const u8 *);
extern void *moby_get_tint_vars(void *);
extern s32 moby_enable_interaction(void *);
extern s32 moby_disable_interaction(const u8 *);
/* Stores mode and the value of `moby_get_tint_vars` in the object's record, then sets or clears the
   record's active flag according to enable. */
void moby_set_interact_record(void *object,s32 mode,s32 enable)
{
    u8 *record=func_005A3780(object);
    void *value=moby_get_tint_vars(object);
    if(record){
        *(s16 *)(record+8)=mode;
        *(void **)record=value;
        if(enable)moby_enable_interaction(object);
        else moby_disable_interaction(object);
    }
}
