/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 38/400 (13 words differ).
 * First differing words at +0xCC, +0xE0, +0xE4, +0xE8.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EE8B88 nonmatching/pal/net/func_01EE8B88.c --diff
 */
#include "common.h"
typedef struct {
    u32 kind;
    int value;
} Event;
typedef struct {
    u8 pad[20];
    u8 *ctx;
} Handler;
typedef struct Obj Obj;
typedef struct {
    u8 pad[24];
    int (*test)(Obj *, int);
    u8 gap[8];
    void (*run)(Obj *, int, u8 *, Handler *, Event *);
} Methods;
struct Obj {
    Methods *ops;
};
extern int func_01EF2CC4(void);
extern u8 *D_001BD344;
extern void func_01EE8220(u8 *, int);
extern void func_01EE955C(u8 *, int);
extern char D_0019B4E0[];
extern void func_01F0C090(char *, int);
void func_01EE8B88(u8 *ctx, int arg) {
    int i, j;
    Obj **list = (Obj **)func_01EF2CC4();
    for (i = 0; i < 128 && list[i]; i++) {
        Obj *o = list[i];
        if (o->ops->test(o, arg)) {
            Event events[2];
            int k;
            for (k = 0; k < 2; k++) {
                Event *p = &events[k];
                p->kind = 0;
                p->value = 0;
            }
            {
                u8 *data = *(u8 **)(ctx + 0x6358) + 8;
                u8 **slot = &D_001BD344;
                *slot = ctx;
                o->ops->run(o, arg, data, (Handler *)((u8 *)slot - 20), events);
            }
            for (j = 0; j < 2; j++) {
                switch (events[j].kind) {
                case 0:
                    break;
                case 1:
                    func_01EE8220(ctx, events[j].value);
                    break;
                case 2:
                    func_01EE8220(ctx, events[j].value);
                    break;
                case 3:
                    func_01EE955C(ctx, 1);
                    break;
                default:
                    func_01F0C090(D_0019B4E0, 0x84e);
                    break;
                }
            }
            break;
        }
    }
}
