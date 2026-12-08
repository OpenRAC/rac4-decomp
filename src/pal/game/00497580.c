#include "common.h"

typedef struct {
    u32 field00;
    u32 field04;
    u32 field08;
} State;

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

extern Manager D_00222138[];
extern void func_00503B58(State *state, u32 value, u32 low, u32 high, u32 extra);
extern void *func_005010E0(void);
extern s32 func_005005D8(s32 *arg0);
extern s32 func_00503D78(void *p, State *entry);
extern s32 func_00505AD8(s32 a);
extern void func_00500F00(Manager *manager);
extern s32 func_00500818(s32 arg0);
extern s32 func_005013D0(void *s, s32 n);

u8 D_0021F5CD = 0;
u8 D_0021F5CE = 0;
u32 D_0021F5D0 = 0;

static inline Manager *get_manager(void)
{
    Manager *manager = D_00222138;
    if (manager->table) {
        return manager;
    }
    return func_005010E0();
}

/* Unless D_0021F5CD is set: posts the pending D_0021F5CE state to the current ring, then updates the manager. */
void func_00497580__pal(s32 arg0)
{
    State state;
    Manager *manager;
    u8 *table;

    if (D_0021F5CD == 0) {
        if (D_0021F5CE != 0) {
            D_0021F5CE = 0;
            func_00503B58(&state, 0, 1, D_0021F5D0, 0);
            manager = get_manager();
            table = manager->table;
            func_00503D78((void *)func_005005D8(table != NULL ? *(s32 **)(table + (*(s32 *)(table + 0x14) << 2)) : NULL), &state);
        }
        func_00505AD8(arg0);
        func_00500F00(get_manager());
        func_005013D0((void *)func_00500818(0), 0x14);
    }
}
