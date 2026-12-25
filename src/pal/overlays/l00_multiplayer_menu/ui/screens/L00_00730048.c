#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x30];
    void (*select)(PalMenuItem *, s32);
    void (*fade)(PalMenuItem *, s32, f32, f32);
    u8 pad5C[4];
    void (*flag)(PalMenuItem *, s32, s32);
    u8 pad64[0x40];
    void (*setValue)(PalMenuItem *, s32);
    u8 padA8[0x24];
    void (*limit)(PalMenuItem *, s32);
    u8 padD0[0x18];
    void (*setText)(PalMenuItem *, char *);
    u8 padEC[0x40];
    s32 (*bind)(PalMenuItem *, s32, ...);
} Methods;

typedef union {
    PalMultiplayerMenu menu;
    struct { u8 pad00[0xA0]; s32 state; } navigation;
} MenuView;

typedef struct {
    MenuView view;
    u8 pad244[0x1C];
    char name[64];
    u8 saved;
    u8 pad2A1[3];
    s32 values[1];
} Obj;

typedef struct { u8 pad00[0x34]; char *player; } Service;
typedef struct { s32 id; u32 label; } Entry;
typedef struct { PalMenuItem *a, *b, *c, *d, *e, *f, *g, *h, *i, *j; } ItemGroup;
extern u8 D_00220AD0, D_00220AD1, D_L00_00220B10;
typedef struct { Entry pair[2]; } EntryPair;
extern EntryPair D_00221008;

extern void func_L00_0071FC90(s32, s32, u32);
extern s32 func_L00_006A0AF8(s32, u32);
extern s32 func_00506000(s32, s32);
extern char *libc_strcpy(char *, const char *);
extern u32 libc_strlen(const char *);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern void func_L00_007334F0(Obj *, s32 *);
extern void create_game_menu_set_mode_options(Obj *);
extern void create_game_menu_apply_map(Obj *);
extern void func_L00_00731698(void *);
extern void *func_L00_0070DF20(void *);
extern void *func_L00_0070DEB0(void *);

static inline Methods *methods(PalMenuItem *item)
{
    return (Methods *)item->f58;
}

static inline void mode(PalMenuItem *item, s32 value)
{
    item->f58->f20(item, value, 0);
}

