/* cflags: @divpad */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L00_00594E80 nonmatching/pal/shared/func_L00_00594E80.c --diff */
/* The levels' main loop: set the level up, run it frame by frame until it is left, shut it down. */
#include "common.h"

typedef struct Obj8 Obj8;

typedef struct { u8 pad00[8]; Obj8 *f8; u8 pad0C[0x20 - 0xC]; s32 f20; u8 pad24[0x218 - 0x24]; s32 f218; u8 pad21C[0x250 - 0x21C]; u8 f250; u8 pad251[3]; s32 f254; s32 f258; s32 f25C; u8 pad260[0x6C9 - 0x260]; u8 f6C9[0x7CC - 0x6C9]; s32 f7CC[10]; s32 f7F4; u8 f7F8; } Game;
typedef struct { s32 f0; s32 f4; u8 pad08[0x18]; s32 f20; s32 f24; u8 pad28[0x18]; s32 f40; u8 pad44[0x14]; s32 f58; u8 pad5C[0x14]; s32 f70; } Loaded;
typedef struct { u8 pad00[0xAC]; s32 fAC; s32 fB0; s32 fB4; } Buffers;
typedef struct { u8 pad00[0x12]; s16 f12; u8 pad14[0x20]; s16 f34; } Hero;
typedef struct { u8 pad00[8]; s16 f8; s16 fA; } Flags;
typedef struct { u8 pad00[0x300]; u8 f300; u8 pad301[3]; } LevelSave;
typedef struct { s32 f0; u8 pad04[0x100]; u8 f104[10]; u8 f10E[10]; u8 pad118[0x19C - 0x118]; s32 f19C; u8 pad1A0[6]; u8 f1A6; } Session;
typedef struct { u8 pad00[0x18]; s32 f18; } State;
typedef struct { u8 pad00[0x11]; u8 f11; } Quit;
typedef struct { u8 pad00[8]; s16 f8; s16 fA; u8 pad0C[2]; s16 fE; u8 pad10[0xAC0]; } Sound;
typedef struct { s32 f0; s32 f4; } Link;
typedef struct { u8 pad00[0x2F10]; s32 f2F10; u8 pad2F14[0x14]; Link *f2F28; u8 pad2F2C[0x31F0 - 0x2F2C]; } Player;
typedef struct { u8 pad00[0x468]; s32 f468; u8 pad46C[4]; } Pad;
typedef struct { s32 player; u8 pad04[2]; u8 state; u8 pad07[0x19]; } Message;

