/* PAL SCES_532.85 near miss. BYTES 4/336 (2 words differ).
 * First differing words at +0x114, +0x11C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0074E088 nonmatching/pal/l00_multiplayer_menu/func_L00_0074E088.c --diff
 */
#include "common.h"
typedef struct Row Row;
typedef struct {
    u8 pad[36];
    void (*set)(Row *, s32, s32);
} Methods;
struct Row {
    u8 pad[88];
    Methods *vt;
};
typedef struct {
    u8 pad[0xb0];
    Row *rows[100];
    s32 flags;
    u8 gap[28];
    char *items[256];
    s32 count, top, selected;
} Menu;
extern void func_L00_00769E78(char *, s32, s32, Row *, f32);
extern void func_L00_0071F750(Menu *, s32, s32);
void func_L00_0074E088(Menu *m, s32 selection) {
    s32 i, n;
    s32 limit = m->count - 1;
    n = selection <= limit ? selection : limit;
    if (n < 0)
        n = 0;
    m->top = m->selected = n;
    if (m->top + 5 >= m->count) {
        s32 top = m->count - 6;
        if (top > limit)
            top = limit;
        if (top < 0)
            top = 0;
        m->top = top;
    }
    for (i = 0; i < 6; i++) {
        s32 idx = i + m->top;
        if (idx < m->count) {
            func_L00_00769E78(m->items[idx], 0, m->flags | 0x14, m->rows[i + 1], 1.0f);
            m->rows[i + 1]->vt->set(m->rows[i + 1], 4, 0);
        } else {
            m->rows[i + 1]->vt->set(m->rows[i + 1], 1, 0);
        }
    }
    func_L00_0071F750(m, m->selected - m->top + 1, 0);
}
