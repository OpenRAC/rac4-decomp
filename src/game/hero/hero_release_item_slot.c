/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
typedef struct Obj Obj;
struct Obj {
    u8 pad[0x20];
    u8 state;
    u8 pad21[0x87];
    void (*callback)(Obj *);
    u8 *data;
    u8 padB0[12];
    s16 id;
};
typedef struct {
    Obj *obj, *other;
    u8 pad[12];
    int value;
    u8 pad18[2];
    u8 flag;
    u8 pad1B[9];
    int state, type;
    u8 pad2C[0x24];
} Slot;
typedef struct { u8 pad[0x22F0]; Slot slots[6]; } Owner;
extern void hero_cancel_weapon_action(u8 *);
extern int func_0051ADF0(u8 *, Obj *);
extern void afterimage_clear(u8 *);
extern void moby_delete(Obj *);

/* Releases item slot i of the player: runs the callback, deletes its mobys and clears the entry.
 * The original computes a type for slot 0 that nothing uses: the disc keeps the test and one of the constants (516BEC). */
void hero_release_item_slot(u8 *p, int i, int value)
{

    int old = ((Owner *)(i * 0x50 + p))->slots[0].type;
    vu0_q tmp[1];
    ((Owner *)(i * 0x50 + p))->slots[0].value = value;
    if (((Owner *)(i * 0x50 + p))->slots[0].state != 3) {
        ((Owner *)(i * 0x50 + p))->slots[0].state = 3;
        if (((Owner *)(i * 0x50 + p))->slots[0].obj && ((Owner *)(i * 0x50 + p))->slots[0].obj->state != 254 && ((Owner *)(i * 0x50 + p))->slots[0].obj->state != 253 && ((Owner *)(i * 0x50 + p))->slots[0].obj->callback)
            ((Owner *)(i * 0x50 + p))->slots[0].obj->callback(((Owner *)(i * 0x50 + p))->slots[0].obj);
    }
    if (((Owner *)(i * 0x50 + p))->slots[0].type == 13)
        hero_cancel_weapon_action(p);
    ((Owner *)(i * 0x50 + p))->slots[0].state = 0;
    ((Owner *)(i * 0x50 + p))->slots[0].type = 0;
    if (((Owner *)(i * 0x50 + p))->slots[0].obj) {
        if (func_0051ADF0(p, ((Owner *)(i * 0x50 + p))->slots[0].obj)) {
            ((Owner *)(i * 0x50 + p))->slots[0].flag = 0;
            afterimage_clear(p + 0x2180);
        }
        if (((Owner *)(i * 0x50 + p))->slots[0].obj->id == 0x2106) {
            Obj *child = *(Obj **)(((Owner *)(i * 0x50 + p))->slots[0].obj->data + 0x33C);
            if (child)
                moby_delete(child);
        }
        moby_delete(((Owner *)(i * 0x50 + p))->slots[0].obj);
        ((Owner *)(i * 0x50 + p))->slots[0].obj = NULL;
    }
    if (((Owner *)(i * 0x50 + p))->slots[0].other && i != 3) {
        moby_delete(((Owner *)(i * 0x50 + p))->slots[0].other);
        ((Owner *)(i * 0x50 + p))->slots[0].other = NULL;
    }
    if (!i) {
        int type = old;
        if (type == -1) type = 0;
        else type = -1;
    }
    if (i == 1) {
        *(vu0_q *)(p + 0xB00) = vu0_ones();
        tmp[0] = vu0_ones();
        *(vu0_q *)(p + 0xBB0) = tmp[0];
    }
}
