#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Object Object;
typedef struct {
    char pad[0x14];
    s32 (*isType)(Object *, u32);
} VTable;
struct Object {
    char pad[8];
    VTable *vtable;
};
typedef struct {
    s32 pad;
    char *table;
} Manager;
extern Manager gui_manager[];
extern u32 gui_group_type;
extern Manager *func_005010E0(void);
extern Object *func_005005E8(void *, u32);
extern void gui_group_set_flag_bits(Object *, s32, s32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return func_005010E0();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_group_type))
        return p;
    return 0;
}
static inline Object *getTyped(u32 id)
{
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(func_005005E8(table, id));
}
/* Sets or clears bits of the flag byte of the group with this key. Returns 1 when it exists. */
s32 gui_group_set_flag(u32 key, s32 mask, s32 enabled)
{
    s32 result = 0;
    Object *group = getTyped(key);
    if (group) {
        gui_group_set_flag_bits(group, mask, enabled);
        result = 1;
    }
    return result;
}
