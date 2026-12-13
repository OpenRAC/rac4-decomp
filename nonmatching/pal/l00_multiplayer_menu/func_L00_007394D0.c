/* PAL SCES_532.85 near miss. BYTES 25/2180 (12 words differ).
 * First differing words at +0x44C, +0x450, +0x454, +0x458.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_007394D0 nonmatching/pal/l00_multiplayer_menu/func_L00_007394D0.c --diff
 */
#include "common.h"
typedef struct Widget W;
typedef struct {
    u8 pad[32];
    void (*show)(W *, int, int);
    u8 a[32];
    u32 (*flags)(W *);
    u8 b[0x34];
    void (*clear)(W *);
    void (*items)(W *, int, const char **);
    int x;
    void (*scroll)(W *, int);
    int (*count)(W *);
    int (*pos)(W *);
    int (*limit)(W *);
    u8 c[12];
    void (*select)(W *, int);
    int (*selection)(W *);
    u8 d[0x3c];
    void (*title)(W *, const char *);
    u8 e[0x24];
    void (*icon)(W *, int);
} Ops;
struct Widget {
    u8 pad[0x58];
    Ops *v;
};
typedef struct {
    u8 a[0xa0];
    int type;
    u8 b[12];
    W *w[96];
    int focus;
    u8 c[12];
    int id;
    u8 d[0x1c];
    u8 settings[0x465];
    u8 enabled, pending;
    u8 e[9];
    int ids[190], owners[190], labels[190], kinds[190], icons[190];
} Menu;
typedef struct {
    u8 a[0x260];
    int id, owner, mode;
} Choice;
typedef struct {
    u8 a[0xa4];
    Choice *choice;
    u8 b[0x70];
    int next;
} Root;
extern Root *D_00220DD4;
extern u8 D_00172443;
extern char D_00221150[];
extern void func_L00_00739D78(Menu *);
extern void func_L00_00769968(int, int, int, int, int, int, int, int);
extern int func_L00_007697C0(int);
extern void func_L00_0071F750(Menu *, int, int);
extern int func_L00_0071F3B8(Menu *, int);
extern void func_L00_0073A5E0(Menu *);
extern void func_L00_0070FA00(int, int, int, int);
extern const char *func_0045E850(int);
extern int func_L00_00710CD8(u8 *);
extern const char *func_L00_00769340(int);
extern void func_L00_0071F8B0(Menu *, u32);
int func_L00_007394D0(Menu *m, int key) {
    Root *root = D_00220DD4;
    int pos, count, limit, r, i, kind, icon;
    func_L00_00739D78(m);
    pos = m->w[10]->v->pos(m->w[10]);
    count = m->w[10]->v->count(m->w[10]);
    limit = m->w[10]->v->limit(m->w[10]);
    func_L00_00769968(pos, count, limit, m->id | 24, m->id | 25, m->id | 23, m->id | 22, m->id | 20);
    if (m->focus == 10 && key == 3) {

        func_L00_007697C0(131);
        func_L00_0071F750(m, 9, 0);

        return 1;
    }
    if (m->focus == 9 && key == 4) {
        if (m->w[10]->v->limit(m->w[10]) > 0) {
            func_L00_007697C0(130);
            func_L00_0071F750(m, 10, 0);
        }
        return 1;
    }
    if (m->focus == 4 && key == 1) {

        func_L00_007697C0(5);
        func_L00_0071F750(m, 9, 0);

        return 1;
    }
    if (m->focus == 9 && key == 2) {

        func_L00_007697C0(5);
        func_L00_0071F750(m, 4, 0);

        return 1;
    }
    r = func_L00_0071F3B8(m, key);
    if (r)
        m->w[11]->v->select(m->w[11], m->w[10]->v->selection(m->w[10]));
    func_L00_0073A5E0(m);
    if (r == 1)
        return 1;
    if (key == 5) {
        if (m->focus == 16 || m->focus == 17) {
            m->w[4]->v->show(m->w[4], 4, 0);
            m->w[5]->v->show(m->w[5], 4, 0);
            m->w[6]->v->show(m->w[6], 4, 0);
            m->w[7]->v->show(m->w[7], 4, 0);
            m->w[8]->v->show(m->w[8], 4, 0);
            m->w[9]->v->show(m->w[9], 4, 0);
            m->w[10]->v->show(m->w[10], 4, 0);
            m->w[16]->v->show(m->w[16], 3, 0);
            m->w[17]->v->show(m->w[17], 3, 0);
            func_L00_0071F750(m, 10, 0);
        } else {
            root->next = 42;
            if (m->type == 27)
                func_L00_007697C0(49);
        }
        return 1;
    }
    if (key == 7) {
        if (m->focus == 10) {
            m->w[4]->v->show(m->w[4], 2, 0);
            m->w[5]->v->show(m->w[5], 2, 0);
            m->w[6]->v->show(m->w[6], 2, 0);
            m->w[7]->v->show(m->w[7], 2, 0);
            m->w[8]->v->show(m->w[8], 2, 0);
            m->w[9]->v->show(m->w[9], 2, 0);
            m->w[10]->v->show(m->w[10], 2, 0);
            m->w[16]->v->show(m->w[16], 4, 0);
            if (m->enabled)
                m->w[17]->v->show(m->w[17], 3, 0);
            else
                m->w[17]->v->show(m->w[17], 4, 0);
            func_L00_0071F750(m, 16, 0);
            func_L00_007697C0(133);
        } else if (m->focus == 16) {
            int i, id, owner;
            func_L00_007697C0(137);
            i = m->w[10]->v->selection(m->w[10]);
            if (i >= 0) {
                id = m->ids[i];
                if (id >= 0) {
                    owner = m->owners[i];
                    {
                        Choice *choice = root->choice;
                        choice->mode = D_00172443 ? 4 : 0;
                        choice->owner = owner;
                        choice->id = id;
                    }
                    func_L00_007697C0(51);
                    root->next = 16;
                    return 1;
                }
            }
        } else if (m->focus == 17) {
            int i, id, owner;
            func_L00_007697C0(136);
            i = m->w[10]->v->selection(m->w[10]);
            if (i >= 0) {
                id = m->ids[i];
                owner = m->owners[i];
                if (id != -1 && owner != -1)
                    func_L00_0070FA00(owner, id, 0, 0);
                return 1;
            }
        } else if (m->focus == 9) {
            const char *item[1];
            func_L00_007697C0(132);
            item[0] = func_0045E850(0x1008);
            item[0] = func_0045E850(0x1008);
            m->w[10]->v->items(m->w[10], 1, item);
            m->w[10]->v->show(m->w[10], 3, 0);
            m->w[11]->v->clear(m->w[11]);
            m->w[11]->v->show(m->w[11], 3, 0);
            func_L00_00710CD8(m->settings);
            m->enabled = m->w[8]->v->selection(m->w[8]) == 1;
            m->pending = 1;
        }
    }
    if (m->focus == 10) {
        i = m->w[10]->v->selection(m->w[10]);
        m->w[11]->v->scroll(m->w[11], m->w[10]->v->pos(m->w[10]));
        m->w[12]->v->title(m->w[12], func_L00_00769340(m->labels[i]));
        {
            const char *names[5] = {func_0045E850(0x2ea1), func_0045E850(0x2ec7), func_0045E850(0x2ec8),
                                    func_0045E850(0x10e2), func_0045E850(0x2ea2)};
            kind = m->kinds[i];
            if (kind == -1)
                m->w[13]->v->title(m->w[13], D_00221150);
            else if (kind == 0)
                m->w[13]->v->title(m->w[13], names[0]);
            else if (kind == 3)
                m->w[13]->v->title(m->w[13], names[1]);
            else if (kind == 4)
                m->w[13]->v->title(m->w[13], names[2]);
            else if (kind == 1)
                m->w[13]->v->title(m->w[13], names[3]);
            else if (kind == 2)
                m->w[13]->v->title(m->w[13], names[4]);
        }
        if (m->icons[i] == -1) {
            m->w[14]->v->title(m->w[14], D_00221150);
            m->w[15]->v->show(m->w[15], 1, 0);
        } else {
            icon = m->icons[i] + 0x7570;
            if (icon <= 0x7570)
                icon = 0x7571;
            m->w[15]->v->show(m->w[15], 2, 0);
            m->w[15]->v->icon(m->w[15], icon);
        }
    } else if (m->focus != 16 && m->focus != 17) {
        m->w[12]->v->title(m->w[12], D_00221150);
        m->w[13]->v->title(m->w[13], D_00221150);
        m->w[14]->v->title(m->w[14], D_00221150);
        m->w[15]->v->show(m->w[15], 1, 0);
    }
    if (m->focus != -1)
        func_L00_0071F8B0(m, m->w[m->focus]->v->flags(m->w[m->focus]));
    else
        func_L00_0071F8B0(m, 0xffffffffU);
    return 0;
}