extern Game D_001721E0;
extern s32 D_00172200[];
extern s32 D_0017243C[];
extern Loaded D_001DFCE0;
extern Buffers D_0023AC00;
extern Hero D_00171BC0;
extern u8 D_00171C24[];
extern s32 D_00171DB8[];
extern Quit D_00171228;
extern Flags D_001DFCC0;
extern LevelSave D_001F8878[];
extern Sound D_01F31380[];
extern Session D_L00_00223540;
extern Pad D_00230380[];
extern Player *D_003367B8[];
extern State D_L00_00346950;
extern Player D_00339500[];
extern u8 D_001170D0[];
extern u64 D_0021DA80;
extern s32 D_0021DC58;
extern s32 D_0021DDE4;
extern s32 D_0021DDE8;
extern s32 D_0021DE1C;
extern s32 D_0021DE24;
extern s32 D_0021DE28;
extern s32 *D_0021DE2C;
extern s32 *D_0021DE30;
extern s32 D_0021DE3C;
extern s32 D_0021DE98;
extern u8 D_0021DEA0;
extern s32 D_0021DEF4;
extern s32 D_L00_0021DF08;
extern s32 D_0021DF4C;
extern Session *D_0021E070;
s32 D_L00_0021E258 = 0;
s32 D_L00_0021E25C = 0;
u8 D_L00_0021E264 = 0;
s32 D_L00_0021E268 = 1500;
u8 D_L00_0021E26C = 0;
extern s32 D_L00_0021E71C;
extern s32 D_L00_0021E720;
extern s32 D_0021E724;
extern s32 D_0021EE48;
extern s32 D_0021EE4C;
extern s32 D_0021EE50;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern u8 D_L00_0021E77A;
extern s32 D_L00_0021ECE0;
s32 D_L00_00222184 = 0;
s32 D_L00_00222188 = 0;
extern s32 D_L00_0022228C;
extern f32 D_002212D0;
extern f32 D_L00_00222294;
extern f32 D_L00_00222298;
extern f32 D_L00_0022229C;
extern s32 D_L00_002223C0;
extern s32 D_L00_002223C4;
extern f32 D_L00_002223C8;
extern s32 D_L00_002223D0;
extern void func_L00_00702E10(void);
extern void func_L00_00595640(void);
extern void func_0045FEE0(void);
extern void func_00454AB0(void);
extern void func_00161CF0(void);
extern s32 func_0015ADC8(void);
extern void func_L00_0068FA58(void);
extern s32 func_00510EB0(void);
extern void func_L00_00593EC8(void);
extern void func_L00_006ACDA8(void);
extern void func_L00_006ACE18(void);
extern void func_L00_0066E0B8(void);
extern void func_L00_005CCB40(void);
extern void func_L00_005CCB30(s32 id, s32 which);
extern void func_004628C0(s32 id);
extern void func_004629A0(s32 id);
extern void func_00462A80(s32 id);
extern void func_004965E8(void);
extern void func_00497278(void);
extern s32 func_L00_005CFDA0(s32 load, s32 resume);
extern void func_L00_00707778(void);
extern void func_L00_005DB6B8(void);
extern void func_L00_005999D0(void);
extern void func_L00_00673CD8(void);
extern void func_L00_00596808(void);
extern void func_L00_006A9470(void);
extern void func_L00_00601990(s32 arg0, s32 arg1, s32 arg2);
extern void func_00489458(s32 arg0);
extern void func_00159120(void);
extern void func_0047F8D8(void);
extern void func_00489478(void);
extern void func_L00_005B2BD0(void);
extern void func_004E7450(const void *packet);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern void func_004596E0(void);
extern void func_00459FD0(s32 alternate);
extern void func_00459430(void);
extern s32 func_00157F98(void);
extern void func_00490878(void);
extern void func_L00_00679700(void);
extern void func_L00_005AF528(void);
extern void func_L00_00594AC8(void);
extern void func_L00_005962F8(void);
extern void func_L00_0067FB70(s32 pass);
extern void func_L00_0067FAE0(void);
extern void func_L00_005AF550(void);
extern s32 func_0047F870(void);
extern void func_004E17B8(void);
extern void func_004D4D38(void);
extern void func_L00_00707EA8(void);
extern void func_L00_00707F28(void);
extern void func_L00_0061E2A0(void);
extern void func_00496A78(s32 index);
extern void func_L00_0061E2D8(void);
extern void func_L00_005AC730(void);
extern void func_L00_00676588(void);
extern void func_L00_005AF6F8(void);
extern s32 func_0047F568(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);
extern void func_00449B28(s32 arg0, s32 arg1);
extern void func_L00_005B3E80(void);
extern void func_0015EF00(void *object);
extern s32 func_01E9E270(s32 kind, Obj8 *obj, s32 c, s32 e, s32 f, void *g);
extern s32 func_004534D0(s32 *timer);
extern void func_L00_00679650(void);
extern void func_0043DAE8(void);
extern void func_00454B68(s32 font);
extern void func_00455288(f32 x, f32 y, u64 color, const char *text, s32 length, s32 align, f32 sx, f32 sy, s32 arg8, u64 shadow, f32 arg10, f32 arg11);
extern const char *func_0045E850(s32 id);
extern void func_004E5070(s32 playBuffer, s32 playSize, s32 streamBuffer, s32 streamSize, s32 workBuffer, s32 workSize);
extern void func_L00_0067A910(void);
extern void func_L00_005AF578(void);
extern void func_L00_005B1A78(void);
extern void func_L00_0065E8D0(void);
extern void func_L00_005B0738(void);
extern void func_0045AFF8(void);
extern void func_L00_005AF630(void);
extern void func_L00_005C76A0(void);
extern void func_L00_005969E8(void);
extern void func_L00_00596A08(void);
extern void func_L00_0061E1B0(void);
extern void func_L00_005F5028(void);
extern void func_L00_0059ACB0(void);
extern void func_00466B58(void);
extern void func_00464B60(void);
extern void func_L00_005956D0(void);
extern void func_L00_00596148(void);
extern void func_00470278(void);
extern void func_L00_005E3870(void);
extern void func_L00_005E4230(void);
extern void func_004E7830(s32 mask);
extern void func_L00_00596608(void);
extern void func_L00_0061DAA8(void);
extern void func_L00_00595D38(void);
extern s32 func_00138D70(s32 arg0);
extern void func_00448960(void);
extern void func_L00_006704C8(void);
extern void func_L00_00696418(void);
extern void func_L00_00595DB8(s32 arg0);
extern void func_004E7638(void);
extern void func_00458670(void);
extern void func_004590E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_L00_006A98C0(void);
extern void func_004E3548(void);
extern void func_0045FF50(void);

