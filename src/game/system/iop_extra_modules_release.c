#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* Release the pending state and clear its request flags. */
extern u8 iop_extra_modules_loaded;
extern s32 D_0021DD44;
extern char iop_multiplayer_module_lists[], str_unloading_multiplayer_modules[];
extern void sound_streaming_stop(void);
extern void iop_module_lists_release(void *, s32, void *);
/* When the second module list is loaded, finishes and resets it and clears the loaded flag. */
void iop_extra_modules_release(void)
{
    if (iop_extra_modules_loaded) {
        sound_streaming_stop();
        iop_module_lists_release(iop_multiplayer_module_lists, 1, str_unloading_multiplayer_modules);
        D_0021DD44 = 0;
        iop_extra_modules_loaded = 0;
    }
}
