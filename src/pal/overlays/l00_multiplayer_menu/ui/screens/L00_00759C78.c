#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Item Item;

typedef struct {
    u8 pad00[0x20];
    s32 (*show)(Item *, s32, s32);
    u8 pad24[0x20];
    u32 (*hint)(Item *);
    u8 pad48[0xA0];
    void (*description)(Item *, const char *);
} Methods;

struct Item {
    u8 pad00[0x58];
    Methods *methods;
};

typedef struct {
    u8 pad00[0x30];
    s32 state;
    u8 pad34[4];
} Request;

typedef struct {
    u8 pad00[0xB0];
    Item *items[(0x230 - 0xB0) / 4];
    s32 row;
    u8 pad234[0x30];
    u8 leaving;
    u8 pad265[3];
    Request request;
    u8 result[0x40];
    u8 online;
    u8 pad2E1[3];
    s32 count;
    u8 told;
} Screen;

typedef struct {
    u8 pad00[0x9C];
    void *timer;
    u8 padA0[0x74];
    u8 busy;
    u8 pad115[3];
    s32 next;
} Context;

typedef struct {
    u8 pad00[0x34];
    s32 *profile;
    u8 pad38[0x2C];
    u8 *link;
} Session;

typedef struct {
    u8 pad00[8];
    s32 f8;
    u8 pad0C[8];
    s32 f14;
    u8 pad18[0x1AC];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} Card;

typedef struct {
    u8 pad00[0x25C];
    s32 f25C;
    u8 pad260[0x74];
    u8 f2D4;
} Server;

typedef struct {
    s32 pad00;
    struct {
        u8 f0;
        u8 f1;
        s32 f4;
    } parts[3];
    u8 f1C;
    u8 pad1D[0xBF];
    u8 used;
    u8 padDD[0x84];
    u8 f161;
    u8 pad162[0x7E];
} Slot;

typedef struct {
    s32 value;
    u8 pad04[0x1C];
} Setting;

typedef struct {
    Setting second[3];
    Setting first[3];
    Setting value[3];
    u8 f120;
    u8 pad121[7];
    u8 f128;
} Settings;

extern Context *mp_menu_manager;
extern Session *D_002234A4;
extern Card D_001719C8;
extern Server D_001721E0;
extern Slot mp_profiles[];
extern Settings D_001DFB30;
extern const char D_00221698[];

u8 D_00221691 = 0;

extern const char *func_0045E850(s32);
extern const char *func_0045E898(s32);
extern void ez_net_ctl_get_status(Request *, void *, s32);
extern void func_L00_0070C6F0(void);
extern void func_L00_0070CAD8(void);
extern void func_L00_0070D098(void);
extern void func_L00_0070E3E0(void);
extern void func_L00_00711260(void);
extern s32 func_L00_0071D890(void *, const char *, const char *, s32, s32, s32, s32, f32);
extern void func_L00_0071F8B0(Screen *, u32);
extern void mp_profile_editor_set_profile(s32, s32);
extern void func_L00_00738128(void *);
extern s32 func_L00_00738168(void *);
extern void func_L00_00759290(Screen *, s32, s32);
extern void func_L00_007598A0(Screen *);
extern void func_L00_0075A450(Screen *, s32, s32);
extern s32 func_L00_0075A970(Screen *, s32 *);
extern void func_L00_007697C0(s32);
extern void func_L00_0076AA50(s32 *);
extern void func_L00_00778EF0(Session *);
extern s32 func_L00_00779DA0(Session *);
extern s32 func_L00_00779E70(Session *);


/* Set the busy flag and return what it was. */
static inline u8 set_busy(Context *ctx, u8 busy)
{
    u8 old = ctx->busy;

    ctx->busy = busy;
    return old;
}

static inline void show(Item *item, s32 state)
{
    item->methods->show(item, state, 0);
}

/* Handles input on the profile list: opens the online session, passes the input to the chosen
   profile or the new-profile row, and asks for confirmation before going back. Returns 1 when
   the input was used; a profile id of -1 means no profile. */
