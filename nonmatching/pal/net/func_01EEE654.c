/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 85/1592 (42 words differ).
 * First differing words at +0xCC, +0xD0, +0xD4, +0xDC.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EEE654 nonmatching/pal/net/func_01EEE654.c --diff
 */
#include "common.h"
typedef struct {
    void *a, *b, *c, *d, *e;
} Table;
typedef struct {
    u8 *name;
    Table *a, *b;
    int mode;
    u8 *src, *cfg;
    int x, y, z;
} Args;
typedef struct {
    char name[64];
    int id;
    char text[256];
    int valid;
} Info;
typedef struct {
    u8 pad[24];
    int active, flag, x, y, z;
    u8 pad2[0x4C];
    void *first;
    Table table;
    u8 pad3[20];
    void *a, *b, *c;
    int d, e;
    u8 buf[0x3000];
    int i, j, k;
    void *m, *n;
    int option, q, r;
    void *last;
} State;
extern State *D_0016E4B0;
extern char D_0019C480[], D_0019C490[], D_0019C498[], D_0019C4A8[], D_0019C4B8[], D_0019C4C0[];
extern void func_01EEE51C(void), func_01EEE558(void);
extern void func_01EED528(int), func_01F0C090(char *, int), func_01EEE0BC(State *), func_01F0BFDC(int),
    func_01EEFE4C(State *), func_01EEEC8C(s32, Table *), func_01EEE588(u8 *, u8 *);
extern State *func_01EF04A4(void *, int, int, int, char *), *func_01EEE12C(void);
extern void *func_0011A518(void *, int, int), *func_01F07100(void), *func_01F042B8(int), *func_01EE5B64(int),
    *func_01F0845C(int), *func_01EF0B3C(int);
extern int func_01F09F0C(int), func_01EEDAA8(Info *, char *), func_0011D920(char *, char *, ...),
    func_01EED598(void), func_01EEF074(State *, u8 *);
extern void func_01EE4DD8(void (*)(void)), func_01EE4DE4(void (*)(void)), func_01EEDA60(Info *),
    func_01F074CC(void *, void *), func_01EEF8F4(State *), func_01F042F4(void *), func_01F09F48(void *);
extern void func_01EE5CF0(void *, char *, int, int),
    func_01F085A8(void *, char *, int, int, int, void *, void *, int), func_01EF2E24(void),
    func_01EEF16C(State *), func_01EEF83C(State *), func_01EF0ADC(void *, int), func_01EED628(void *, int),
    func_01EED7A8(void *), func_01EEEE20(State *);
