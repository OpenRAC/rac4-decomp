#include "common.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    s32 (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    void (*x28)(VObj *, u8 *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB4 - 0xA4];
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    u8 padD8[0x240 - 0xD8];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    s32 state;
} Obj;

extern u8 D_00171DB8[];
u8 D_002210C1 = 0;
f32 D_0022339C = 0;
f32 D_002233A0 = 0;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern u8 *func_0045E850(s32);
extern s32 func_L00_006A0AF8(s32, u8 *);
extern s32 func_L00_0069F6B8(s32, f32, f32);
extern s32 func_L00_0069FB20(s32, f32 *, f32 *);
extern void mp_net_status_tables_set(s32);

/* Opens the network setup screen: sets the widget states and texts, scales some of them when the
   byte at D_00171DB8+0xBD is 4, and starts the state machine at state 1. */
void net_setup_menu_open(Obj *menu) {
    func_L00_0071FC90(menu, 0x18, 0xFFFFFFFF);
    menu->xC8->x58->x20(menu->xC8, 2, 0);
    menu->xB4->x58->x20(menu->xB4, 2, 0);
    menu->xB8->x58->x20(menu->xB8, 2, 0);
    menu->xBC->x58->x20(menu->xBC, 2, 0);
    menu->xC0->x58->x20(menu->xC0, 2, 0);
    {
        f32 scale = 0.8f;
        menu->xC4->x58->x48(menu->xC4, scale, scale);
    }
    menu->xC4->x58->x54(menu->xC4, 0);
    menu->xC4->x58->x20(menu->xC4, 2, 0);
    menu->xD4->x58->x54(menu->xD4, 0);
    menu->xD4->x58->x20(menu->xD4, 2, 0);
    menu->xD0->x58->x54(menu->xD0, 0);
    menu->xD0->x58->x20(menu->xD0, 2, 0);
    menu->xCC->x58->x54(menu->xCC, 0);
    menu->xCC->x58->x20(menu->xCC, 2, 0);
    switch (D_00171DB8[0xBD]) {
    case 4: {
        f32 scale;
        if (D_002210C1 != 0) {
            D_002210C1 = 0;
            func_L00_0069FB20(menu->gui_id_base | 0x1B, &D_0022339C, &D_002233A0);
            D_0022339C += 0.03f;
        }
        func_L00_0069F6B8(menu->gui_id_base | 0x1B, D_0022339C, D_002233A0);
        scale = 0.9f;
        menu->xC8->x58->x48(menu->xC8, scale, scale);
        menu->xCC->x58->x48(menu->xCC, scale, scale);
        menu->xD0->x58->x48(menu->xD0, scale, scale);
        menu->xD4->x58->x48(menu->xD4, scale, scale);
            break;
    }
    case 3: {
        f32 scale = 0.9f;
        menu->xD0->x58->x48(menu->xD0, scale, scale);
        menu->xD4->x58->x48(menu->xD4, scale, scale);
            break;
    }
    }
    func_00506000(menu->gui_id_base | 0x2B, 0);
    func_00506000(menu->gui_id_base | 0x2A, 0);
    func_00506000(menu->gui_id_base | 0x28, 0);
    func_00506000(menu->gui_id_base | 0x27, 0);
    func_00506000(menu->gui_id_base | 0x26, 0);
    func_L00_006A0AF8(menu->gui_id_base | 0x23, func_0045E850(0x2EAC));
    func_L00_006A0AF8(menu->gui_id_base | 0x1E, func_0045E850(0x2EAB));
    func_00506000(menu->gui_id_base | 0x24, 0);
    func_00506000(menu->gui_id_base | 0x11, 1);
    func_L00_0071FD20(menu, 0x20, 1, 0x16, 0x17);
    func_L00_0071F230(menu);
    mp_net_status_tables_set(D_00171DB8[0xBD]);
    menu->state = 1;
    menu->xA0 = 0x1A;
    menu->xB4->x58->x28(menu->xB4, func_0045E850(0x2EB0));
    menu->xB4->x58->x24(menu->xB4, 3, 0);
    menu->xB8->x58->x28(menu->xB8, func_0045E850(0x2EB0));
    menu->xB8->x58->x24(menu->xB8, 3, 0);
    menu->xBC->x58->x28(menu->xBC, func_0045E850(0x2EB0));
    menu->xBC->x58->x24(menu->xBC, 3, 0);
    menu->xC0->x58->x28(menu->xC0, func_0045E850(0x2EB0));
    menu->xC0->x58->x24(menu->xC0, 3, 0);
}
