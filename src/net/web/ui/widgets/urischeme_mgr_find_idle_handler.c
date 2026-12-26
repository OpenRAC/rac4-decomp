/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x14];
    s32 (*busy)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct {
    Obj *obj;
    char *name;
} Entry;

typedef struct {
    Entry e[8];
} Table;

extern s32 libc_strcmp(char *, char *);

/* Find the entry registered under a name whose object is not busy. */
Obj *urischeme_mgr_find_idle_handler(Table *self, char *name) {
    Obj *found = 0;
    s32 i = 0;

    while (i < 8 && !found) {
        if (self->e[i].obj != 0 && libc_strcmp(self->e[i].name, name) == 0 &&
            self->e[i].obj->vt->busy(self->e[i].obj) == 0) {
            found = self->e[i].obj;
        }
        i++;
    }
    return found;
}
