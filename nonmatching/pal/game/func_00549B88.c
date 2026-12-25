/* cflags: -fno-opt-stack -ffast-math */
/* PAL near miss. SIZE ours 1020 / disc 1004.
 * Check: python3 tools/check_func.py --version pal func_00549B88 nonmatching/pal/game/func_00549B88.c --diff */
#include "common.h"
#include "vu0.h"
#include "pal/profile_001721E0.h"

typedef struct {
    s16 item;
    u8 owner, type, level;
    u8 pad05[3];
    s32 time, frame;
    u8 extra[24];
} Event;

typedef struct Entry Entry;
struct Entry {
    u8 item, owner, slot, type;
    s32 time;
    u8 pad08[24];
    Entry *next;
    Event event;
    u8 pad4C[4];
};

typedef struct {
    u8 pad00[0x20];
    u8 count;
    u8 pad21[11];
    Entry *head;
    Entry entries[32];
} Queue;

typedef struct {
    u8 pad00[0xBC];
    s16 classId;
} Object;

typedef union {
    vu0_q aligned[11];
    struct {
        u8 pad00[0x20];
        s16 classId;
        u8 pad22[0x7E];
        void (*fill)(Object *, Event *);
    } fields;
} Descriptor;

typedef struct {
    u8 pad00[0x568];
    s32 delay;
} Info;

extern s32 D_0021EE54;
extern s32 D_00220C30;
extern s32 D_00212178[];
extern s32 func_005492C0(void *, s32);
extern Descriptor *func_0054A290(s32, s32);
extern s32 func_01E9E270(u8, void *, s32, s32, s32, s32);

static inline s32 find_entry(Queue *q, Entry *key)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        Entry *e = &q->entries[i];
        if (e->slot != 255 && e->time > 0 && e->owner == key->owner &&
            e->item == key->item && e->type == key->type)
            return i;
    }
    return 0;
}

s32 func_00549B88(Queue *q, u8 type, Info *info, s32 notify, s32 time, u8 owner, s16 item, u8 slot, Object *obj, Event *source)
{
    Entry key;
    s32 i;

    if (q->count >= 32)
        return 0;
    if (time == -1)
        time = *(s32 *)((u8 *)&D_001721E0 + 0x218) + (s32)(info->delay * 20.0f);
    key.time = time;
    key.item = item;
    key.slot = slot;
    key.type = type;
    key.owner = owner;
    key.next = NULL;
    if (D_0021EE54 != 1 && find_entry(q, &key))
        return 0;
    for (i = 0; i < 32; i++) {
        if (q->entries[i].slot == 255) {
            Entry *e = &q->entries[i];
            Entry *previous;

            e->item = key.item;
            e->owner = key.owner;
            e->slot = key.slot;
            e->time = key.time;
            e->type = key.type;
            e->next = NULL;
            if (notify) {
                Event event = {0};
                Descriptor desc;
                u8 *profile = (u8 *)&D_001721E0;

                event.time = key.time;
                event.frame = D_00220C30;
                event.item = key.item;
                event.type = key.type;
                event.owner = owner;
                event.level = func_005492C0(q, e->item);
                desc = *func_0054A290(e->item, 0);
                if (desc.fields.fill && obj && desc.fields.classId == obj->classId) {
                    desc.fields.fill(obj, &event);
                    e->time = event.time;
                }
                e->event = event;
                if (e->time != -1) {
                    if (!D_001721E0.f258)
                        func_01E9E270(profile[0x7F8], *(void **)(profile + 8), -1,
                                      D_00212178[14], sizeof(event), (s32)&event);
                } else {
                    e->time = *(s32 *)(profile + 0x218);
                    e->event.time = *(s32 *)(profile + 0x218);
                }
            } else if (source) {
                e->event = *source;
            }
            previous = q->head;
            while (previous && previous->next && previous->next->time < e->time)
                previous = previous->next;
            if (!previous) {
                q->head = e;
                e->next = NULL;
            } else {
                e->next = previous->next;
                previous->next = e;
            }
            q->count++;
            return 1;
        }
    }
    return 0;
}
