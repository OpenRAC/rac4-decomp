/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. SIZE ours 404 / disc 412. BYTES 71/412 including the unmatched tail.
 * First differing words at +0x58, +0x5C, +0xAC, +0xBC.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0071D6E8 nonmatching/pal/l00_multiplayer_menu/func_L00_0071D6E8.c --diff
 */
#include "common.h"
typedef struct Menu Menu;
typedef struct Window Window;
typedef struct {
    u8 pad[312];
    void (*tick)(Menu *);
} MenuOps;
typedef struct {
    u8 pad[320];
    void (*close)(Window *);
    u8 a[28];
    void (*release)(Window *);
} WindowOps;
struct Menu {
    u8 a[88];
    MenuOps *ops;
    u8 b[172];
    Window *current;
    int pending;
    u8 c[8];
    int selection, pad, id;
};
struct Window {
    u8 a[12];
    Window *parent;
    u8 b[72];
    WindowOps *ops;
    u8 c[76], type, flag;
};
extern struct {
    int a, b, state, c, enabled;
} D_001719C8;
extern void func_L00_0071FB60(Window *);
extern void func_L00_0071D280(Menu *);
extern void func_0015A080(void);
extern void func_00506B70(int);
extern void func_00465338(int);
extern void func_L00_0071FB68(Window *);
void func_L00_0071D6E8(Menu *m, int id, int (*poll)(void)) {
    Window *old = NULL, *w, *cur;
    int stop;
    func_L00_0071FB60(m->current);
    m->id = id;
    if (m->current && m->current->type == 1)
        old = m->current;
    func_L00_0071D280(m);
    stop = 0;
    do {
        func_0015A080();
        if (poll)
            stop = poll();
        if (stop)
            break;
        m->ops->tick(m);
        func_L00_0071D280(m);
        cur = NULL;
        if (m->current && m->current->type == 1)
            cur = m->current;
    } while (cur != old);
    if (stop) {
        w = NULL;
        if (m->current && m->current->type == 1)
            w = m->current;
        if (w) {
            if (m->current->flag == 1)
                func_00506B70(4);
            w->ops->close(w);
            if (m->current->flag == 1)
                func_00506B70(0);
            w->ops->release(w);
            m->current = m->current->parent;
            m->selection = -1;
            m->pending = 0;
        }
    }
    if (D_001719C8.state == 2 && D_001719C8.enabled)
        func_00465338(5);
    func_L00_0071FB68(m->current);
}
