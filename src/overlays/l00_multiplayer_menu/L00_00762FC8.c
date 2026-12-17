#include "l00_menu_choices.h"
extern void func_L00_0071B3C8(PalMultiplayerMenu *menu);
extern s32 func_L00_0071B8E8(PalMultiplayerMenu *menu, s32 index, s32 reason);

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    u8 flags[20];
    s32 f274;
    u8 f278;
} Menu;

extern void *func_L00_00764CF0(s32);
extern s32 func_L00_00764D58(s32);

void func_L00_00762FC8(Menu *m) {
    s32 i;
    m->f278 = 0;

    palMenuInitChoices(&m->base, 21);

    m->base.fB0[5]->f58->f20(m->base.fB0[5], 4, 0);
    m->base.fB0[6]->f58->f20(m->base.fB0[6], 4, 0);
    m->base.fB0[7]->f58->f20(m->base.fB0[7], 4, 0);
    m->base.fB0[8]->f58->f20(m->base.fB0[8], 4, 0);
    func_L00_0071B3C8(&m->base);
    palMenuChoiceMethods(m->base.fB0[0])->fE8(m->base.fB0[0], (s32)func_L00_00764CF0(0));
    for (i = 0; i < 8; i++) {
        if (m->flags[func_L00_00764D58(i)])
            palMenuChoiceMethods(m->base.fB0[i + 1])
                ->setColor(m->base.fB0[i + 1], ee_rgb(158, 171, 182) | ee_alpha(112));
        else
            palMenuChoiceMethods(m->base.fB0[i + 1])
                ->setColor(m->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
    }
    m->f274 = 0;
    func_L00_0071B8E8(&m->base, 1, 0);
}
