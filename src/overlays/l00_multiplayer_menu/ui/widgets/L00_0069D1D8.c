/* cflags:  */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/widgets/L00_006A09B8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
typedef struct Object Object;
typedef struct {
    char pad[0xC];
    u32 (*getType)(Object *);
    s32 pad10;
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
extern Manager gui_manager_level[];
extern u32 D_002203D0;
extern Manager *func_00698D80(void);
extern Object *func_00698288(void *, u32);
typedef s32 (*Callback)(Object *, s32, s32, s32, s32);
extern Callback func_L00_006A0310(void *, u32);
static inline Manager *getManager(void)
{
    Manager *p = gui_manager_level;
    if (p->table)
        return p;
    return func_00698D80();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_002203D0))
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
    return valid(func_00698288(table, id));
}
extern char D_00343C98[];
static inline Callback handler(u32 kind)
{
    return func_L00_006A0310(D_00343C98, kind);
}
/* Looks up the GUI element with this id and calls the handler registered for its type with the
   four arguments. Returns the handler result, or 0 when the element or handler is missing. */
s32 func_L00_0069D1D8(u32 id, s32 out_a, s32 out_b, s32 out_c, s32 out_d)
{
    s32 result = 0;
    Object *p = getTyped(id);
    if (p) {
        Callback callback = handler(p->vtable->getType(p));
        if (callback)
            result = callback(p, out_a, out_b, out_c, out_d);
    }
    return result;
}
