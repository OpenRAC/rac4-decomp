/* cflags: -fno-strict-aliasing */
#include "common.h"

/* Refreshes the lobby details panel: the selected game's settings, one layout per game mode,
 * then its player list. The caller is func_L00_00737760. */
typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    u8 _p24[4];
    void (*f28)(Item *, s32);
    u8 _p2C[0x64 - 0x2C];
    void (*f64)(Item *, u32);
    u8 _p68[0x80 - 0x68];
    void (*f80)(Item *, s32, char **);
    u8 _p84[0xA4 - 0x84];
    void (*fA4)(Item *, s32);
    s32 (*fA8)(Item *);
    u8 _pAC[0xE8 - 0xAC];
    void (*fE8)(Item *, s32);
    u8 _pEC[0x110 - 0xEC];
    void (*f110)(Item *, s32);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Lobby {
    u8 _p0[0x134];
    u8 name[16];
} Lobby;

typedef struct PlayerInfo {
    s32 x0[8];
    u8 x20[2];
    u8 x22;
    u8 x23;
    s32 x24[4];
} PlayerInfo;

typedef struct Player {
    char name[0x20];
    s32 id;
    PlayerInfo info;
    u8 _p58[0x124 - 0x58];
} Player;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x240 - 0x234];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    u8 _p268[4];
    Lobby *x26C;
    s32 x270;
    s32 x274;
    Player *x278;
    s32 x27C;
    s32 x280;
    s32 x284[16];
    u8 _p2C4[0x2E4 - 0x2C4];
    s32 x2E4;
    u8 _p2E8[0x2EE - 0x2E8];
    u8 x2EE[14];
    u8 _p2FC[0x304 - 0x2FC];
    s32 x304;
    s32 x308;
    s32 x30C;
    u8 _p310[4];
    s32 x314;
    s32 x318;
    u8 x31C;
    u8 x31D;
    u8 x31E;
    u8 x31F;
} Self;

typedef struct Profile {
    u8 _p0[0x48];
    s32 x48;
} Profile;

typedef struct Text2 {
    s32 v[2];
} Text2;

typedef struct Text3 {
    s32 v[3];
} Text3;

typedef struct Text4 {
    s32 v[4];
} Text4;

typedef struct Text8 {
    s32 v[8];
} Text8;

/* The panel's locals: the settings pass and the player list never live at the same time. */
typedef union Work {
    struct {
        s32 stats[0x11C];
        union {
            char buf[16];
            Text2 t2;
            Text3 t3;
        } a;
        union {
            Text2 t2;
            Text3 t3;
            Text4 t4;
        } b;
        union {
            Text2 t2;
            Text3 t3;
            Text4 t4;
        } c;
        union {
            Text3 t3;
            Text4 t4;
        } d;
        Text3 e;
    } set;
    struct {
        s32 stats[0x11C];
        Text8 weapons;
        Text4 vehicles;
    } icons;
    struct {
        char lines[16][22];
        char *rows[16];
        PlayerInfo info;
        s32 pad[3];
        char text[22];
    } list;
} Work;

typedef struct Handle {
    u8 _p0[0x1C];
    f32 x1C;
} Handle;

typedef struct ProfileRef {
    Profile *p;
} ProfileRef;

extern ProfileRef D_L00_002233A4;

