/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    union {
        u64 all;
        struct {
            u8 f30;
            u8 pad31;
            s16 f32;
            u16 f34;
        } s;
    } f30;
    u8 pad38[0x64 - 0x38];
    u8 f64;
    u8 f65;
    u8 pad66;
    u8 f67;
    u8 pad68[0x74 - 0x68];
    s16 f74;
    u8 pad76[0x98 - 0x76];
    s32 f98;
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    void *fAC;
    u8 padB0[8];
    struct Moby *fB8;
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

/* Handlers registered for a class of object. */
typedef struct Handler {
    f32 (*f0)(Moby *);
    void (*f4)(Moby *);
    void (*f8)(Moby *);
} Handler;

typedef struct Spawner {
    s32 (*f0)(vu0_q, s32);
    u8 pad04[8];
    void (*fC)(Moby *, s32);
    void (*f10)(Moby *, s32);
} Spawner;

typedef struct Notifier {
    u8 pad00[0x18];
    void (*f18)(void);
} Notifier;

typedef struct Side {
    f32 f0;
    u8 pad04[0xC];
    s32 f10;
    u8 pad14[0x14];
    f32 f28;
    u8 pad2C[0x4C];
    s32 f78;
} Side;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 fC;
    s16 f10;
    s16 f12;
    u8 pad14[8];
    f32 f1C;
} Lamp;

typedef struct Link {
    u8 pad00[0x40];
    s32 f40;
} Link;

typedef struct Turret {
    u8 pad00[0x324];
    s32 f324;
    u8 pad328[0x18];
    f32 f340;
    u8 pad344[8];
    f32 f34C;
} Turret;

typedef struct Health {
    f32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
} Health;

typedef struct Door {
    u8 pad00[0x2D0];
    s32 f2D0;
    u8 pad2D4[0x14];
    s32 f2E8;
} Door;

typedef struct Vars {
    f32 f0;
    s32 f4;
    u8 pad08[4];
    Moby *core;
    Handler *progress_methods;
    f32 f14;
    f32 f18;
    s32 f1C;
    Moby *lamp;
    Moby *f24;
    Moby *defense_a;
    Moby *defense_b;
    u8 pad30[0x2B0 - 0x30];
    f32 f2B0;
    f32 f2B4;
    s32 f2B8;
    s32 f2BC;
    Moby *extra_a;
    Moby *extra_b;
    f32 f2C8;
    f32 f2CC;
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 spawned_flags;
    u8 f2DD;
    u8 f2DE;
    u8 pad2DF;
    s32 spawn_step;
    u8 team;
    u8 f2E5;
    u8 counted_team;
    u8 is_home_point;
    u8 f2E8;
    u8 f2E9;
    u8 f2EA;
    u8 f2EB;
    s32 f2EC;
    s32 volume_slot;
    s32 spawner_index;
    s32 f2F8;
    s32 restore_timer;
} Vars;

typedef struct Opts {
    u8 pad00[9];
    s8 f09;
    s8 f0A;
    u8 pad0B[2];
    s8 f0D;
    u8 pad0E[8];
    s8 f16;
    u8 pad17[0xC];
    s8 f23;
    u8 pad24[6];
    u8 f2A;
    u8 pad2B[4];
    s8 f2F;
    u8 pad30[0x10];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
} Opts;

typedef struct Spots {
    u8 pad00[0x180];
    s32 f180[2];
} Spots;

typedef struct Tbl {
    u8 pad00[0x64];
    s32 f64;
    s32 f68;
    u8 pad6C[0x490 - 0x6C];
    u8 a490[0x580 - 0x490];
    u16 a580[10];
    u8 a594[10];
    u8 a59E[10];
    u8 a5A8[0x5DC - 0x5A8];
    s16 a5DC[10];
    u8 a5F0[12];
    f32 a5FC[(0x658 - 0x5FC) / 4];
    Spots *f658;
} Tbl;

typedef struct Player Player;

typedef struct PlayerVTable {
    u8 pad00[0x4C];
    s32 (*f4C)(Player *);
} PlayerVTable;

struct Player {
    u8 pad00[0x14];
    PlayerVTable *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x2EF4 - 0xB0];
    s32 f2EF4;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 f2FEA;
    u8 pad2FEB[0x31F0 - 0x2FEB];
};

typedef struct Hero {
    u8 pad00[0x2EC];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 f25CC;
} Hero;

typedef struct Options {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0xA2];
    u8 aA8[0x20];
} Options;

