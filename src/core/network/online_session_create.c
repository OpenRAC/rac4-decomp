#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char name[10][16];
    char tag[10][8];
    u8 f0F0[10];
    u8 f0FA[10];
    u8 f104[10];
    u8 f10E[10];
    u8 f118[10];
    f32 f124[10];
    f32 f14C[10];
    s32 f174[10];
    s32 f19C;
    s32 f1A0;
    u16 f1A4;
    u8 f1A6;
    u8 f1A7;
    u8 pad1A8;
    u8 f1A9;
    u8 f1AA;
    u8 pad1AB;
    s16 f1AC;
    u8 f1AE;
    u8 f1AF[10];
    u8 pad1B9[3];
    s32 f1BC;
    s32 f1C0;
} Session;

typedef struct {
    u8 f00;
    char f01[0x14];
    char f15[0x13];
    s32 f28;
    u8 pad2C[0x1C4 - 0x2C];
} Message;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[3];
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 pad31[3];
    s32 f34;
    u8 pad38[0xFE - 0x38];
    char fFE[0x144 - 0xFE];
    char f144[0x164 - 0x144];
    s32 f164[13];
    u16 f198;
    u8 pad19A[0x258 - 0x19A];
    s32 f258;
    u8 pad25C[0x63C - 0x25C];
    u8 f63C;
} Game;

typedef struct {
    u8 pad00[0x22];
    s8 f22;
    u8 pad23;
    s32 f24[13];
} Settings;

typedef struct {
    u8 pad00[0x1C];
    Session *f1C;
} Handle;

typedef struct { u8 b[32]; } Bytes32;
typedef struct { u8 b[24]; } Bytes24;

extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_0015F2F8(s32, s32, s32, s32);
extern void func_0015EF48(void *);
extern s32 func_001633D0(void);
extern s32 func_01EC93E8(s32 *, s32, s32, s32, s32, s32, s32, Session *, void *, s32);
extern s32 func_01EC94C0(Handle **, s32);
extern s32 func_01EC96C0(s32, s32);
extern s32 net_get_session_key(char *);
extern s32 net_send_request_1_31(void *, void (*)(void *), s32);

extern Game online_session_state;
extern Settings net_game_settings;
extern u8 D_001A4D30[];
extern Session D_002124F0;
extern Settings D_002126B8;
extern s32 D_0021DBC0;
extern s32 D_0021DBC4;
extern s32 D_0021DBD0;
extern s32 current_level;
Session *match_setup = 0;
Settings *match_rules = 0;
char D_0021E008[] = "%s";
extern char D_0021E010[];

/* The CPU's cycle counter. */
static __inline__ s32 cycle_count(void) {
    s32 count;

    __asm__ __volatile__("mfc0 %0, $9\n\tsync.p" : "=r"(count));
    return count;
}

static __inline__ s32 at_most(s32 x) {
    if (x > 0) {
        x = 0;
    }
    return x;
}

/* Copies the settings by hand (`*to = *from` in the original): 64 bytes in blocks of 32, then the last 24.
 * FAKEMATCH, last resort: the four loads of the aligned loop are asm. With `*to = *from` the compiler writes the operands
 * of the alignment test's `or` the other way round: cse keeps the disc's order only when it knows both addresses, and
 * global-alloc then hands their registers out in the wrong order. Written out in C, an aligned 32-byte copy takes its
 * scratch registers from local-alloc instead of reload. Here the second alternative ("m", with "I" for a register) can
 * never hold, so reload has to supply four scratch registers and the stores, as it does in the compiler's own copy loop;
 * that also sets which registers the last 24 bytes get. The do-while (0) keeps the pointer steps behind the stores. */
static __inline__ void copy_settings(u8 *to, const u8 *from) {
    if (((s32)from | (s32)to) & 7) {
        const u8 *end = from + 64;

        do {
            *(Bytes32 *)to = *(const Bytes32 *)from;
            from += 32;
            to += 32;
        } while (from != end);
    } else {
        const u8 *end = from + 64;

        do {
            do {
                __asm__("ld %0, 0(%4)\n\tld %1, 8(%4)\n\tld %2, 16(%4)\n\tld %3, 24(%4)"
                        : "=&r,m"(((s64 *)to)[0]), "=&r,m"(((s64 *)to)[1]), "=&r,m"(((s64 *)to)[2]), "=&r,m"(((s64 *)to)[3])
                        : "r,r"(from), "r,I"(to) : "memory");
            } while (0);
            from += 32;
            to += 32;
        } while (from != end);
    }
    *(Bytes24 *)to = *(const Bytes24 *)from;
}

