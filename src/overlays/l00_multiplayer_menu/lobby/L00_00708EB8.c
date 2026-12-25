#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*DialogPredicate)(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern void *mp_session;
extern struct Context *mp_menu_manager;

u8 D_002209E8 = 1;

extern s32 func_L00_00765498(void *data, char *name, char *detail, void *argument, s32 option);
extern const char *text_get(s32 id);

/* Report a failed menu request when dialogs are enabled. */
s32 func_L00_00708EB8(char *name, char *detail, void *argument, s32 option)
{
    struct Context *context = mp_menu_manager;
    s32 result = func_L00_00765498(*(void **)((u8 *)mp_session + 0x34), name, detail, argument, option);
    if (!result && D_002209E8) {
        const char *label = text_get(0x12D3);
        mp_menu_show_message_box(context, (s32)label, (s32)text_get(0x12D0), 4, 0, 0, 0.6f, 0);
    }
    return result;
}