#define TIMER (*(volatile u32 *)0x10000800)

static inline u8 is_multiplayer(s32 level)
{
    s32 result = 0;

    if (level == 0 || level >= 40)
        result = 1;
    return result;
}

static inline s32 is_arena(s32 level)
{
    return level >= 40;
}

static inline void add_time(void)
{
    D_0021DA80 += TIMER;
    TIMER = 0;
}

static inline f32 frames(u32 count)
{
    f32 ticks = count;
    s32 mode = D_00171DB8[0];

    return ticks / (mode != 1 ? mode != 0 ? mode == 2 ? 19200.0f : 0.0f : 9600.0f : 11520.0f);
}

void func_L00_00594E80(void)
{
    LevelSave *save;

    if (D_0021DE98 == 0 || (D_0021DE98 >= 41 && D_0021DE98 < 80))
        D_0021EE54 = 1;
    func_L00_00702E10();
    func_L00_00595640();
    func_0045FEE0();
    func_00454AB0();
    if (is_multiplayer(D_0021DE98)) {
        func_00161CF0();
        func_0015ADC8();
        D_0021EE54 = 1;
        D_0021EE48 = *D_0021DE2C - 1;
        func_L00_0068FA58();
        D_L00_0021ECE0 = 0;
    } else {
        D_0021EE54 = 0;
        if (func_00510EB0()) {
            *D_0021DE2C = 2;
            D_0021EE48 = 1;
            D_0021EE58 = 1;
            func_L00_0068FA58();
        } else {
            *D_0021DE2C = 1;
            D_0021EE48 = 0;
            D_0021EE58 = 0;
        }
        D_00172200[0] = *D_0021DE2C;
        D_0021E070 = &D_L00_00223540;
    }
    if (*D_0021DE2C >= 2)
        func_L00_00593EC8();
    if (D_0021DE98 != 0) {
        if (is_arena(D_0021DE98) && D_0017243C[0] == 0)
            func_L00_006ACDA8();
        else
            func_L00_006ACE18();
    }
    func_L00_0066E0B8();
    if (D_0021DE98 == 0) {
        if (D_L00_0021DF08 == 4 || (D_L00_0021DF08 == 5 || D_L00_0021DF08 == 1 || D_L00_0021DF08 == 2)) {
            D_L00_0021E720 = -2;
            D_0021E724 = 10;
            D_0021DE3C = 0;
        } else {
            D_0021DE3C = 0;
            D_0021E724 = 10;
            D_L00_0021E720 = 0;
            D_L00_0021DF08 = 0;
        }
    } else {
        D_0021DE3C = 15;
        D_L00_0021E720 = 15;
        D_0021E724 = 15;
    }
    if (D_0021EE54 == 0) {
        D_0021DE3C = 0;
        D_0021E724 = -2;
        D_L00_0021E720 = 0;
    }
    D_L00_002223C4 = 0;
    func_L00_005CCB40();
    if (D_0021EE54 == 1) {
        func_00161CF0();
        func_0015ADC8();
    }
    if (D_0021EE54 == 0) {
        D_001DFCE0.f4 = D_0023AC00.fB0;
        if (D_001DFCE0.f0 != D_00171BC0.f12)
            func_L00_005CCB30(D_00171BC0.f12, 0);
        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            D_001DFCE0.f24 = D_0023AC00.fB4;
            if (D_001DFCE0.f20 != 5)
                func_L00_005CCB30(D_00171BC0.f34, 1);
        } else {
            D_001DFCE0.f20 = -1;
            D_0023AC00.fAC = D_0023AC00.fB0;
            D_001DFCE0.f24 = 0;
        }
        if (D_001DFCE0.f40 != D_00171C24[0])
            func_004628C0(D_00171C24[0]);
        if (D_001DFCE0.f58 != D_0021DDE8)
            func_004629A0(D_0021DDE8);
        if (D_001DFCE0.f70 != D_0021DDE4)
            func_00462A80(D_0021DDE4);
    } else {
        D_001DFCE0.f0 = -1;
        D_001DFCE0.f20 = -1;
        D_001DFCE0.f4 = 0;
        D_001DFCE0.f24 = 0;
    }
    func_004965E8();
    func_00497278();
    func_L00_005CFDA0(1, 0);
    if (D_0021EE54 == 1) {
        func_00161CF0();
        func_0015ADC8();
        if (D_0021DE98 == 0)
            func_L00_00707778();
    }
    func_L00_005DB6B8();
    func_L00_005999D0();
    if ((D_0021EE54 == 0 && D_0021EE58 == 1) || *D_0021DE2C >= 2 || (D_0021EE54 == 1 && (D_0021DE98 == 45 || D_0021DE98 == 42)))
        func_L00_00673CD8();
    func_L00_00596808();
    if (D_0021EE54 == 1) {
        func_00161CF0();
        func_0015ADC8();
    }
    D_001DFCC0.fA = 1;
    if (D_001DFCC0.f8)
        D_001DFCC0.f8 = 0;
    D_0021DE1C = 0;
    save = &D_001F8878[(D_0021DE98 - 1) % 20];
    save->f300 |= 4;
    if (is_multiplayer(D_0021DE98)) {
        if (D_0021DE98 != 0) {
            func_L00_006A9470();
            D_0021DE3C = 15;
        }
    }
    D_L00_0022228C = 0;
    if (D_0021DE98 == 0)
        func_L00_00601990(0, 0, 0x400);
    else if (D_0021EE54 == 1)
        func_L00_00601990(4, 13, 0x400);
    func_00489458(0);
    func_00159120();
    func_0047F8D8();
    if (D_0021DE3C == 0 || D_0021DE3C == 15 || D_0021DE3C == 10)
        func_00489478();
    while (D_L00_0021E71C == 0) {
        s32 quit = 0;
        s32 how = 0;
        s32 state;

        add_time();
        D_L00_002223D0 = 0;
        state = D_0021DE3C;
        func_L00_005B2BD0();
        func_004E7450(D_001170D0);
        func_004E7708();
        func_004E7688();
        func_004596E0();
        if (D_0021DE3C == 0 || D_0021DE3C == 2)
            func_00459FD0(1);
        else
            func_00459FD0(1);
        func_00459430();
        func_00157F98();
        if (D_L00_00222188 == 0) {
            D_L00_00222188 = 1;
            D_L00_00222184 = D_0021DEF4;
        }
        switch (D_0021DE3C) {
        case -1:
        case 0:
            switch (D_0021EE48) {
            case -1:
                break;
            case 0:
                D_0021DE28 = 0;
                D_0021DE24 = 0;
                func_00490878();
                func_00161CF0();
                func_L00_00679700();
                func_00161CF0();
                if (D_L00_0021E258 == 1) {
                    add_time();
                    func_00490878();
                    func_L00_00679700();
                    func_00161CF0();
                }
                func_L00_005AF528();
                func_L00_00594AC8();
                func_00161CF0();
                break;
            case 1:
            case 2:
            case 3:
                func_L00_005962F8();
                if (D_0021EE4C != -1) {
                    D_0021EE50 = D_0021EE48;
                    D_0021EE48 = D_0021EE4C;
                    D_0021EE4C = -1;
                }
                break;
            }
            break;
        case 8:
            func_00490878();
            func_L00_0067FB70(0);
            func_L00_0067FAE0();
            break;
        case 12:
            func_00490878();
            func_L00_00679700();
            func_L00_005AF550();
            break;
        case 16:
            if (func_0047F870() == 10)
                func_0015ADC8();
            func_004E17B8();
            func_004D4D38();
            break;
        case 10:
            func_00490878();
            func_L00_00707EA8();
            if (D_L00_0021E71C == 0) {
                func_L00_00707F28();
            } else {
                func_L00_0061E2A0();
                func_00496A78(0);
                func_L00_0061E2D8();
            }
            func_L00_005AC730();
            break;
        case 7:
            func_00490878();
            func_L00_00676588();
            func_L00_005AF6F8();
            break;
        case 15: {
            s32 ready;

            D_001721E0.f7F4 = D_001721E0.f218;
            D_002212D0 = 1.0f;
            D_L00_00222298 = D_L00_0022229C = 1.0f;
            /* FAKEMATCH: ready is set again below, so this leaves no code; it ends the basic block there, and the scheduler does not move ready = 0 before the stores above, as on the disc */
            if (D_001721E0.f218 > 0)
                ready = D_001721E0.f218 * 3 + 1;
            D_L00_00222294 = 1.0f;
            ready = 0;
            func_00161CF0();
            func_0015ADC8();
            if (D_001721E0.f258) {
                if (D_L00_0021E26C) {
                    D_L00_0021E268 = 1500;
                    func_0047F568(0, 2, 0, 0, 0);
                    break;
                }
                func_00449B28(1, 0);
                func_L00_005B3E80();
                D_L00_0021E26C = 1;
            } else if (D_001721E0.f250) {
                if (D_0021E070->f10E[0] != 8) {
                    s32 count = 0;
                    s32 i;

                    for (i = *D_0021DE2C + *D_0021DE30; i < 10; i++) {
                        if (D_0021E070->f104[i] != 0xFF && D_0021E070->f10E[i] == 8)
                            count++;
                    }
                    ready = count == D_0021E070->f1A6 - *D_0021DE2C - *D_0021DE30;
                }
            }
            if (D_001721E0.f258 == 0) {
                s32 n;

                for (n = 0; n < 10; n++) {
                    Sound *sound = &D_01F31380[n];

                    if (sound->fA && !sound->fE && !sound->f8)
                        func_0015EF00(sound);
                }
                if ((!D_001721E0.f250 && !D_L00_0021E264) || ready) {
                    s32 count = 0;
                    Player *player;
                    s32 i;

                    for (i = 0, player = D_003367B8[0]; i < 10; i++, player = D_003367B8[i]) {
                        if (player && player->f2F28 && player->f2F28->f4) {
                            D_001721E0.f7CC[D_001721E0.f6C9[player->f2F28->f0]] = D_001721E0.f218;
                            count++;
                        }
                    }
                    if (count == D_0021E070->f1A6 + *D_0021DE30) {
                        Player *hero;
                        s32 k;

                        D_L00_0021E264 = 1;
                        for (k = 0, hero = &D_00339500[0]; k < *D_0021DE2C; k++, hero = &D_00339500[k]) {
                            if (D_001721E0.f250) {
                                D_0021E070->f10E[hero->f2F10] = 8;
                                D_0021E070->f19C = D_001721E0.f218 - 550;
                            } else {
                                Message message;
                                s32 failed = 0;

                                message.state = 8;
                                message.player = hero->f2F10;
                                if (D_001721E0.f258 == 0)
                                    failed = func_01E9E270(D_001721E0.f7F8 | 0x40, D_001721E0.f8, D_001721E0.f254, D_0021DC58, 0x20, &message);
                                if (failed)
                                    D_L00_0021E264 = 0;
                            }
                        }
                    }
                }
                if (func_004534D0(&D_L00_0021E268)) {
                    D_0021E070->f10E[0] = 8;
                    D_0021E070->f19C = D_001721E0.f218;
                    D_L00_0021E268 = 1500;
                }
                if (D_0021E070->f10E[0] == 8) {
                    if (D_L00_0021E26C) {
                        s32 i;

                        D_L00_0021E264 = 0;
                        D_L00_0021E268 = 1500;
                        func_0047F568(0, 2, 0, 0, 0);
                        for (i = 0; i < *D_0021DE2C; i++)
                            D_00230380[i].f468 = 2;
                    } else {
                        D_L00_0021E26C = 1;
                    }
                } else {
                    func_L00_005B3E80();
                }
            }
            func_L00_00679650();
            func_0043DAE8();
            func_L00_005AF528();
            if (D_L00_002223C4 >= 418) {
                s32 font = D_0021DF4C;

                func_00454B68(0);
                func_00455288(256.0f, 150.0f, 0x80808080, func_0045E850(0x1DB2), -1, 4, 1.5f, 1.5f, 0, 0x80000000, 0.0f, 0.0f);
                func_00454B68(font);
            }
            break;
        }
        case 1:
            func_004E5070(0, 0, 0, 0, 0, 0);
            break;
        case 2:
            func_00490878();
            func_L00_0067A910();
            func_L00_005AF578();
            func_L00_005B1A78();
            break;
        case 3:
            func_00490878();
            func_L00_0065E8D0();
            func_L00_005B0738();
            break;
        case 4:
            if (func_0047F870() == 10 || func_0047F870() == 16)
                func_0015ADC8();
            func_00490878();
            func_0045AFF8();
            func_L00_005AF630();
            func_L00_00594AC8();
            func_L00_005C76A0();
            break;
        case 5:
        case 6:
            func_00490878();
            break;
        case 9:
            func_00490878();
            func_L00_005969E8();
            func_L00_00596A08();
            break;
        case -2:
        case 11:
        case 13:
        case 14:
        case 17:
        case 18:
            break;
        }
        D_L00_002223C4++;
        func_004E7450(D_001170D0);
        func_L00_0061E1B0();
        func_L00_005F5028();
        if (D_0021DE3C == 0)
            func_L00_0059ACB0();
        func_00466B58();
        func_00464B60();
        if (D_0021EE54 == 0 && D_0021EE58 == 1)
            func_L00_005956D0();
        func_L00_00596148();
        func_00470278();
        func_L00_005E3870();
        func_L00_005E4230();
        func_004E7830(1);
        D_L00_002223C8 = frames(TIMER);
        if (D_L00_00346950.f18 == 0 && D_L00_002223D0 == 0) {
            if (D_0021DE3C == 0) {
                func_L00_00596608();
                func_L00_0061DAA8();
            } else if (D_0021DE3C == 2) {
                func_L00_00595D38();
                func_L00_0061DAA8();
            } else {
                func_00138D70(0);
                D_L00_0021E258 = 0;
                D_L00_0021E25C = 0;
                D_L00_0022228C++;
                func_L00_0061DAA8();
            }
            if (D_0021DE3C != 3)
                D_L00_0021E77A = 0;
        }
        func_00448960();
        if (D_0021DE3C == 0 && D_L00_00346950.f18 != 0) {
            quit = 1;
            how = 1;
        }
        if (D_0021EE4C != -1) {
            s32 changed = D_0021EE48 == 0 && D_0021EE4C != 0;

            D_0021EE50 = D_0021EE48;
            D_0021EE48 = D_0021EE4C;
            D_0021EE4C = -1;
            if (changed)
                func_L00_006704C8();
        }
        func_L00_00696418();
        if (D_00171228.f11) {
            D_00171228.f11 = 0;
            quit = 1;
        }
        if (quit) {
            func_L00_00595DB8(how);
        } else {
            func_0047F8D8();
            if (D_0021DE3C != state)
                D_L00_002223C4 = 0;
            if (D_L00_002223D0)
                func_004E7638();
        }
        if (D_L00_00222184 != D_0021DEF4) {
            D_L00_00222184 = D_0021DEF4;
            func_00458670();
            if (D_0021DEF4)
                func_004590E8(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            else
                func_004590E8(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            func_L00_0068FA58();
        }
    }
    if (D_L00_002223C0 != D_0021DE98)
        D_0021DEA0 = D_0021DE98;
    func_L00_006A98C0();
    if (D_0021EE54 == 1) {
        func_00161CF0();
        func_0015ADC8();
    }
    func_004E3548();
    func_0045FF50();
}
