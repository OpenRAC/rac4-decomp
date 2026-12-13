#include "common.h"
typedef struct {
    s32 id;
    u8 force, initial, alt;
} State;
typedef struct {
    u8 pad[0x2318];
    s32 current;
    u8 gap[0x370];
    s32 other;
    u8 rest[0x54];
    void *inventory;
} Player;
typedef struct {
    u8 pad00[0x20], state;
    u8 pad21[0xAC - 0x21];
    State *settings;
    u8 padB0[14];
    u8 flags;
} Controller;

extern Player *D_L01_003660F8[];
extern s32 D_0021DE3C, D_0021DE40;
extern void func_00473A88(void *, s32, s32);
/* In level 01, PAL 0x5DBDC8 forwards both arguments unchanged to func_00498098 at 0x5DD4F8. */
extern void func_L00_0061E678(s32 index, s32 enabled);
extern void func_005271E8(Player *);
extern void func_L01_004AF160(s32);
extern void func_00547C90(void *, s32, s32);
extern void func_00547DC8(void *, s32, s32);
extern s32 func_L00_005A00F8(void);
extern s32 func_L01_004B0C80(s32);
extern s32 func_00547D58(void *, s32);
extern s32 func_L01_004B0BD8(s32);
extern s32 func_00522868(Player *, s32);
extern void *func_00548D28(s32, s32);

/* Apply the selected item to active players or clear the controller on entry to state 2. */
void func_L01_004B08F0(Controller *o) {
    State *s = o->settings;
    Player *p;
    s32 i, first;
    if (!o->state) {
        if (s->initial)
            func_00473A88(o, 1, -1);
        else
            func_00473A88(o, 2, -1);
    }
    if (D_0021DE3C == 2 || func_L00_005A00F8())
        return;
    if (o->state == 2) {
        if ((o->flags ^ 1) & 1) {
            o->flags |= 1;
            first = 1;
        } else
            first = 0;
        if (first) {
            for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
                if (p)
                    func_L00_0061E678(i, 0);
            }
            if (func_L01_004B0C80(s->id)) {
                for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
                    if (p)
                        func_005271E8(p);
                }
                func_L01_004AF160(s->id);
            }
        }
    } else if (o->state == 1) {
        if ((o->flags ^ 1) & 1)
            o->flags |= 1;
        for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
            if (p) {
                func_L00_0061E678(i, 1);
                if (p->current != s->id && (!s->alt || (p->current != 1 && p->other != 1))) {
                    if (func_00547D58(p->inventory, s->id) == -1) {
                        if (!func_L01_004B0BD8(s->id))
                            return;
                        func_00547C90(p->inventory, s->id, 0);
                    }
                    func_00522868(p, s->id);
                }
                if (s->force || D_0021DE40 < 5)
                    func_00547DC8(p->inventory, s->id, *(s16 *)((u8 *)func_00548D28(s->id, 0) + 0x42));
            }
        }
    }
}
