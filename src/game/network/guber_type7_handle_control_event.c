#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    u32 uid;
    s32 f4;
    s32 f8;
} Type1;

typedef struct GuberMethods {
    u8 pad0[0x14];
    void (*f14)(void *, void *);
    void (*f18)(void *, void *);
} GuberMethods;

typedef struct SpawnedGuber {
    u8 pad0[0x14];
    GuberMethods *methods;
    u8 pad18[0x44 - 0x18];
    s32 f44;
} SpawnedGuber;

typedef struct GuberType7 {
    s32 f0;
    s32 f4;
    u8 pad8[0x2C - 0x8];
    u8 is_active;
    u8 pad2D[0x34 - 0x2D];
    s32 controller;
    u8 pad38[0x44 - 0x38];
    s32 f44;
    s32 f48;
    u8 pad4C[0x50 - 0x4C];
    u8 sequence;
    u8 next_sequence;
    u8 pad52[0x54 - 0x52];
} GuberType7;

extern SpawnedGuber *guber_type7_spawn(s16 a, s16 b, s32 c, s32 d, s32 e);
extern Type1 *guber_find_by_id(s32 id);
extern void guber_event_read(void *b, void *a, s32 n);
extern void guber_type7_gain_control(void *arg0, s32 arg1, s32 arg2);
extern void guber_type7_lose_control(void *handle, s32 value_in, s32 param);
extern void guber_type7_hand_over(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern u32 object_id_type_mask;

static inline void Read(u32 *buf, void *dst, s32 n)
{
    guber_event_read(buf, dst, n);
}

extern s32 object_id_type_shift;
extern GuberType7 gubers_type7[];

/* Handles a type-7 control event by the low nibble: 0 spawns a guber, 1 grants control, 2
   releases it, 3 hands it over, and 4 replaces a departed client with another. */
void guber_type7_handle_control_event(void *channel, u32 *event)
{
    switch (*event & 0xF) {
    case 0: {
        s32 a;
        s16 b;
        u16 c;
        s32 d;
        SpawnedGuber *obj;
        GuberMethods *o;
        Read(event, &a, 4);
        Read(event, &b, 2);
        Read(event, &c, 2);
        Read(event, &d, 4);
        obj = guber_type7_spawn(b, c, a, 0, 1);
        obj->f44 = (*event >> 10) & 0xF;
        obj->methods->f14(obj, event);
        o = (GuberMethods *)guber_find_by_id(d);
        if (o != 0) {
            ((SpawnedGuber *)o)->methods->f18(o, obj);
        }
        break;
    }
    case 1: {
        s32 id;
        u8 a;
        u8 b;
        Type1 *p;
        Read(event, &id, 4);
        Read(event, &a, 1);
        Read(event, &b, 1);
        p = guber_find_by_id(id);
        if (p != 0 && ((p->uid & object_id_type_mask) >> object_id_type_shift) == 6 && p->f8 != 2) {
            guber_type7_gain_control(p, a, b);
        }
        break;
    }
    case 2: {
        s32 id;
        u8 a;
        u8 b;
        Type1 *p;
        Read(event, &id, 4);
        Read(event, &a, 1);
        Read(event, &b, 1);
        p = guber_find_by_id(id);
        if (p != 0 && ((p->uid & object_id_type_mask) >> object_id_type_shift) == 6 && p->f8 != 2) {
            guber_type7_lose_control(p, a, b);
        }
        break;
    }
    case 3: {
        s32 id;
        u8 a;
        u8 b;
        u8 c;
        Type1 *p;
        Read(event, &id, 4);
        Read(event, &a, 1);
        Read(event, &b, 1);
        Read(event, &c, 1);
        p = guber_find_by_id(id);
        if (p != 0 && ((p->uid & object_id_type_mask) >> object_id_type_shift) == 6 && p->f8 != 2) {
            guber_type7_hand_over(p, a, b, c);
        }
        break;
    }
    case 4: {
        u8 a;
        u8 b;
        GuberType7 *e;
        s32 i;
        Read(event, &a, 1);
        Read(event, &b, 1);
        for (i = 0; i < 512; i++) {
            e = &gubers_type7[i];
            if (e->is_active != 0) {
                if (e->f44 == a) {
                    e->f4 = -1;
                    e->controller = -1;
                    e->f48 = -1;
                    e->sequence = 0;
                    e->next_sequence = 1;
                    e->f44 = b;
                } else if (e->f48 == a) {
                    e->f4 = -1;
                    e->controller = -1;
                    e->f48 = -1;
                }
            }
        }
        break;
    }
    }
}
