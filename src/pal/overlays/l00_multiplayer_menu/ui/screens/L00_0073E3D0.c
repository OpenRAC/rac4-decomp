#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_search_screen.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"

typedef struct Type2 Type2;

typedef struct {
    u8 pad00[0x2C];
    void (*f2C)(Type2 *, f32, f32);
} Type2Methods;

struct Type2 {
    u8 pad00[0x58];
    Type2Methods *f58;
    u8 pad5C[0x204];
    f32 f260;
    f32 f264;
};

typedef struct {
    u8 pad00[0x48];
    s32 f48;
} Type3;

extern const char D_L00_002211B8[];
extern u32 libc_strlen(const char *);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern Type3 *func_L00_0077BE90(void *, const char *);
extern void func_L00_00739E80(void *, s32, const char *);

/* Asks the player to type a name, looks the player up and selects them; shows a popup when no
   player of that name is found. */
void func_L00_0073E3D0(SearchScreen *screen)
{
    f32 reset = -1.0f;
    Type2 *input;
    s32 result;
    struct Context *context;
    char name[16];
    char message[80];

    screen->f58->f140(screen);
    name[0] = 0;
    input = *(Type2 **)((u8 *)mp_menu_manager + 0x100);
    if (screen->fE64 != reset)
        input->f58->f2C(input, screen->fE64, screen->fE68);

    context = mp_menu_manager;
    result = func_L00_0071D9E8(context, D_L00_002211B8, name, 0, 15, 0, 0, func_L00_0071DD50, 1);
    input->f264 = reset;
    input->f260 = reset;

    if (result != 2 && libc_strlen(name) != 0) {
        Type3 *match = func_L00_0077BE90(*(void **)((u8 *)D_002234A4 + 0x5C), name);
        if (match != NULL && match->f48 >= 0) {
            func_L00_00739E80(screen, match->f48, name);
        } else {
            libc_sprintf((s8 *)message, (s8 *)func_0045E850(0x1175), name);
            func_L00_0071D890(mp_menu_manager, (s32)D_L00_002211B8, (s32)message, 4, func_L00_0071DD50, 0, 0.6f, 0);
        }
    }
}