typedef struct Stat {
    u16 count;
    u16 pad2;
    u32 f4;
    u32 f8;
} Stat;

typedef struct Colors {
    s32 f0;
    s32 f4;
} Colors;

extern vu0_q D_L01_002220B0[];
vu0_q *D_L01_002220C0[1] = {D_L01_002220B0};
void *D_L01_002220C4 = 0;
void *D_L01_002220C8 = 0;
Spawner *D_L01_002220CC = 0;
void *D_L01_002220D0 = 0;

extern Opts *match_rules[1];
extern Moby *D_002214F4;
extern Moby *D_L01_00222E30;
extern Tbl D_00354630;
extern s32 D_0021EE54[1];
extern s32 D_002204B0;
extern Hero *D_003367B8[10];
extern Player D_00339500[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 current_level;
extern u32 D_0021DAF0;
extern Options D_00171DB8;
extern Stat message_records[];
extern s32 D_00172434[];
extern Colors D_L01_003BDDC8[];

extern s32 func_00453CE8(void *);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 func_0045E168(s16, s16, s32);
extern s32 func_0045E850(s32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0046C6B0(void *);
extern void *func_0046DD08(s32, s32, s32);
extern void func_00474368(void *, u8, s32);
extern void *func_00476F70(void *);
extern void func_0047C2F0(void *, void *);
extern void func_00497908__pal(s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void func_004E29B8(void *, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_0053E0A0(void *, u32, u16, s32);
extern s32 func_L01_004CCA50(void *);
extern void func_L01_005AC970(void *, s32, s32);
extern void func_L01_005DBEC8(s32, s32, s32);
extern s32 func_L01_005DC178(s32);
extern Moby *func_L01_00482A08(void *, s32, s32, f32, f32);
extern void func_L01_004CDAF0(void *);
extern void func_L01_004CDE18(void *);
extern void func_L01_004CE020(void *);
extern s32 func_L01_004CE130(void *);
extern void func_L01_004D01E8(void *);
extern void func_L01_004D0440(void *);
extern s32 func_L01_004D0CF8(void *);
extern s32 func_L01_004D0DA8(void *);
extern void func_L01_004D1268(void *, s32);
extern void func_L01_004D15D8(void *);
extern void func_L01_004D1790(void *);
extern void func_L01_004D1CC8(void *);
extern void func_L01_004D4C58(void *);
extern void func_L01_004D5098(void *, f32);
extern void func_L01_00572880(s16, s32);
extern void func_L01_0058A700(void *, s32);
extern s32 func_L01_0058A760(void *);
extern void func_L01_005A45A0(void *, void *, s32, s32, f32);
extern s32 func_L01_0062B6C0(s32, void *);
extern void *func_L01_006B3F70(void *);
extern s32 func_L01_006B9310(void *, s32, s32);

#define IS_HIDDEN(m) (((m)->f30.all & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23) || (m)->f98 != 0)

static __inline__ void show(Moby *m) {
    m->f30.s.f34 &= 0xFFBE;
    m->f30.s.f34 |= m->f24->f44 & 0x1000;
    m->f98 = m->f24->f10;
}

static __inline__ void hide(Moby *m) {
    m->f98 = 0;
    m->f30.s.f34 = (m->f30.s.f34 | 0x41) & 0xEFFF;
    func_004E29B8(m, 1);
}

static __inline__ s32 first_time(Moby *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

#define IS_GUN(m) ((m)->fBC == 0x1A63 || (m)->fBC == 0x2555 || (m)->fBC == 0x2556)

#define IS_LAUNCHER(m) ((m)->fBC == 0x20C7 || (m)->fBC == 0x2107 || (m)->fBC == 0x2557)

static __inline__ void count_up(s32 index) {
    if (message_records[index].count <= 0xFFFE) {
        message_records[index].count++;
    }
}

static __inline__ void record(s32 index) {
    Stat *e = &message_records[index];
    u32 v;

    if (e->count <= 0xFFFE) {
        e->count++;
    }
    v = D_0021DAF0;
    if (e->f4 < v) {
        e->f4 = v;
    }
    e->f8 = e->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

static __inline__ void attach_lamp(Moby *moby, Vars *vars) {
    vars->lamp = func_0046C1F0(0xE49, 0x30);
    vars->lamp->fB8 = moby;
    vars->lamp->f10 = vu0_turn(*D_L01_002220C0[0], moby->fC0);
    vars->lamp->f10 = vu0_add_xyz(vars->lamp->f10, moby->f10);
    vars->lamp->fF0 = moby->fF0;
    vars->lamp->f30.s.f30 = 0xFF;
}

/* Runs the capture point: sets up its parts, then each frame its turrets, doors, team colours and prompts. */
void func_L01_004CE208(Moby *moby) {
    Vars *vars = moby->fAC;

    if (vars == NULL) {
        if (moby->f20 == 0) {
            moby->f20++;
        }
        return;
    }
    if (vars->f2E9 != 0 && vars->progress_methods != NULL) {
        if (vars->progress_methods->f0 != NULL && vars->progress_methods->f0(vars->core) < 1.0f && func_L01_0062B6C0(1, moby) == 0) {
            func_004E2EF0(1, 4, moby);
        } else if (vars->progress_methods != NULL && vars->progress_methods->f0 != NULL && vars->progress_methods->f0(vars->core) >= 1.0f &&
                   func_L01_0062B6C0(1, moby) != 0) {
            sound_stop_by_index(1, moby);
        }
    }
    switch (moby->f20) {
    case 0:
        if (D_0021EE54[0] != 1) {
            s32 done = 0;
            s32 flag;
            Notifier *n;

            if (func_L01_0058A760(moby) != 0) {
                vars->f0 = 1.0f;
                done = 1;
                n = func_0046DD08(0x2682, 0, 0x28);
                if (n != NULL && n->f18 != NULL) {
                    n->f18();
                }
            }
            moby->f30.s.f30 = 0xFF;
            moby->f9C |= 1;
            flag = 0;
            if (!done) {
                flag = vars->f2E8 != 0;
            }
            vars->core = func_L01_00482A08(moby, vars->f4, flag, 3.5f, vars->f0);
            if (vars->f2E9 != 0) {
                Lamp *lamp;

                attach_lamp(moby, vars);
                lamp = vars->lamp->fAC;
                lamp->f10 = 4;
                lamp->f12 = 2;
                lamp->fC = vars->f0;
            }
            if (vars->core == NULL) {
                func_00474368(moby, 2, -1);
                return;
            }
            vars->progress_methods = func_0046DD08(vars->core->fBC, 5, 0x10);
        } else {
            if (D_L01_002220C4 == NULL) {
                D_L01_002220C4 = func_0046DD08(0x1388, 0, 4);
            }
            if (D_L01_002220C8 == NULL) {
                D_L01_002220C8 = func_0046DD08(0x15EE, 0, 4);
            }
            if (D_L01_002220CC == NULL) {
                D_L01_002220CC = func_0046DD08(0x261E, 0, 0x14);
            }
            if (D_L01_002220D0 == NULL) {
                D_L01_002220D0 = func_0046DD08(0x2628, 0, 0x20);
            }
            if ((u8)match_rules[0]->f09 == 0) {
                func_L01_004CDAF0(moby);
                if ((u8)match_rules[0]->f2F == 0 && vars->spawner_index != -1) {
                    Moby *p = D_002214F4 + vars->spawner_index;

                    if (p != NULL && p->fBC == 0x261E && D_L01_002220CC != NULL && D_L01_002220CC->fC != NULL) {
                        D_L01_002220CC->fC(p, 0x261F);
                    }
                }
                func_0046C6B0(moby);
                return;
            }
            func_L01_006B9310(moby, -1, 1);
            vars->f2D8 = D_002204B0;
            vars->f2DD = match_rules[0]->f23 != 0;
            if (match_rules[0]->f2A == 1) {
                moby->f74 = 1;
                moby->f9C = 0;
            } else {
                moby->f9C = 1;
            }
        }
        vars->f24 = func_0046C1F0(0x20BB, 0x80);
        func_0047C2F0(vars->f24, moby);
        moby->f30.s.f34 &= 0xFFBF;
        if (D_0021EE54[0] == 1) {
            Lamp *lamp;

            moby->f30.s.f30 = 0xFF;
            moby->f30.s.f32 = 0xFF;
            moby->f64 = 0xF;
            moby->f65 = 0x1E;
            attach_lamp(moby, vars);
            lamp = vars->lamp->fAC;
            lamp->f10 = 10;
            lamp->f12 = 10;
            lamp->fC = vars->f0;
            vars->restore_timer = 0;
            if (vars->spawner_index <= 0) {
                if (D_L01_002220CC != NULL && D_L01_002220CC->f0 != NULL) {
                    Moby *found = (Moby *)D_L01_002220CC->f0(moby->f10, func_L01_004CCA50(moby));

                    if (found != NULL) {
                        Moby *p;
                        s32 n;

                        for (p = D_002214F4, n = 0; p != D_L01_00222E30; n++, p++) {
                            if (p == found) {
                                Link *link = p->fAC;

                                if (link != NULL && link->f40 == func_L01_004CCA50(moby)) {
                                    vars->spawner_index = n;
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                Moby *p = D_002214F4 + vars->spawner_index;

                if (p != NULL && p->fBC == 0x261E) {
                    Link *link = p->fAC;

                    if (link != NULL) {
                        link->f40 = func_L01_004CCA50(moby);
                    }
                }
            }
            func_L01_004CDAF0(moby);
            if ((u8)match_rules[0]->f2F == 0 && vars->spawner_index != -1) {
                Moby *p = D_002214F4 + vars->spawner_index;

                if (p != NULL && p->fBC == 0x261E && D_L01_002220CC != NULL && D_L01_002220CC->fC != NULL) {
                    D_L01_002220CC->fC(p, 0x261F);
                }
            }
            if (vars->volume_slot == -1) {
                vars->volume_slot = func_L01_004D0CF8(moby);
            }
            vars->team = 10;
            vars->f2E5 = 10;
            vars->counted_team = 10;
            if (match_rules[0]->f23 != 0) {
                func_L01_004D15D8(moby);
            }
            if (match_rules[0]->f0A != 0) {
                {
                s32 i;

                for (i = 0; i < 2; i++) {
                    if (D_00354630.f658->f180[i] != -1 && moby == D_002214F4 + D_00354630.f658->f180[i]) {
                        vars->is_home_point = 1;
                        vars->team = vars->f2E5 = vars->counted_team = i;
                        D_00354630.a5F0[i] = 1;
                    }
                }
                }
            }
        }
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (D_0021EE54[0] == 1) {
            if (vars->f2DD == 0 && IS_HIDDEN(moby)) {
                if (match_rules[0]->f23 != 0) {
                    if (vars->team == 10) {
                        func_L01_005AC970(moby, 0x13, -1);
                    } else {
                        func_L01_005AC970(moby, 0x10, vars->team);
                    }
                } else {
                    func_L01_005AC970(moby, 0x10, vars->team != 10 ? vars->team : -1);
                }
            }
        } else {
            s32 near = 0;
            f32 progress;

            {
            Hero *hero;
            s32 i;

            for (i = 0, hero = D_003367B8[0]; i < 10; i++, hero = D_003367B8[i]) {
                if (hero != NULL && hero->f2EC == moby && hero->f25CC != 0x37 &&
                    vars->progress_methods->f0(vars->core) < 1.0f) {
                    if (vars->f1C == 0) {
                        func_00497908__pal(i, 0xC13);
                    }
                    near = 1;
                    func_00453CE8(&vars->f1C);
                }
            }
            }
            if (!near) {
                vars->f1C = 0x64;
            }
            progress = vars->progress_methods->f0(vars->core);
            if (vars->core != NULL && vars->f2EA != 0 && progress < 1.0f) {
                func_L01_005AC970(moby, 0x11, -1);
            }
        }
        if (D_0021EE54[0] == 1) {
            s32 low;
            s32 high;
            f32 progress;

            if (first_time(moby)) {
                func_L01_004CDE18(moby);
                if (match_rules[0]->f23 != 0) {
                    func_L01_004D15D8(moby);
                }
                if (match_rules[0]->f0A != 0) {
                    func_L01_004D1790(moby);
                }
            }
            if (vars->restore_timer > 0) {
                func_00453CE8(&vars->restore_timer);
                if (vars->restore_timer <= 0) {
                    func_L01_004D1268(moby, 1);
                    if (!(vars->spawned_flags & 0x10) && vars->spawn_step == 1) {
                        vars->spawn_step = 6;
                    }
                }
            }
            func_L01_004D0440(moby);
            if (D_00171DB8.f05 != 0 && (game_frame_count & 3) == (((s32)moby >> 8) & 3) && match_rules[0]->f2A == 1 &&
                vars->f2DD == 0 && IS_HIDDEN(moby) && func_L01_004CE130(moby) == 1) {
                {
                Player *p;
                s32 i;

                for (i = 0, p = D_00339500; i < *hero_count_ptr; i++, p = &D_00339500[i]) {
                    if (func_L01_005DC178(p->f14->f4C(p)) & 0x20) {
                        if (D_00171DB8.aA8[p->f2F10] == 0) {
                            if (message_records[0x610].count == 0 && vars->team != p->f2F14 && p->f2EF4 == 0) {
                                vu0_q distance[1];
                                vu0_q delta = vu0_sub_xyz(p->fA0, moby->f10);

                                distance[0] = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
                                if (vu0_read_x(distance[0]) < 100.0f) {
                                    func_0045E168(0x3341, 0x78C, 2);
                                    func_L01_005DBEC8(p->f2FEA, func_0045E850(0x2E9F), 0x96);
                                    count_up(0x610);
                                }
                            }
                        } else {
                            if (message_records[0x60E].count == 0 && vars->team != p->f2F14 && p->f2EF4 == 0) {
                                vu0_q distance[1];
                                vu0_q delta = vu0_sub_xyz(p->fA0, moby->f10);

                                distance[0] = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
                                if (vu0_read_x(distance[0]) < 100.0f) {
                                    func_0045E168(0x2F78, 0x659, 2);
                                    func_L01_005DBEC8(p->f2FEA, func_0045E850(0x2E9D), 0x96);
                                    count_up(0x60E);
                                }
                            }
                        }
                    }
                }
                }
            }
            if (func_L01_004D0DA8(moby) == 1 && vars->spawn_step == 1) {
                vars->spawn_step = 7;
            }
            if (vars->core != NULL) {
                progress = *(f32 *)vars->core->fAC;
                if (vars->team != 10) {
                    progress = (progress + 1.0f) * 0.5f;
                    if (vars->f2E5 < vars->team) {
                        progress = 1.0f - progress;
                    }
                } else if (progress < 0.0f) {
                    progress = -progress;
                }
            } else {
                progress = 0.0f;
            }
            if (vars->team != 10) {
                if ((u8)match_rules[0]->f0A == 0) {
                    if (vars->extra_a == NULL && D_00354630.a594[vars->team] == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        if (vars->spawn_step == 1) {
                            vars->spawn_step = 2;
                        }
                    } else if (vars->extra_a != NULL && D_00354630.a594[vars->team] == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        vars->extra_a->f30.s.f34 &= 0xFFBE;
                        vars->extra_a->f30.s.f34 |= vars->extra_a->f24->f44 & 0x1000;
                        vars->extra_a->f98 = vars->extra_a->f24->f10;
                        vars->extra_b->f30.s.f34 &= 0xFFBE;
                        vars->extra_b->f30.s.f34 |= vars->extra_b->f24->f44 & 0x1000;
                        vars->extra_b->f98 = vars->extra_b->f24->f10;
                        vars->spawned_flags |= 1;
                    } else if (vars->extra_a != NULL && D_00354630.a594[vars->team] != 1 && (vars->spawned_flags & 1)) {
                        vars->extra_a->f30.s.f34 |= 0x41;
                        vars->extra_a->f30.s.f34 &= 0xEFFF;
                        vars->extra_a->f98 = 0;
                        func_004E29B8(vars->extra_a, 1);
                        vars->extra_b->f30.s.f34 |= 0x41;
                        vars->extra_b->f30.s.f34 &= 0xEFFF;
                        vars->extra_b->f98 = 0;
                        func_004E29B8(vars->extra_b, 1);
                        vars->spawned_flags &= 0xFE;
                    }
                    if (D_00354630.a594[vars->team] == 2 && D_00354630.a5A8[vars->team] != 1 && vars->defense_a != NULL &&
                        vars->defense_a->fBC != 0x2556 && vars->spawn_step == 1) {
                        func_L01_004CE020(vars->defense_a);
                        func_L01_004CE020(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                        if (!(vars->spawned_flags & 2)) {
                            vars->spawn_step = 3;
                        }
                    }
                    if (D_00354630.a594[vars->team] != 2 && vars->defense_a != NULL && vars->defense_a->fBC == 0x2556) {
                        func_L01_004CE020(vars->defense_a);
                        func_L01_004CE020(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                    }
                    if (vars->defense_a != NULL && IS_GUN(vars->defense_a)) {
                        s32 health = 0x28;
                        s8 rate = 8;
                        f32 range = 16.0f;
                        f32 scale = 1.0f;
                        Health *h;
                        Turret *t;

                        if (D_00354630.a594[vars->team] == 2) {
                            health = 0x50;
                            range = 20.0f;
                            rate = 0x14;
                        } else if (D_00354630.a594[vars->team] == 1) {
                            health = 0x46;
                        }
                        h = func_00476F70(vars->defense_a);
                        if (h->f4 != health) {
                            h->f4 = health;
                            if (h->f0 > 0.0f) {
                                h->f0 = health;
                            }
                            h->f8 = rate;
                            h->f9 = rate;
                            h->fA = rate;
                            h = func_00476F70(vars->defense_b);
                            h->f4 = health;
                            if (h->f0 > 0.0f) {
                                h->f0 = health;
                            }
                            h->f8 = rate;
                            h->f9 = rate;
                            h->fA = rate;
                            func_L01_004D5098(vars->defense_a, scale);
                            func_L01_004D5098(vars->defense_b, scale);
                            t = vars->defense_a->fAC;
                            t->f324 = rate;
                            t->f34C = range;
                            t->f340 = range;
                            t = vars->defense_b->fAC;
                            t->f324 = rate;
                            t->f34C = range;
                            t->f340 = range;
                        }
                    }
                    {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        s32 idx = i == 0 ? vars->f2B8 : vars->f2F8;

                        if (idx != -1 && match_rules[0]->f0D != 0) {
                            Moby *p = D_002214F4 + idx;
                            Handler *h = func_0046DD08(p->fBC, 7, 0xC);

                            if (h != NULL) {
                                if (D_00354630.a59E[vars->team] == 1 || match_rules[0]->f23 != 0) {
                                    h->f4(p);
                                } else {
                                    h->f8(p);
                                }
                            }
                        }
                    }
                    }
                    if (vars->f2EC != -1) {
                        Moby *p = D_002214F4 + vars->f2EC;

                        if (p != NULL && p->fBC == 0x10C3) {
                            if (D_00354630.a59E[vars->team] == 2) {
                                show(p);
                            } else {
                                hide(p);
                            }
                        }
                    }
                    if (vars->core != NULL && match_rules[0]->f2A == 0 && vars->core->fBC == 0x1A27) {
                        Side *side = vars->core->fAC;

                        if (side->f10 == -1) {
                            f32 speed = D_00354630.a59E[vars->team] == 3 ? 5.0f : 3.0f;

                            side->f28 = speed * 0.5f;
                        }
                    }
                    if (D_00354630.a59E[vars->team] == 4) {
                        if (!(vars->spawned_flags & 8) && vars->spawn_step == 1) {
                            vars->spawn_step = 5;
                        }
                        if (vars->spawner_index != -1) {
                            Moby *p = D_002214F4 + vars->spawner_index;

                            if (p != NULL && p->fBC == 0x261E && D_L01_002220CC != NULL && D_L01_002220CC->f10 != NULL) {
                                D_L01_002220CC->f10(p, 0x2628);
                            }
                        }
                    }
                    if (D_00354630.a59E[vars->team] != 4 && vars->spawner_index != -1) {
                        Moby *p = D_002214F4 + vars->spawner_index;

                        if (p != NULL && p->fBC == 0x261E && D_L01_002220CC != NULL && D_L01_002220CC->fC != NULL) {
                            D_L01_002220CC->fC(p, 0x2628);
                        }
                    }
                    if (D_00354630.a5A8[vars->team] == 1 && vars->defense_a != NULL && IS_GUN(vars->defense_a) && vars->spawn_step == 1) {
                        func_L01_004CE020(vars->defense_a);
                        func_L01_004CE020(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                        if (!(vars->spawned_flags & 4)) {
                            vars->spawn_step = 4;
                        }
                    }
                    if (D_00354630.a5A8[vars->team] != 1 && vars->defense_a != NULL && IS_LAUNCHER(vars->defense_a)) {
                        func_L01_004CE020(vars->defense_a);
                        func_L01_004CE020(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                    }
                    if (vars->f2D4 != -1) {
                        Moby *p = D_002214F4 + vars->f2D4;

                        if (D_00354630.a5A8[vars->team] == 2) {
                            show(p);
                        } else {
                            hide(p);
                        }
                    }
                    if (vars->f2D0 != -1) {
                        Moby *p = D_002214F4 + vars->f2D0;

                        if (D_00354630.a5A8[vars->team] == 4) {
                            show(p);
                        } else {
                            hide(p);
                        }
                    }
                    if (vars->f2BC != -1) {
                        Moby *p = D_002214F4 + vars->f2BC;

                        if (D_00354630.a5A8[vars->team] == 3) {
                            if (p->f67 == 8) {
                                Door *door;

                                p->f67 = 7;
                                door = func_L01_006B3F70(p);
                                if (door != NULL) {
                                    door->f2D0 = 1;
                                }
                            }
                        } else if (p->f67 == 7) {
                            p->f67 = 8;
                        } else if (p->f67 != 8) {
                            Door *door = func_L01_006B3F70(p);

                            if (door != NULL) {
                                door->f2E8 = 0;
                                if (p->f67 != 9 && p->f67 != 10 && p->f67 != 11) {
                                    func_0053E0A0(door, -1, 6, D_00172434[0]);
                                }
                            }
                        }
                    }
                }
                if (vars->team != 10 && match_rules[0]->f0A != 0) {
                    if (vars->defense_a == NULL && vars->is_home_point != 0 && vars->spawn_step == 1 && !(vars->spawned_flags & 4)) {
                        vars->spawn_step = 4;
                    }
                    if (vars->extra_a == NULL && vars->is_home_point != 0 && vars->spawn_step == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        vars->spawn_step = 2;
                    }
                }
            }
            if (vars->core != NULL && vars->core->f67 != 0 && vars->counted_team != vars->team && D_00354630.f64 == 0) {
                Side *side;

                if (vars->counted_team != 10) {
                    if ((u8)match_rules[0]->f0A == 0 || vars->is_home_point != 0) {
                        D_00354630.a5F0[vars->counted_team]--;
                    }
                    if (match_rules[0]->f16 != 0 && D_00354630.f68 > 0) {
                        D_00354630.a5FC[vars->counted_team] = (f32)D_00354630.a5F0[vars->counted_team] / (f32)D_00354630.f68;
                    }
                }
                if (vars->team != 10) {
                    if ((u8)match_rules[0]->f0A == 0 || vars->is_home_point != 0) {
                        D_00354630.a5F0[vars->team]++;
                    }
                    if (match_rules[0]->f16 != 0 && D_00354630.f68 > 0) {
                        D_00354630.a5FC[vars->team] = (f32)D_00354630.a5F0[vars->team] / (f32)D_00354630.f68;
                    }
                }
                if (vars->counted_team != 10) {
                    if (vars->is_home_point != 0) {
                        D_00354630.a580[vars->counted_team] -= match_rules[0]->f43 * 10;
                    } else {
                        D_00354630.a580[vars->counted_team] -= match_rules[0]->f41;
                    }
                    if (D_00354630.a5DC[vars->counted_team] > 0) {
                        D_00354630.a5DC[vars->counted_team]--;
                    }
                }
                if (vars->team != 10) {
                    if (vars->is_home_point != 0) {
                        D_00354630.a580[vars->team] += match_rules[0]->f42 * 10;
                    } else {
                        D_00354630.a580[vars->team] += match_rules[0]->f40;
                    }
                    D_00354630.a5DC[vars->team]++;
                }
                side = vars->core->fAC;
                if (side != NULL && (u32)side->f10 < 10) {
                    D_00354630.a490[side->f10]++;
                }
                if (vars->defense_a != NULL) {
                    if (IS_GUN(vars->defense_a)) {
                        func_L01_004D4C58(vars->defense_a);
                        func_L01_004D4C58(vars->defense_b);
                    } else if (IS_LAUNCHER(vars->defense_a)) {
                        func_L01_004D1CC8(vars->defense_a);
                        func_L01_004D1CC8(vars->defense_b);
                    }
                }
                if (vars->extra_a != NULL && IS_GUN(vars->extra_a)) {
                    if (vars->team != 10 && D_00354630.a594[vars->team] == 1) {
                        func_L01_004D4C58(vars->extra_a);
                        func_L01_004D4C58(vars->extra_b);
                    } else {
                        func_L01_004CE020(vars->extra_a);
                        func_L01_004CE020(vars->extra_b);
                    }
                }
                if (vars->lamp != NULL) {
                    ((Lamp *)vars->lamp->fAC)->f1C = 1.0f;
                }
                {
                Player *p;
                s32 i;

                for (i = 0, p = D_00339500; i < *hero_count_ptr; i++, p = &D_00339500[i]) {
                    s32 sound = -1;

                    if (p->f2F14 == vars->team) {
                        s32 owner = -1;

                        side = vars->core->fAC;
                        if (side != NULL) {
                            owner = side->f10;
                        }
                        sound = 0x2312;
                        if (p->f2F10 == owner) {
                            s32 count = D_00354630.a490[p->f2F10];

                            sound = 0x230E;
                            if ((u8)match_rules[0]->f0A == 0) {
                                if (count > 0) {
                                    if (message_records[0x315].count == 0) {
                                        func_0045E168(0x299E, 0x315, 2);
                                    } else if (message_records[0x63B].count == 0) {
                                        func_0045E168(0x2F5A, 0x63B, 2);
                                    } else {
                                        func_0045DFC8(0x299F, 0x316, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                                    }
                                }
                            } else {
                                func_0045DFC8(0x299F, 0x316, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                            }
                        }
                    } else if (p->f2F14 == vars->counted_team) {
                        sound = 0x2311;
                        func_0045DFC8(0x29A1, 0x318, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    }
                    if (sound != -1) {
                        func_00497908__pal(p->f2FEA, sound);
                    }
                }
                }
                vars->core->f67 = 0;
            } else if (vars->core != NULL && vars->core->f67 != 0 && vars->counted_team == vars->team && D_00354630.f64 == 0) {
                vars->core->f67 = 0;
            }
            low = D_L01_003BDDC8[vars->team].f0;
            high = D_L01_003BDDC8[vars->team].f4;
            if (vars->defense_a != NULL) {
                func_L01_005A45A0(vars->defense_b, &vars->f2B4, low, high, 0.09424779f);
                func_L01_005A45A0(vars->defense_a, &vars->f2B0, low, high, 0.09424779f);
            }
            if (vars->extra_a != NULL) {
                func_L01_005A45A0(vars->extra_b, &vars->f2CC, low, high, 0.09424779f);
                func_L01_005A45A0(vars->extra_a, &vars->f2C8, low, high, 0.09424779f);
            }
            {
            s32 i;

            for (i = 0; i < 2; i++) {
                s32 idx = i == 0 ? vars->f2B8 : vars->f2F8;

                if (idx != -1) {
                    Moby *p = D_002214F4 + idx;
                    s32 from;
                    s32 to;
                    f32 old;

                    if (vars->team != 10 && D_00354630.a59E[vars->team] == 1) {
                        to = high;
                        from = low;
                    } else {
                        to = func_00454480(high & 0xFF000000, high, 0.3f);
                        from = func_00454480(low & 0xFF000000, low, 0.3f);
                    }
                    old = vars->f18;
                    func_L01_005A45A0(p, &vars->f18, from, to, 0.09424779f);
                    if (old > 0.0f && vars->f18 < 0.0f) {
                        func_004E2EF0(0, 0, p);
                    }
                }
            }
            }
            if (vars->f2DD == 0) {
                func_L01_005A45A0(moby, &vars->f14, low, high, 0.12566371f);
            }
            if (vars->core != NULL) {
                func_L01_004D01E8(moby);
            }
        } else {
            f32 progress = vars->progress_methods->f0(vars->core);
            s32 from;
            s32 to;

            if (current_level == 8 || current_level == 0x1C || current_level == 0x30 || current_level == 0x44 || current_level == 6 ||
                current_level == 0x1A || current_level == 0x2E || current_level == 0x42) {
                from = func_00454480(0xFF707080, 0xFF204080, progress);
                to = func_00454480(0x4F204070, 0x4F102040, progress);
            } else {
                from = func_00454480(0xFF804020, 0xFF204080, progress);
                to = func_00454480(0x4FFF8040, 0x4F102040, progress);
            }
            func_L01_005A45A0(moby, &vars->f14, from, to, 0.12566371f);
            if (vars->lamp != NULL) {
                ((Lamp *)vars->lamp->fAC)->fC = progress;
            }
            func_L01_004D01E8(moby);
            if (vars->f2EB == 0 && progress >= 1.0f) {
                if (current_level == 2 || current_level == 0x16) {
                    func_L01_00572880(0x2FBD, 1);
                    func_L01_00572880(0x31FF, 1);
                    record(0x691);
                    record(0x706);
                }
                if (((Side *)vars->core->fAC)->f78 != -1) {
                    Notifier *n = func_0046DD08(0x2682, 0, 0x28);

                    if (n != NULL && n->f18 != NULL) {
                        n->f18();
                    }
                }
                if (vars->f2DE != 0) {
                    func_L01_0058A700(moby, 1);
                }
                vars->f2EB = 1;
                if (game_frame_count >= 6) {
                    func_004E2EF0(0, 0, moby);
                }
            }
        }
        break;
    }
}