/* Set up the multiplayer options screen and fill the game name. */
void func_L00_00730048(Obj *p)
{
    PalMultiplayerMenu *menu = &p->view.menu;
    u32 i;
    s32 j;

    func_L00_0071FC90((s32)menu, 0x2D, 0xFFFFFFFF);
    func_L00_0071F230(menu);
    {
        EntryPair copy = D_00221008;
        for (i = 0; i < 2; i++)
            func_L00_006A0AF8(menu->f240 | copy.pair[i].id, copy.pair[i].label);
    }
    func_L00_0071F750(menu, 0x22, 0);
    mode(menu->fB0[35], 4);
    mode(menu->fB0[36], 4);
    mode(menu->fB0[37], 4);
    mode(menu->fB0[38], 2);
    mode(menu->fB0[39], 2);
    mode(menu->fB0[40], 2);
    mode(menu->fB0[41], 2);
    mode(menu->fB0[1], 1);
    mode(menu->fB0[0], 1);
    for (j = 2; j < 34; j++) {
        PalMenuItem *item = menu->fB0[j];
        methods(item)->select(item, 0);
        item = menu->fB0[j];
        methods(item)->flag(item, 0x40, 1);
    }
    methods(menu->fB0[2])->fade(menu->fB0[2], 1, 1.0f, 0.0f);
    methods(menu->fB0[3])->fade(menu->fB0[3], 1, 0.25f, 0.0f);
    methods(menu->fB0[4])->fade(menu->fB0[4], 1, 0.25f, 0.0f);
    methods(menu->fB0[5])->fade(menu->fB0[5], 1, 0.25f, 0.0f);
    methods(menu->fB0[7])->fade(menu->fB0[7], 1, 0.25f, 0.0f);
    methods(menu->fB0[8])->fade(menu->fB0[8], 1, 0.25f, 0.0f);
    methods(menu->fB0[9])->fade(menu->fB0[9], 1, 0.25f, 0.0f);
    methods(menu->fB0[28])->fade(menu->fB0[28], 1, 0.25f, 0.0f);
    methods(menu->fB0[20])->fade(menu->fB0[20], 1, 0.25f, 0.0f);
    methods(menu->fB0[21])->fade(menu->fB0[21], 1, 0.25f, 0.0f);
    methods(menu->fB0[32])->fade(menu->fB0[32], 1, 0.25f, 0.0f);
    func_00506000(menu->f240 | 0x18, 0);
    func_00506000(menu->f240 | 0x19, 0);
    func_00506000(menu->f240 | 0x17, 0);
    mode(menu->fB0[13], 0);
    mode(menu->fB0[14], 0);
    mode(menu->fB0[15], 0);
    mode(menu->fB0[16], 0);
    mode(menu->fB0[17], 0);
    mode(menu->fB0[18], 0);
    mode(menu->fB0[19], 0);
    mode(menu->fB0[20], 0);
    mode(menu->fB0[21], 0);
    mode(menu->fB0[22], 0);
    mode(menu->fB0[23], 0);
    mode(menu->fB0[24], 0);
    mode(menu->fB0[25], 0);
    mode(menu->fB0[26], 0);
    mode(menu->fB0[27], 0);
    mode(menu->fB0[28], 0);
    mode(menu->fB0[29], 0);
    mode(menu->fB0[30], 0);
    mode(menu->fB0[31], 0);
    mode(menu->fB0[32], 0);
    mode(menu->fB0[33], 0);
    mode(menu->fB0[6], 0);
    methods(menu->fB0[34])->bind(menu->fB0[34], 10, (ItemGroup){
        menu->fB0[2], menu->fB0[3], menu->fB0[4], menu->fB0[5], menu->fB0[7],
        menu->fB0[8], menu->fB0[9], menu->fB0[10], menu->fB0[11], menu->fB0[12]
    });
    if (p->saved) {
        Type4 *profile = &D_001721E0;
        u8 *end;
        ++*(s32 *)&profile->region20.bytes[0x18];
        libc_strcpy(p->name, (char *)&profile->region20.bytes[0x17C]);
        p->name[15] = 0;
        end = (u8 *)p->name + 14;
        while (end > (u8 *)p->name && *end == ' ')
            *end-- = 0;
        func_L00_007334F0(p, p->values);
        mode(menu->fB0[5], 3);
    } else {
        Type4 *profile = &D_001721E0;
        char *player;
        s32 width;
        *(s32 *)&profile->region20.bytes[0x18] = 0;
        player = ((Service *)D_002234A4)->player + 4;
        width = 19 - libc_strlen(func_0045E850(0x1423));
        libc_sprintf((s8 *)p->name, (s8 *)func_0045E850(0x1423), width, player);
        mode(menu->fB0[5], 4);
    }
    if (D_L00_00220B10) {
        methods(menu->fB0[3])->limit(menu->fB0[3], 2);
        palMenuListMethods(menu->fB0[28])->setValue(menu->fB0[28], 1);
        palMenuListMethods(menu->fB0[21])->setValue(menu->fB0[21], 1);
    }
    methods(menu->fB0[2])->setText(menu->fB0[2], p->name);
    create_game_menu_set_mode_options(p);
    create_game_menu_apply_map(p);
    func_L00_00731698(p);
    func_00506000(menu->f240 | 0x40, 0);
    func_00506000(menu->f240 | 0x36, 0);
    if (p->view.navigation.state == 0x12)
        p->view.navigation.state = 0x1B;
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(menu->fB0[1]);
    func_L00_0070DEB0(menu->fB0[0]);
}
