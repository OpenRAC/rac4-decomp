/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x28];
    void (*f28)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
typedef struct {
    s32 f0;
    Obj *f4[1];
} List;
extern List *func_01EF2CC4(void);
extern u8 *func_01EEE12C(void);
extern char *func_01EEFC44();
extern s32 libc_strcmp(const char *, const char *);
extern s32 func_01EE91E0(s32);
extern char D_0019B6D8[];
extern s32 D_0016E39C;

/* Calls the virtual at 0x28 of every object of the null-terminated list, then refreshes the
   cached value when the current name equals the reference string. */
void func_01EE90EC(s32 page)
{
    List *list = func_01EF2CC4();
    char *s;

    if (list->f4[0] != NULL) {
        Obj **p = list->f4;
        do {
            (*p)->vt->f28(*p);
            p++;
        } while (*p != NULL);
    }

    s = func_01EEFC44(func_01EEE12C());
    if (s != NULL && libc_strcmp(s, D_0019B6D8) == 0) {
        D_0016E39C = func_01EE91E0(page);
    }
}
