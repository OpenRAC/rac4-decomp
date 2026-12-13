#include "common.h"
#include "pal/message_queue.h"
#include "object_record_lookup.h"

typedef struct {
    s32 pad, time, index;
} GroupState;
typedef struct {
    u8 pad[24];
    s32 group;
} Group;
typedef struct {
    u8 pad[32];
    u8 state, gap[15], alpha, gap2[123];
    void *data;
    u8 gap3[12];
    s16 id;
    u8 tail[66];
} Object;
typedef f32 (*Query)(Object *);
extern void func_L01_0056FC88(s16, s32);
extern s32 func_L01_005DCBD0(u32);
extern s32 func_0045D9C8(s16, s16, s32);
extern s32 func_L01_0056FE70(s16, s16, s32);
extern Object *D_L04_00222814;
extern s16 *D_L04_00288BE0[];
extern s32 D_0021DE40, D_L04_00222860, D_L04_0021EAD8, D_L04_0021EAE4;
extern Type001F1480 D_001F7750[];

/* Update both message records when any member of the selected group is active. */
void func_L04_004797E8(Object *obj) {
    GroupState *s = obj->data;
    Group *group;
    s16 *p;
    s32 id;
    Object *other;
    Query *query;
    switch (obj->state) {
    case 0:
        obj->alpha = 255;
        obj->state = 1;
        s->time = D_0021DE40;
        break;
    case 1:
        if (s->index != -1) {
            group = D_L04_00222814[s->index].data;
            p = D_L04_00288BE0[group->group];
            /* The high bit of the preceding tag marks the end of the group. */
            for (; (u8)(id = group->group) != 255 && id <= D_L04_00222860 && p &&
                   (p[-1] >= 0 || p == D_L04_00288BE0[id]);
                 p++) {
                other = &D_L04_00222814[*p & 0x7FFF];
                if (!other)
                    break;
                query = func_0046D428(other->id, 20, 8);
                if (query && (*query)(other) > 0.0f) {
                    func_L01_0056FC88(0x26AC, 0);
                    func_L01_0056FC88(0x292A, 0);
                    updateRecord(673);
                    updateRecord(91);
                }
            }
        }
        if (D_L04_0021EAD8 == 2) {
            if (func_L01_005DCBD0(0) & 8)
                s->time = -1;
            if (D_L04_0021EAD8 == 2 && s->time != -1 && s->time - D_0021DE40 > 45000)
                func_0045D9C8(0x2F92, 0x668, 2);
        }
        if (D_L04_0021EAE4 && (!D_001F7750[3].f0 || D_0021DAF0 - D_001F7750[3].f4 > 180000))
            func_L01_0056FE70(0x2F9C, 0x672, 2);
        break;
    }
}