s32 func_L00_00759C78(Screen *page, s32 *input)
{
    Context *ctx;
    s32 handled, slot, key;

    if (page->leaving && (u32)(*input - 5) < 4) return 1;
    if (!page->told && !D_001719C8.f14) {
        Context *menus = mp_menu_manager;

        func_L00_0071D890(menus, D_00221698, func_0045E898(0x196), 4, 0, 0, 0, 0.6f);
        page->told = 1;
        return 1;
    }
    ctx = mp_menu_manager;
    handled = 0;
    slot = page->row - 2;
    if (D_001719C8.f1C4 >= 3) {
        handled = 1;
    } else if (D_001719C8.f1CC >= 0) {
        handled = 1;
    } else if (func_L00_0075A970(page, input)) {
        handled = 1;
    } else {
        func_L00_007598A0(page);
        if (!D_00221691 && page->online) {
            s32 *profile = D_002234A4->profile;
            u8 *link = D_002234A4->link;

            if (page->row == -1) page->row = 2;
            func_L00_0071F8B0(page, page->items[page->row]->methods->hint(page->items[page->row]));
            D_00221691 = 1;
            show(page->items[9], 1);
            show(page->items[11], 1);
            show(page->items[10], 1);
            if (~*profile) {
                page->items[8]->methods->description(page->items[8], func_0045E850(0xF79));
                if (link[0x11E]) func_L00_0070CAD8();
                else func_L00_0076AA50(profile);
            }
            if (link[0x11E]) {
                page->items[8]->methods->description(page->items[8], func_0045E850(0xF79));
                func_L00_0070C6F0();
            }
            if (D_001721E0.f2D4) func_L00_00779E70(D_002234A4);
            if (!D_001721E0.f2D4) {
                func_L00_00779DA0(D_002234A4);
                func_L00_007697C0(0x6A);
            }
            page->items[8]->methods->description(page->items[8], func_0045E850(0x23C6));
            show(page->items[9], 2);
            show(page->items[11], 2);
            show(page->items[10], 2);
        }
        if (slot == page->count) {
            if (*input == 7) {
                func_L00_007697C0(0x1C);
                handled = 1;
                mp_profile_editor_set_profile(slot, 1);
                ctx->next = 0x1E;
            }
        } else if (slot >= 0 && slot < page->count && mp_profiles[slot].used) {
            if (*input == 7 && !D_001721E0.f25C && page->online) {
                s32 i;

                func_L00_007697C0(0x69);
                for (i = 0; i < 3; i++) {
                    D_001DFB30.second[i].value = mp_profiles[slot].parts[i].f1 ^ 1;
                    D_001DFB30.first[i].value = mp_profiles[slot].parts[i].f0 ^ 1;
                    D_001DFB30.value[i].value = mp_profiles[slot].parts[i].f4;
                }
                D_001DFB30.f120 = mp_profiles[slot].f1C;
                D_001DFB30.f128 = mp_profiles[slot].f161;
                func_L00_0075A450(page, slot, 0);
                handled = 1;
            } else if (*input == 6) {
                func_L00_007697C0(0x1C);
                handled = 1;
                mp_profile_editor_set_profile(slot, 0);
                ctx->next = 0x1E;
            } else if (*input == 8) {
                if (D_001719C8.f8 == 2) {
                    func_L00_00759290(page, slot, 0);
                    handled = 1;
                }
            }
        }
        key = *input;
        if (key == 5 && !page->online) {
            func_L00_007697C0(0x1A);
            handled = 1;
            mp_menu_manager->next = 0x1A;
        } else if (!handled && key == 5 && !page->leaving) {
            if (!D_001721E0.f25C) {
                const char *title = func_0045E850(0xF5F);

                handled = func_L00_0071D890(ctx, title, func_0045E850(0x1031), 3, 0, 0, 0, 0.6f);
                if (handled == 1) {
                    u8 busy = set_busy(ctx, 1);

                    show(page->items[9], 1);
                    show(page->items[11], 1);
                    show(page->items[10], 1);
                    if (~*D_002234A4->profile) {
                        page->items[8]->methods->description(page->items[8], func_0045E850(0xF79));
                        func_L00_0070CAD8();
                    }
                    if (D_002234A4->link[0x11E]) func_L00_0070C6F0();
                    page->items[8]->methods->description(page->items[8], func_0045E850(0xF6D));
                    if (D_001721E0.f2D4) func_L00_00779E70(D_002234A4);
                    ctx->busy = busy;
                    ez_net_ctl_get_status(&page->request, page->result, 0x40);
                    if (page->request.state != 5 && page->request.state != 0) {
                        page->leaving = 1;
                        func_L00_00738128(ctx->timer);
                    } else {
                        func_L00_007697C0(0x1B);
                        func_L00_0070D098();
                        func_L00_0070E3E0();
                        func_L00_00711260();
                        func_L00_00778EF0(D_002234A4);
                        goto leave;
                    }
                }
            } else {
            leave:
                ctx->next = 0xE;
            }
            handled = 1;
        }
        if (page->leaving) {
            ez_net_ctl_get_status(&page->request, page->result, 0x40);
            if (page->request.state == 5 || func_L00_00738168(ctx->timer) > 60000) {
                page->leaving = 0;
                ctx->next = 0xE;
            }
            handled = 1;
        }
    }
    if (slot == page->count) {
        show(page->items[10], 1);
        show(page->items[9], 1);
        page->items[8]->methods->description(page->items[8], func_0045E850(0x23C6));
        show(page->items[8], 2);
    } else {
        show(page->items[10], 2);
        show(page->items[9], 2);
        page->items[8]->methods->description(page->items[8], func_0045E850(0x2EE1));
        show(page->items[8], page->online ? 2 : 1);
    }
    return handled;
}
