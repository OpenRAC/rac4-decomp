#include "common.h"

typedef struct {
    u8 pad0[0x54C];
    u8 group;
    u8 pad54D[0xB];
    u8 item;
} SettingsSelection;

typedef struct {
    u8 pad0[0x2F00];
    SettingsSelection *settings;
} HeroSettings;

extern u8 D_0021EE18;
extern s32 D_0021DDCC;
extern u8 D_00171D38[];
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32);
extern void func_00497980(s32);
extern void func_004B5CA0(s32);

static inline SettingsSelection *settings_selection(s32 context)
{
    if (D_0021EE18 != 0) {
        return (SettingsSelection *)D_0021DDCC;
    }
    return ((HeroSettings *)func_00510BE8(context))->settings;
}

/* Toggle the selected setting and refresh its menu label. */
void func_004B7968(void)
{
    s32 context = func_00505B20();
    SettingsSelection *selection;
    u8 *base;
    s32 group;
    s32 item;
    u8 *setting;

    selection = settings_selection(context);

    group = selection->group;
    base = D_00171D38;
    item = selection->item;
    base += 0xB4;
    setting = base + (group * 4 + item);
    if (*setting != 0)
        *setting = 0;
    else
        *setting = 1;
    func_00497980(16);
    func_004B5CA0(context);
}
