/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 196 / disc 216.
 *
 * The emitted body reloads the destination table after the acceptance
 * callback. It releases any resource now in the slot, then installs and
 * retains the accepted resource. The candidate merges the accepted-resource
 * checks and uses a smaller frame with one fewer saved register. The slot and
 * method-table layouts are local views of the observed fields.
 *
 * The lookup, release, and retain targets and the D_00220BE8 pointer binding
 * are independently confirmed at their native sites in all 16 placements.
 * All four references per placement move in the candidate. The positional
 * audit reports 64 mismatches and 0 unresolved references.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_00500CF0__pal \
 *   nonmatching/pal/game/func_00500CF0__pal.c --diff
 */
#include "common.h"

typedef struct Resource Resource;

typedef struct {
    u8 pad00[0x14];
    s32 (*accept)(Resource *resource, void *context);
} ResourceMethods;

struct Resource {
    s32 refs;
    u8 pad04[4];
    ResourceMethods *methods;
};

typedef struct {
    u8 pad00[0x58];
    Resource *resources[35];
} ResourceTable;

typedef struct {
    ResourceTable *table;
} ResourceOwner;

extern void *func_005005E8(s32 *owner, s32 id);
extern void func_005015B8(s32 *refs);
extern s32 func_005015C8(s32 *refs);
extern void *D_00220BE8;

s32 func_00500CF0__pal(ResourceOwner *owner, u32 index, s32 id)
{
    if (index < 35) {
        u32 offset = index * sizeof(Resource *);
        Resource *resource;
        Resource *accepted;
        if (*(Resource **)((u8 *)owner->table->resources + offset) != NULL)
            return 0;
        resource = func_005005E8((s32 *)owner, id);
        if (resource != NULL) {
            accepted = resource;
            if (resource->methods->accept(resource, D_00220BE8) == 0)
                accepted = NULL;
        } else {
            accepted = NULL;
        }
        if (accepted != NULL) {
            Resource **slot = (Resource **)((u8 *)owner->table + offset + 0x58);
            if (*slot != NULL)
                func_005015C8(&(*slot)->refs);
            *slot = accepted;
            func_005015B8(&accepted->refs);
            return 1;
        }
    }
    return 0;
}