State *func_01EEE654(Args *p) {
    Info info;
    char buf[272];
    Table *a;
    State *s;
    void *obj;
    int id;
    func_01EED528(0);
    D_0016E4B0 = func_01EF04A4(p->a->c, 0x3140, 0, 0, D_0019C490);
    if (!D_0016E4B0)
        func_01F0C090(D_0019C480, 0x134);
    a = p->a;
    if (!a || !a->a || !a->b || !a->c || !a->d || !a->e)
        func_01F0C090(D_0019C480, 0x13B);
    func_01EEE0BC(D_0016E4B0);
    D_0016E4B0->first = p->a->a;
    {
        void *aa = p->a->a, *bb = p->a->b, *cc = p->a->c, *dd = p->a->d, *ee = p->a->e;
        D_0016E4B0->table.a = aa;
        D_0016E4B0->table.d = dd;
        D_0016E4B0->table.c = cc;
        D_0016E4B0->table.b = bb;
        D_0016E4B0->table.e = ee;
    }
    func_01F0BFDC(p->x);
    func_01EEFE4C(D_0016E4B0);
    if (p->b->c != p->a->c)
        func_01F0C090(D_0019C480, 0x153);
    p->b->c = p->a->c;
    func_01EEEC8C((s32)D_0016E4B0, p->b);
    D_0016E4B0->k = 0;
    D_0016E4B0->i = 0;
    func_0011A518(D_0016E4B0->buf, 0, 0x3000);
    D_0016E4B0->d = 0;
    D_0016E4B0->e = 0;
    D_0016E4B0->j = 0;
    if (!p->name)
        func_01F0C090(D_0019C480, 0x163);
    func_01EEE588((u8 *)D_0016E4B0, p->name);
    func_01EE4DD8(func_01EEE51C);
    func_01EE4DE4(func_01EEE558);
    func_01EEDA60(&info);
    switch (p->mode) {
    case 1:
        func_01EEDAA8(&info, D_0019C498);
        if (!info.valid)
            func_01F0C090(D_0019C4A8, 0x23);
        if (!info.valid)
            func_01F0C090(D_0019C4A8, 0x2D);
        id = info.id;
        if (!info.valid)
            func_01F0C090(D_0019C4A8, 0x37);
        func_0011D920(buf, D_0019C4B8, info.name, id, info.text);
        break;
    case 2:
        if (!p->cfg)
            func_01F0C090(D_0019C480, 0x183);
        func_0011D920(buf, D_0019C4C0, p->cfg + 0x280);
        break;
    case 3:
        func_0011D920(buf, D_0019C4B8, p->src, *(int *)(p->src + 0x204), p->src + 0x101);
        break;
    default:
        func_01F0C090(D_0019C480, 0x190);
    }
    func_01F074CC(func_01F07100(), D_0016E4B0->table.c);
    func_01EEF8F4(D_0016E4B0);
    s = D_0016E4B0;
    s->a = NULL;
    s->b = NULL;
    s->c = NULL;
    obj = func_01F042B8(0x204);
    func_01F042F4(obj);
    s->m = obj;
    if (D_0016E4B0->option) {
        s = D_0016E4B0;
        obj = (void *)func_01F09F0C(0x28);
        func_01F09F48(obj);
        s->n = obj;
        if (!D_0016E4B0->n)
            func_01F0C090(D_0019C480, 0x1A0);
    }
    if (!D_0016E4B0->m)
        func_01F0C090(D_0019C480, 0x1AC);
    s = D_0016E4B0;
    obj = func_01EE5B64(0x637C);
    func_01EE5CF0(obj, buf, 0, -1);
    s->a = obj;
    if (!D_0016E4B0->a)
        func_01F0C090(D_0019C480, 0x1B4);
    if (func_01EED598())
        return NULL;
    s = D_0016E4B0;
    obj = func_01EE5B64(0x637C);
    func_01EE5CF0(obj, NULL, 1, -1);
    s->b = obj;
    if (!D_0016E4B0->b)
        func_01F0C090(D_0019C480, 0x1C4);
    if (D_0016E4B0->option) {
        s = D_0016E4B0;
        obj = func_01F0845C(0x8CD8);
        func_01F085A8(obj, buf, 0, 0, 0, D_0016E4B0->a, D_0016E4B0->table.c, p->z);
        s->c = obj;
        if (!D_0016E4B0->c)
            func_01F0C090(D_0019C480, 0x1C9);
    }
    func_01EF2E24();
    func_01EEF16C(D_0016E4B0);
    D_0016E4B0->active = 1;
    D_0016E4B0->x = 0;
    D_0016E4B0->y = 0;
    D_0016E4B0->z = 0;
    func_01EEF83C(D_0016E4B0);
    s = D_0016E4B0;
    obj = func_01EF0B3C(16);
    func_01EF0ADC(obj, 0);
    s->last = obj;
    func_01EED628(D_0016E4B0->table.b, p->y);
    func_01EED7A8(D_0016E4B0->table.b);
    switch (p->mode) {
    case 1:
    case 3:
        break;
    case 2:
        if (!func_01EEF074(func_01EEE12C(), p->cfg)) {
            func_01EEEE20(func_01EEE12C());
            D_0016E4B0 = NULL;
        }
        break;
    default:
        func_01F0C090(D_0019C480, 0x1F5);
    }
    return D_0016E4B0;
}
