#include "l00_menu_choices.h"
extern void func_L00_0071B3C8(PalMultiplayerMenu *menu);
extern s32 func_L00_0071B8E8(PalMultiplayerMenu *menu, s32 index, s32 reason);

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    s32 flags[4];
    s32 f270;
    u8 f274;
} Menu;

extern s32 func_L00_00764DD8(s32);
extern s32 func_L00_0071B768(PalMultiplayerMenu *);

s32 func_L00_00762598(Menu *m) {
    s32 i;
    m->f274 = 0;

    palMenuInitChoices(&m->base, 17);

    func_L00_0071B3C8(&m->base);
    palMenuChoiceMethods(m->base.fB0[0])->fE8(m->base.fB0[0], func_L00_00764DD8(0));
    for (i = 0; i < 4; i++) {
        if (m->flags[i] == -1) {
            m->base.fB0[i + 1]->f58->f20(m->base.fB0[i + 1], 3, 0);
            palMenuChoiceMethods(m->base.fB0[i + 1])
                ->setColor(m->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
        } else if (m->flags[i])
            palMenuChoiceMethods(m->base.fB0[i + 1])
                ->setColor(m->base.fB0[i + 1], ee_rgb(158, 171, 182) | ee_alpha(112));
        else
            palMenuChoiceMethods(m->base.fB0[i + 1])
                ->setColor(m->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
    }
    i = func_L00_0071B8E8(&m->base, func_L00_0071B768(&m->base), 0);
    m->f270 = m->base.f230 - 1;
    return i;
}
