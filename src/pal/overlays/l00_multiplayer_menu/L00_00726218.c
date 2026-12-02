#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct TextEntry TextEntry;
typedef struct {
    u8 pad0[0xF4];
    const char *(*get_text)(TextEntry *);
} TextEntryMethods;

struct TextEntry {
    u8 pad0[4];
    s32 mode;
    u8 pad8[0x50];
    const TextEntryMethods *methods;
};

typedef struct {
    u8 pad0[0xB8];
    TextEntry *entry;
    u8 padBC[0x1A8];
    u8 pending;
    u8 pad265[7];
    s32 id;
} ActionScreen;

extern char D_00220F38[];
extern s32 func_L00_00726398(u8 *screen);
extern void func_L00_00726440(u8 *screen);
extern s32 func_L00_0071F3B8(PalMultiplayerMenu *menu, s32 action);
extern char *func_0011AFC8(char *destination, const char *source, u32 length);
extern u32 func_0011AB04(const char *string);
extern s32 func_L00_0071D9E8(struct Context *, const char *, char *, s32, s32, s32, s32, s32, u8);
extern s32 func_L00_0076D7B8(u8 *profile, s32 id);
extern s32 func_L00_0076D5E8(u8 *profile, s32 id, char *name);
extern s32 func_L00_0076D408(u8 *profile, char *name);

s32 func_L00_00726218(ActionScreen *screen, s32 action)
{
    u8 *profile = *(u8 **)((u8 *)D_002234A4 + 0x3C);
    TextEntry *entry;
    struct Context *context;
    const char *prompt;
    char name[200];

    if (func_L00_00726398((u8 *)screen)) {
        return 1;
    }
    func_L00_00726440((u8 *)screen);
    if (func_L00_0071F3B8((PalMultiplayerMenu *)screen, action)) {
        return 1;
    }
    if (!profile[0x30] || screen->pending || action != 6) {
        return 0;
    }

    entry = screen->entry;
    if (entry->mode != 3) {
        func_0011AFC8(name, entry->methods->get_text(entry), sizeof(name));
        name[sizeof(name) - 1] = 0;
        if (screen->id < 0) {
            name[0] = 0;
        }
    } else {
        name[0] = 0;
    }

    context = D_00220DD4;
    prompt = D_00220F38;
    if (func_L00_0071D9E8(context, prompt, name, 0, sizeof(name), 0, 0, 0, 1) != 2) {
        if (func_0011AB04(name) == 0) {
            func_L00_0076D7B8(profile, screen->id);
        } else if (screen->id > 0) {
            func_L00_0076D5E8(profile, screen->id, name);
        } else {
            func_L00_0076D408(profile, name);
        }
    }

    screen->pending = 1;
    return 1;
}
