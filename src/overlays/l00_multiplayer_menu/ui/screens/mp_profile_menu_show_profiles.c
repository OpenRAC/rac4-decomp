/* cflags: -mvu0-use-vf0-vf16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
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
    s32 gui_id_base;
    u8 pad244[0xA0];
    s32 count;
} ProfileMenu;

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
} MemcardState;

typedef struct {
    s32 value[6];
} Rows;

extern MemcardState memcard_state;
extern Profile mp_profiles[];
extern const Rows mp_profile_menu_row_widget_indices;
extern const Rows mp_profile_menu_row_text_flags;
extern char mp_profile_menu_empty_text[];
extern char mp_profile_menu_name_format[];
extern s32 libc_sprintf(char *, const char *, ...);
extern void mp_profiles_reset_defaults(void);
extern const char *text_get(s32);
extern s32 memcard_screen_get_state_level(void);
extern void mp_widget_set_fitted_text_primary(s32, s32, s32, Widget *, f32);

/* Show the names of the active player profiles in the six rows, and the text for a new profile in the first free one. */
void mp_profile_menu_show_profiles(ProfileMenu *menu)
{
    Rows rows;
    Rows flags;
    char text[0x20];
    s32 i;

    if (memcard_state.state != 2
        || (memcard_state.f1C4 < 3 && memcard_state.f1CC < 0 && memcard_screen_get_state_level() != 1)) {
        mp_profiles_reset_defaults();
    }
    rows = mp_profile_menu_row_widget_indices;
    menu->count = 0;
    flags = mp_profile_menu_row_text_flags;
    for (i = 0; i < 6; i++) {
        if (mp_profiles[i].active == 1) {
            menu->widgets[rows.value[i]]->ops->show(menu->widgets[rows.value[i]], 4, 0);
            libc_sprintf(text, mp_profile_menu_name_format, mp_profiles[i].name);
            mp_widget_set_fitted_text_primary((s32)text, 0, menu->gui_id_base | flags.value[i], menu->widgets[rows.value[i]], 1.0f);
            menu->count++;
        } else {
            menu->widgets[rows.value[i]]->ops->setLabel(menu->widgets[rows.value[i]], mp_profile_menu_empty_text);
            menu->widgets[rows.value[i]]->ops->show(menu->widgets[rows.value[i]], 1, 0);
        }
    }
    if (menu->count < 6) {
        menu->widgets[rows.value[menu->count]]->ops->setText(menu->widgets[rows.value[menu->count]], text_get(0x10C8));
        menu->widgets[rows.value[menu->count]]->ops->show(menu->widgets[rows.value[menu->count]], 4, 0);
    }
}
