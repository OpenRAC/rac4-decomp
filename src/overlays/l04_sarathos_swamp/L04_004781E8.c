#include "common.h"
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
typedef struct {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Record;
typedef f32 (*Query)(Object *);
extern void func_L01_0056FC88(s16, s32);
extern s32 func_L01_005D8120(u32);
extern s32 func_0045D9C8(s16, s16, s32);
extern s32 func_L01_0056FE70(s16, s16, s32);
extern Object *D_L04_00222714;
extern s16 *D_L04_00288AE0[];
extern s32 D_0021DDB8, D_L04_00222760, D_L04_0021EA58, D_L04_0021EA64;
extern s32 D_0021DE10;
extern u32 D_0021DA70;
extern Record D_001F1400[];
extern Record D_001F76C8[];

static inline void updateRecord(s32 record) {
    Record *base = D_001F1400;
    Record *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
}

/* Updates the two message records when any member of the selected group is active, and after enough
 * time plays the level's follow-up lines. */
void func_L04_004781E8(Object *obj) {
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
        s->time = D_0021DDB8;
        break;
    case 1:
        if (s->index != -1) {
            group = D_L04_00222714[s->index].data;
            p = D_L04_00288AE0[group->group];
            /* The high bit of the preceding tag marks the end of the group. */
            for (; (u8)(id = group->group) != 255 && id <= D_L04_00222760 && p &&
                   (p[-1] >= 0 || p == D_L04_00288AE0[id]);
                 p++) {
                other = &D_L04_00222714[*p & 0x7FFF];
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
        if (D_L04_0021EA58 == 2) {
            if (func_L01_005D8120(0) & 8)
                s->time = -1;
            if (D_L04_0021EA58 == 2 && s->time != -1 && s->time - D_0021DDB8 > 54000)
                func_0045D9C8(0x2F92, 0x668, 2);
        }
        if (D_L04_0021EA64 && (!D_001F76C8[3].f0 || D_0021DA70 - D_001F76C8[3].f4 > 216000))
            func_L01_0056FE70(0x2F9C, 0x672, 2);
        break;
    }
}
