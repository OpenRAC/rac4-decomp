#include "ui_object.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"

typedef struct State {
    s32 flags;
    u8 pad4[0x6C];
    char text[0x68];
    f32 timer;
    u8 padDC[0x10];
} State;

extern State hud_popups[];
extern char D_003D1518[];

extern s32 func_00506BB8(void);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 func_005062D0(s32, const char *);
extern s32 func_00506000(s32, s32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00505A50(s32, u32);

void func_004A5EE0(s32 id, const char *text, s32 ticks) {
    s32 saved = func_00506BB8();
    s32 secs;
    s32 mins;

    func_00506B70(id);
    secs = ticks / 50;
    mins = secs / 60;
    hud_popups[id].flags |= 4;
    hud_popups[id].timer = 2.0f;
    libc_sprintf(hud_popups[id].text, D_003D1518, mins, secs - mins * 60, (ticks - secs * 50) * 2);
    func_005062D0(0xE0007, text);
    func_00506000(0xE0007, 1);
    func_005063C0(0xE0007, 0x80D0D0D0);
    func_00505A50(0xE0007, 0x40000000);
    func_00506000(0xE0008, 1);
    func_005063C0(0xE0008, 0x8020F0F0);
    func_00505A50(0xE0008, 0x40000000);
    func_00506B70(saved);
}
