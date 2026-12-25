/* cflags: -mvu0-use-vf0-vf16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x20];
    void (*show)(Widget *, s32, s32);
    u8 pad24[4];
    void (*setText)(Widget *, const char *);
    u8 pad2C[0xBC];
    void (*setLabel)(Widget *, const char *);
} WidgetOps;

struct Widget {
    u8 pad0[0x58];
    WidgetOps *ops;
};

typedef struct {
    u8 pad0[0xB0];
    Widget *widgets[100];
    s32 f240;
    u8 pad244[0xA0];
    s32 count;
} Menu;

typedef struct {
    u8 pad0[0x1D];
    char name[0xBF];
    u8 active;
    u8 padDD[0x103];
} Profile;

typedef struct {
    u8 pad0[8];
    s32 state;
    u8 padC[0x1B8];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} CardState;

typedef struct {
    s32 value[6];
} Rows;

extern CardState memcard_state;
extern Profile mp_profiles[];
extern const Rows D_004BF518;
extern const Rows D_004BF530;
extern char D_002215D8[];
extern char D_002215E8[];
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_00159C60(void);
extern const char *text_get(s32);
extern s32 func_L00_005D6FC8(void);
extern void func_L00_00764E68(s32, s32, s32, Widget *, f32);

/* Show the names of the active player profiles in the six rows, and the text for a new profile in the first free one. */
void func_L00_00754A40(Menu *menu)
{
    Rows rows;
    Rows flags;
    char text[0x20];
    s32 i;

    if (memcard_state.state != 2
        || (memcard_state.f1C4 < 3 && memcard_state.f1CC < 0 && func_L00_005D6FC8() != 1)) {
        func_00159C60();
    }
    rows = D_004BF518;
    menu->count = 0;
    flags = D_004BF530;
    for (i = 0; i < 6; i++) {
        if (mp_profiles[i].active == 1) {
            menu->widgets[rows.value[i]]->ops->show(menu->widgets[rows.value[i]], 4, 0);
            libc_sprintf(text, D_002215E8, mp_profiles[i].name);
            func_L00_00764E68((s32)text, 0, menu->f240 | flags.value[i], menu->widgets[rows.value[i]], 1.0f);
            menu->count++;
        } else {
            menu->widgets[rows.value[i]]->ops->setLabel(menu->widgets[rows.value[i]], D_002215D8);
            menu->widgets[rows.value[i]]->ops->show(menu->widgets[rows.value[i]], 1, 0);
        }
    }
    if (menu->count < 6) {
        menu->widgets[rows.value[menu->count]]->ops->setText(menu->widgets[rows.value[menu->count]], text_get(0x10C8));
        menu->widgets[rows.value[menu->count]]->ops->show(menu->widgets[rows.value[menu->count]], 4, 0);
    }
}