/* Opens the session a game is played in: fills in its settings and up to ten players, then creates it on the server, or
 * uses the local one when there is no server. Returns 0 on success. */
s32 online_session_create(void) {
    union {
        Session session;
        Message message;
    } u;
    s32 time;
    s32 handle;
    Handle *created;
    s32 mode;
    s32 i, j;
    s32 *level;

    if (match_setup) {
        return 1;
    }
    mode = D_0021DBC0;
    libc_memset(&u.session, 0, sizeof(u.session));
    u.session.f19C = -1;
    u.session.f1A6 = online_session_state.f14 + online_session_state.f18;
    u.session.f1A0 = -1;
    u.session.f1A4 = online_session_state.f198;
    u.session.f1A7 = online_session_state.f63C;
    u.session.f1A9 = D_0021DBC0;
    u.session.f1AA = D_0021DBC4;
    u.session.f1AE = 1;
    u.session.f1AC = 0;
    for (j = 0; j < 10; j++) {
        u.session.f1AF[j] = func_001633D0() % 3;
    }
    u.session.f1BC = time = cycle_count();
    copy_settings((u8 *)&D_002126B8, (const u8 *)&net_game_settings);
    match_rules = &D_002126B8;
    for (i = 0; i < 10; i++) {
        s32 players = online_session_state.f14 + online_session_state.f18;

        level = online_session_state.f164;
        if (i < players) {
            if (i == 0) {
                libc_sprintf(u.session.name[i], D_0021E008, online_session_state.fFE);
                libc_sprintf(u.session.tag[0], D_0021E008, online_session_state.f144);
                u.session.f124[0] = level[mode];
                u.session.f174[0] = online_session_state.f34;
            } else {
                libc_sprintf(u.session.name[i], D_0021E010, online_session_state.fFE, i + 1);
                u.session.f124[i] = level[mode] > 0 ? 0 : level[mode];
                u.session.f174[i] = -1;
            }
            u.session.f10E[i] = 0;
            u.session.f104[i] = online_session_state.f10;
            u.session.f0FA[i] = func_0015F2F8(u.session.f1A9, net_game_settings.f22 != 0, online_session_state.f2C, i);
            u.session.f0F0[i] = online_session_state.f30;
            u.session.f118[i] = 3;
        } else {
            u.session.name[i][0] = 0;
            u.session.tag[i][0] = 0;
            u.session.f10E[i] = 0;
            u.session.f104[i] = 0xFF;
            u.session.f0FA[i] = 0xFF;
            u.session.f0F0[i] = 0xFF;
            u.session.f118[i] = 0;
            u.session.f174[i] = -1;
            u.session.f124[i] = -1.0f;
            u.session.f14C[i] = -1.0f;
        }
    }
    /* FAKEMATCH: no code. Without a reader in memory purge_addressof and flow drop the store to time that the disc has. */
    __asm__("" : : "m"(time));
    if (online_session_state.f258 == 0) {
        if (func_01EC93E8(&handle, 1, 4, 0, 0, 0, 0, &u.session, D_001A4D30, D_0021DBD0)) {
            return 1;
        }
        if (func_01EC94C0(&created, handle)) {
            return 1;
        }
        if (created == 0) {
            return 1;
        }
        match_setup = created->f1C;
        match_setup->f1C0 = handle;
    } else {
        match_setup = &D_002124F0;
        *match_setup = u.session;
        match_setup->f1C0 = -1;
    }
    online_session_state.f20 = match_setup->f1A6;
    if (online_session_state.f258 == 0) {
        if (current_level <= 0 || (current_level >= 0x29 && current_level < 0x51) || current_level == 0x1A0A || current_level == 0x25EC) {
            func_01EC96C0(-1, handle);
        }
        level = (s32 *)&online_session_state;
        if (((Game *)level)->f258 == 0) {
            s32 player = ((Game *)level)->f34;
            u8 kind = ((Game *)level)->f10;

            u.message.f28 = player;
            u.message.f00 = kind;
            u.message.f01[0] = 0;
            net_get_session_key(u.message.f15);
            net_send_request_1_31(&u.message, func_0015EF48, 0);
        }
    }
    return 0;
}
