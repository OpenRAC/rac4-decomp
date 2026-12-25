#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 field00;
    u32 field04;
    u32 field08;
} State;

typedef struct {
    State *entries[48];
} Table;

typedef struct Object Object;
typedef struct {
    void *pad[5];
    s32 (*check)(Object *, s32);
} ObjectVTable;
struct Object {
    u8 pad0[8];
    ObjectVTable *vtable;
    u8 padC[0x30];
    Table *table;
};

typedef struct {
    s32 entries[5];
    s32 index;
} Slots;

typedef struct {
    void *vtable;
    Slots *slots;
} Manager;

extern Manager gui_manager[];
extern s32 gui_element_type;
extern Object *func_005005E8(s32 arg0, s32 arg1);
extern Manager *func_005010E0(void);
extern s32 func_00502448(u8 *arg0);
extern u8 *func_00502478(u8 *arg0, u32 arg1);
extern void func_005024D0(u8 *arg0, s32 *arg1, u32 *arg2);
extern Table *func_00503A58(void);
extern State *func_00503AE8(void);
extern void gui_event_init(State *state, u32 value, u32 low, u32 high, u32 extra);

/* If the next section is an action list (type 9), builds the element's table of event lists from
   it and attaches the table to element id; returns the position after the section. */
u8 *func_005033D0(u8 *data, s32 id_base, s32 element_id, s32 flags)
{
    s32 type;
    u32 count;
    s32 subtype;
    u32 subcount;
    s32 subtype2;
    u32 subcount2;
    s32 aligned;
    Table *table;
    u32 i;
    u32 j;
    u32 k;
    u32 n;
    State *entries;
    State st;
    Manager *manager;
    Slots *slots;
    s32 arg;
    Object *obj;
    Object *res;

    aligned = flags & 1;
    type = 0;
    count = 0;
    func_005024D0(data, &type, &count);
    if (type != 9)
        return data;
    data += 4;
    if (aligned)
        data = func_00502478(data, 0x1000);
    table = 0;
    if (count != 0)
        table = func_00503A58();
    for (i = 0; i < count; i++) {
        entries = func_00503AE8();
        table->entries[i] = entries;
        subtype = 0;
        subcount = 0;
        func_005024D0(data, &subtype, &subcount);
        data += 4;
        n = 0;
        for (j = 0; j < subcount; j++) {
            s32 a;
            s32 b;
            if (aligned)
                data = func_00502478(data, 0x1000);
            data += 4;
            a = func_00502448(data);
            data += 4;
            b = func_00502448(data);
            data += 4;
            gui_event_init(&st, 0, a, 0, b);
            entries[n] = st;
            if (aligned)
                data = func_00502478(data, 0x1000);
            n++;
        }
        subtype2 = 0;
        subcount2 = 0;
        func_005024D0(data, &subtype2, &subcount2);
        data += 4;
        for (k = 0; k < subcount2; k++) {
            s32 a;
            s32 b;
            s32 c;
            if (aligned)
                data = func_00502478(data, 0x1000);
            a = func_00502448(data) + id_base;
            data += 4;
            b = func_00502448(data);
            data += 4;
            c = func_00502448(data);
            data += 4;
            gui_event_init(&st, a, b, 0, c);
            entries[n] = st;
            if (aligned)
                data = func_00502478(data, 0x1000);
            n++;
        }
    }
    if (aligned)
        data = func_00502478(data, 0x1000);
    manager = gui_manager;
    slots = manager->slots;
    if (slots == 0)
        slots = func_005010E0()->slots;
    arg = 0;
    if (slots != 0)
        arg = slots->entries[slots->index];
    obj = func_005005E8(arg, element_id);
    if (obj != 0 && obj->vtable->check(obj, gui_element_type))
        res = obj;
    else
        res = 0;
    if (table != 0)
        res->table = table;
    return data;
}