extern u64 func_0012E370(void);
extern s64 func_0012FEB0(s64, s64);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011AB04(const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_L00_005C17B0(char *, const char *, s32);
extern s32 func_0045E038(s32);
extern Lobby *func_L00_0076F548(s32, s32);
extern Player *func_L00_0076FA90(s32, s32, s32 *);
extern s32 func_L00_00764330(s32);
extern s32 func_L00_00764B80(s32);
extern void func_L00_0070C368(void *);
extern void func_L00_0070C8C0(void *, Lobby *);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern Handle *func_L00_0069D9B8(s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);

extern Text8 D_L00_004BCB08;
extern Text4 D_002210C0;
extern const char D_002210D0[]; /* "%d %s {2}" */
extern const char D_002210E0[]; /* "%d %s" */

#define STAT(id) stat_of(w.set.stats, id)
#define TEXT(id) func_0045E038(id)
#define LABEL(item, id) (item)->vt->f28((item), TEXT(id))
#define VALUE(item, text) set_value((item), (const char *)(text))
/* The same, with the item read once before the text is looked up. */
#define SET(item, text) { Item *it = (item); it->vt->fE8(it, (s32)(text)); }
#define NUMBER(v) \
    func_0011D920(w.set.a.buf, "%u", v); \
    func_L00_005C17B0(w.set.a.buf, w.set.a.buf, func_0011AB04(w.set.a.buf))
#define CLEAR() func_0011A518(w.set.a.buf, 0, 10)
#define ON_OFF(on) ((on) ? TEXT(0xF3E) : TEXT(0xF3F))
#define TEXTS2(dst, tmp, a, b) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); dst = tmp
#define TEXTS3(dst, tmp, a, b, c) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); tmp.v[2] = TEXT(c); dst = tmp
#define TEXTS4(dst, tmp, a, b, c, d) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); tmp.v[2] = TEXT(c); tmp.v[3] = TEXT(d); dst = tmp

static inline void set_value(Item *item, const char *text)
{
    s32 value = (s32)text;

    item->vt->fE8(item, value);
}

static inline s32 stat_of(s32 *stats, s32 id)
{
    s32 key = func_L00_0070C410(id);

    return func_L00_0070C538(stats, key);
}

static inline s32 map_id(Self *s) { return s->x260; }
static inline Lobby *lobby_of(Self *s) { return s->x26C; }
static inline s32 player_count(Self *s) { return s->x270; }
static inline s32 game_slot(Self *s) { return s->x27C; }

void func_L00_00737AD0(Self *s, s32 force)
{
    Work w;
    s32 profile;
    s32 scratch; /* the timer kind for the settings, then the size of a player line */

    if (force == 0) {
        s32 now = (s32)func_0012FEB0(func_0012E370(), 0x24000);

        if (now <= s->x280 + 5000) {
            return;
        }
    }
    s->x280 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    profile = D_L00_002233A4.p->x48;
    s->x26C = func_L00_0076F548(profile, map_id(s));
    if (s->x26C != 0) {
        s32 mode;
        s32 n;
        s32 level;
        u8 *p;

        func_L00_0070C368(w.set.stats);
        func_L00_0070C8C0(w.set.stats, lobby_of(s));
        if (STAT(0x44) == 1) {
            s->items[30]->vt->f20(s->items[30], 3, 0);
        } else {
            s->items[30]->vt->f20(s->items[30], 4, 0);
        }
        s->x27C = STAT(3);
        p = &s->x26C->name[15];
        *p-- = 0;
        while (p > s->x26C->name && *p == ' ') {
            *p-- = 0;
        }
        {
            const char *name = (const char *)s->x26C->name;

            func_L00_005C17B0(w.set.a.buf, name, func_0011AB04(name));
            VALUE(s->items[0], w.set.a.buf);
        }
        SET(s->items[17], func_L00_00764330(game_slot(s)));
        mode = STAT(5);
        SET(s->items[18], func_L00_00764B80(mode));
        s->x2E4 = level = STAT(4);
        level += 30064;
        if (level <= 30064) {
            level = 30065;
        }
        s->items[4]->vt->f20(s->items[4], 2, 0);
        s->items[4]->vt->f110(s->items[4], level);
        VALUE(s->items[19], "");
        {
            Item *it = s->items[19];

            LABEL(it, 0x1607);
        }
        n = 20;
        if (mode != 0) {
            s32 value = STAT(0x43) * 5;

            LABEL(s->items[n], 0x3516);
            if (value == 0) {
                SET(s->items[n++], TEXT(0x1328));
            } else {
                CLEAR();
                NUMBER(value);
                SET(s->items[n++], w.set.a.buf);
            }
        }
        if (n < 30) {
            LABEL(s->items[n], 0x2EC5);
            if (STAT(0x3B) != 0) {
                if (STAT(0x3C) != 0) {
                    SET(s->items[n++], TEXT(0x311A));
                } else {
                    SET(s->items[n++], TEXT(0xF3E));
                }
            } else {
                SET(s->items[n++], TEXT(0xF3F));
            }
            if (n < 30) {
                s32 which = 2;
                s32 set;

                TEXTS3(w.set.a.t3, w.set.b.t3, 0xF2C, 0x3487, 0x3488);
                set = STAT(0x33);
                if (STAT(0x20)) {
                    which = set;
                }
                LABEL(s->items[n], 0x3486);
                VALUE(s->items[n], w.set.a.t3.v[which]);
                n++;
                if (n < 30) {
                    s32 on;

                    TEXTS2(w.set.a.t2, w.set.b.t2, 0xF3F, 0xF3E);
                    on = STAT(0x35);
                    LABEL(s->items[n], 0x341F);
                    VALUE(s->items[n], w.set.a.t2.v[on]);
                    n++;
                    if (n < 30) {
                        s32 on;

                        TEXTS2(w.set.a.t2, w.set.b.t2, 0xF3F, 0xF3E);
                        on = STAT(0x34);
                        LABEL(s->items[n], 0x3420);
                        VALUE(s->items[n], w.set.a.t2.v[on]);
                        n++;
                    }
                }
            }
        }
        if (mode == 0) {
            scratch = 0;
            if (STAT(0x31) != 0) {
                scratch = STAT(0x37) ? 1 : 2;
            }
            if (scratch != 2) {
                s32 minutes = STAT(0x40) * 5 + 5;

                NUMBER(minutes);
                LABEL(s->items[n], 0x3421);
                VALUE(s->items[n], w.set.a.buf);
                n++;
            }
            if (scratch != 1 && scratch != 2 && STAT(0x37) == 0) {
                CLEAR();
                NUMBER(STAT(8));
                LABEL(s->items[n], 0x2EE2);
                VALUE(s->items[n], w.set.a.buf);
                n++;
            }
            if (scratch != 2) {
                CLEAR();
                NUMBER(STAT(9));
                LABEL(s->items[n], 0x2EA4);
                VALUE(s->items[n], w.set.a.buf);
                n++;
            }
            CLEAR();
            NUMBER(STAT(10));
            LABEL(s->items[n], 0x2EA5);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            TEXTS2(w.set.b.t2, w.set.c.t2, 0x311B, 0x311C);
            LABEL(s->items[n], 0x311D);
            SET(s->items[n], w.set.b.t2.v[STAT(0x3D) ? 0 : 1]);
            n++;
            TEXTS3(w.set.d.t3, w.set.e, 0x1328, 0x311E, 0x311F);
            LABEL(s->items[n], 0x3120);
            VALUE(s->items[n], w.set.d.t3.v[scratch]);
        } else if (mode == 3) {
            CLEAR();
            NUMBER(STAT(8));
            LABEL(s->items[n], 0x2EC9);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            CLEAR();
            NUMBER(STAT(9));
            LABEL(s->items[n], 0x2ECA);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            LABEL(s->items[n], 0x2EC6);
            SET(s->items[n++], ON_OFF(STAT(0x36)));
            LABEL(s->items[n], 0x3122);
            SET(s->items[n++], ON_OFF(STAT(0x39)));
            CLEAR();
            NUMBER(STAT(10));
            LABEL(s->items[n], 0x3123);
            VALUE(s->items[n], w.set.a.buf);
        } else if (mode == 4) {
            s32 on;

            CLEAR();
            s->x308 = STAT(8);
            NUMBER(s->x308);
            LABEL(s->items[n], 0x2EC4);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            LABEL(s->items[n], 0x2ECB);
            TEXTS3(w.set.b.t3, w.set.c.t3, 0x3487, 0x3517, 0x3518);
            on = STAT(0x3F);
            VALUE(s->items[n], w.set.b.t3.v[on]);
            n++;
            TEXTS4(w.set.c.t4, w.set.d.t4, 0xF3F, 0x3513, 0xF2C, 0x3514);
            LABEL(s->items[n], 0x3519);
            SET(s->items[n++], w.set.c.t4.v[STAT(9) / 2]);
        } else if (mode == 1) {
            CLEAR();
            s->x30C = STAT(8);
            NUMBER(s->x30C);
            LABEL(s->items[n], 0x2EC1);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            LABEL(s->items[n], 0x2EC2);
            SET(s->items[n++], STAT(9) ? TEXT(0xF3F) : TEXT(0xF3E));
            LABEL(s->items[n], 0x2EC3);
            SET(s->items[n++], ON_OFF(STAT(10)));
            LABEL(s->items[n], 0x3121);
            SET(s->items[n++], ON_OFF(STAT(0x3E)));
        } else if (mode == 2) {
            s32 on;

            CLEAR();
            s->x308 = STAT(8);
            NUMBER(s->x308);
            LABEL(s->items[n], 0x2EC4);
            VALUE(s->items[n], w.set.a.buf);
            n++;
            TEXTS2(w.set.b.t2, w.set.c.t2, 0xF3F, 0xF3E);
            on = STAT(0x32);
            LABEL(s->items[n], 0x3512);
            VALUE(s->items[n], w.set.b.t2.v[on]);
            n++;
            s->x318 = STAT(0x36);
            LABEL(s->items[n], 0x2EC6);
            SET(s->items[n++], ON_OFF(s->x318));
        }
        {
            s32 i;

            w.icons.weapons = D_L00_004BCB08;
            for (i = 0; i < 8; i++) {
                if (STAT(w.icons.weapons.v[i]) != 0) {
                    s->items[5 + i]->vt->f64(s->items[5 + i], 0x70B6AB9E);
                } else {
                    s->items[5 + i]->vt->f64(s->items[5 + i], 0x80404040);
                }
            }
        }
        {
            s32 i;

            w.icons.vehicles = D_002210C0;
            for (i = 0; i < 4; i++) {
                if (STAT(w.icons.vehicles.v[i]) != 0) {
                    s->items[13 + i]->vt->f64(s->items[13 + i], 0x70B6AB9E);
                } else {
                    s->items[13 + i]->vt->f64(s->items[13 + i], 0x80404040);
                }
            }
        }
        s->x304 = 5;
        s->x314 = STAT(0x31);
        s->x31E = 0;
        s->x31C = 0;
        s->x31D = 0;
        s->x31F = 0;
        s->x274 = STAT(2);
        s->x2EE[0] = STAT(0x12) != 0;
        s->x2EE[1] = STAT(0x13) != 0;
        s->x2EE[2] = STAT(0x14) != 0;
        s->x2EE[3] = STAT(0x15) != 0;
        s->x2EE[4] = STAT(0x16) != 0;
        s->x2EE[5] = STAT(0x17) != 0;
        s->x2EE[6] = STAT(0x18) != 0;
        s->x2EE[13] = STAT(0x1D) != 0;
        func_L00_0070C3E0(w.set.stats, 2);
    }
    s->x278 = func_L00_0076FA90(profile, map_id(s), &s->x270);
    if (s->x278 != 0) {
        s32 i;
        s32 selected;
        s32 current;

        if (s->x270 > 16) {
            s->x270 = 16;
        }
        {
            s32 row;

            for (row = 0; row < 16; row++) {
                w.list.rows[row] = w.list.lines[row];
            }
        }
        selected = -1;
        {
            s32 row = s->items[2]->vt->fA8(s->items[2]);

            if (row != -1) {
                selected = s->x284[row];
            }
        }
        current = 0;
        for (i = 0; i < s->x270; i++) {
            Handle *handle;
            f32 scale;

            w.list.info = s->x278[i].info;
            func_0011A518(w.list.text, 0, sizeof(w.list.text));
            scratch = sizeof(w.list.lines[0]);
            if (w.list.info.x22 != 0) {
                func_0011D920(w.list.text, D_002210D0, i + 1, s->x278[i].name);
            } else {
                func_0011D920(w.list.text, D_002210E0, i + 1, s->x278[i].name);
            }
            scale = 1.0f;
            handle = func_L00_0069D9B8(s->x240 | 0x5A);
            if (handle != 0) {
                scale = handle->x1C;
            }
            func_L00_00764F88(w.list.lines[0] + i * scratch, w.list.text, 0, scale, func_L00_0069C148(s->x240 | 0x2A), 0.95f);
            s->x284[i] = s->x278[i].id;
            if (s->x284[i] == selected) {
                current = i;
            }
        }
        s->items[2]->vt->f80(s->items[2], player_count(s), w.list.rows);
        s->items[2]->vt->fA4(s->items[2], current);
    }
}
