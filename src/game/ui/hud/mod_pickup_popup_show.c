#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_00547B08(const char *, s32, s32), func_00496C90(s32, const char *);
extern char D_00220EC8[], D_00355220[];
extern s32 D_0022206C;
/* Shows a popup naming a mod that was picked up, then passes the first popup's slot and text to
   func_00496C90. */
void mod_pickup_popup_show(s16 name_text_id, s32 popup_slot, s32 duration)
{
    char message[128];
    const char *format;
    if (duration > 0 && name_text_id > 0 && popup_slot >= 0) {
        const char *heading;
        format = D_00220EC8;
        heading = text_get(0x2558);
        libc_sprintf(message, format, heading, text_get(name_text_id));
        func_00547B08(message, popup_slot, duration);
    }
    func_00496C90(D_0022206C, D_00355220);
}
