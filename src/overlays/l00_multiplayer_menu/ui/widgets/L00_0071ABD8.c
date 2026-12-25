/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/widgets/L00_0071EA40.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad00[0x268];
    void *f268;
    u8 pad26C[0xD];
    u8 f279;
} Type1;

struct Context;
extern struct Context *mp_menu_manager;
extern void func_L00_00741750(void *, u8);

/* Sets the text entry screen's keyboard type, takes the menu's keyboard and applies the type to
   it. */
void func_L00_0071ABD8(Type1 *screen, s32 keyboard_type)
{
    screen->f279 = (u8)keyboard_type;
    screen->f268 = *(void **)((u8 *)mp_menu_manager + 0xB4);
    func_L00_00741750(screen->f268, screen->f279);
}
