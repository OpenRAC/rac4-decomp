/* Adapted from the PAL subtitle update in merged src/pal/game/0045D968.c.
 * Regional NTSC-U uses eight duration ticks per character rather than the PAL rate. */
#include "common.h"
typedef struct Type001F1480 {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Type001F1480;

extern Type001F1480 D_001F1400[];
extern u8 *D_00362BF8[];
enum { PLAYER_SLOT_COUNT = 10 };

typedef struct {
    s32 mode, age, id, index, line, record, field18;
    u32 handle;
    s16 wait, duration, delay;
    u8 active, pending;
} State;

typedef struct {
    s32 id : 16;
    s32 record : 14;
    s32 rank : 2;
    void *source;
    f32 x, y, nearDist, farDist;
} Event;

typedef struct {
    s16 tail, head, count, pad;
    Event events[16];
} Queue;

typedef struct {
    char *text;
    s16 id, normal, single, special;
    u16 sound, pad;
} Message;

typedef struct {
    u8 pad0[4];
    u8 sound, text;
    u8 pad6[0xA2];
    u8 layout;
} Options;

typedef struct {
    s32 kind;
    u8 pad[0x18];
} Slot;

extern State D_00247820[];
extern Queue D_00247848;
extern Options D_00171D38;
extern s32 D_0021DDB4, D_0021DE10;
extern u32 D_0021DA70;

extern Message *D_00222624;
extern Slot D_003AEFB8[];

extern s32 func_00453508(s16 *);
extern void func_0045E1F8(void);
extern void func_0045E1E0(s32);
extern u32 func_0045E748(void);
extern s32 func_0045E360(s32);
extern void func_0045E710(void);
extern s32 func_0045E020(s32);
extern s32 func_0045E250(s32);
extern void func_0048ACC0(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_0048A120(s32, s32, s32, void *, u32);
extern s32 func_0048A3C0(f32, f32, void *, u32);
extern s32 func_0048A430(s32, s32, f32, f32);
extern s32 func_0011AB04(char *);
extern s32 func_0045E780(void);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 func_0045E0D0(void);
extern s32 func_0045E160(void);
extern void func_0045DE38(void);
extern void func_0045DEE0(void);

static inline void updateRecord(s32 record) {
    Type001F1480 *base = D_001F1400;
    Type001F1480 *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
}


extern s32 D_0021E694, D_0021E698;
extern u8 *D_00362BF8[];
extern s32 D_002227F8;

/* Process the next frontend message and its sound and subtitle timers. */
void func_L04_00521E88(void)
{
    if (!D_00247820[0].active) {
        if (func_00453508(&D_00247820[0].wait)) {
            D_00247820[0].active = 1;
        }
        return;
    }
    if (D_0021DDB4 != 0 && D_0021DDB4 != 4) return;
    if (!D_00171D38.sound) func_0045E1F8();
    D_00247820[0].age++;
    switch (D_00247820[0].mode) {
    case 0:
        if (D_00247820[0].pending) {
            func_0045E1E0(2);
            return;
        }
        while (!func_0045E780()) {
            s32 index = func_0045E748();
            if (D_00247848.events[index].id == -1 || (D_00247820[0].index = func_0045E360(D_00247848.events[index].id)) == -1) {
                func_0045E710();
                continue;
            }

            D_00247820[0].id = D_00247848.events[index].id;
            D_00247820[0].record = D_00247848.events[index].record;
            D_00247820[0].line = -1;
            if (!D_00171D38.layout && D_00222624[D_00247820[0].index].single != -1) {
                D_00247820[0].line = func_0045E360(D_00222624[D_00247820[0].index].single);
                if (func_0045E020(D_00247848.events[index].id)) {
                    func_0045E250(D_00247848.events[index].id);
                } else if (D_00247820[0].line != -1) {
                    func_0045E250(D_00222624[D_00247820[0].index].single);
                }
            }
            if (D_00247820[0].line == -1 && D_0021E694 == 0 && D_0021E698 == 1 && D_00222624[D_00247820[0].index].special != -1) {
                D_00247820[0].line = func_0045E360(D_00222624[D_00247820[0].index].special);
                if (func_0045E020(D_00247848.events[index].id)) {
                    func_0045E250(D_00247848.events[index].id);
                } else if (D_00247820[0].line != -1) {
                    func_0045E250(D_00222624[D_00247820[0].index].special);
                }
            }
            if (D_00247820[0].line == -1 && D_00222624[D_00247820[0].index].normal != -1) {
                D_00247820[0].line = func_0045E360(D_00222624[D_00247820[0].index].normal);
                if (func_0045E020(D_00247848.events[index].id)) {
                    func_0045E250(D_00247848.events[index].id);
                } else if (D_00247820[0].line != -1) {
                    func_0045E250(D_00222624[D_00247820[0].index].normal);
                }
            }
            if (D_00247820[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = D_00362BF8[0]; i < PLAYER_SLOT_COUNT; player = D_00362BF8[++i]) {
                    if (player) {
                        s32 kind = D_003AEFB8[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_0045E1F8();
            if (D_00171D38.sound) {
                u16 sound = D_00222624[D_00247820[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00222624[D_00247820[0].index].id != 0x3337 || D_00171D38.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_00247848.events[index].source;
                    s32 available, size;

                    func_0048ACC0((s32)&D_002227F8, id, 2, &available, &size, 0);
                    if (available) {
                        D_00247820[0].handle = func_0048A120((s32)&D_002227F8, id, 2, source, flag);
                        if (D_00247820[0].handle != 0xFFFFFFFFu && source) {
                            func_0048A3C0(D_00247848.events[index].x, D_00247848.events[index].y, &D_002227F8, D_00247820[0].handle);
                            func_0048A430((s32)&D_002227F8, D_00247820[0].handle, D_00247848.events[index].nearDist, D_00247848.events[index].farDist);
                        }
                    }
                }
            }
            if (D_00247820[0].record >= 0) {
                updateRecord(D_00247820[0].record);
            }
            func_0045E710();
            if ((D_00171D38.text && D_00247820[0].line != -1) || D_00247820[0].handle != 0xFFFFFFFFu) {
                if (D_00247820[0].line != -1) {
                    u32 length = func_0011AB04(D_00222624[D_00247820[0].line].text);
                    D_00247820[0].duration = length << 3;
                }
                func_0045E1E0(1);
                return;
            }
        }
        break;
    case 1:
        if (D_00247820[0].line != -1) func_0047B7F8(0, 17, 0);
        if (func_0045E0D0() || func_0045E160()) func_0045DE38();
        break;
    case 2:
        if (!D_00247820[0].pending || func_00453508(&D_00247820[0].delay)) {
            func_0045E1E0(0);
            func_0045DEE0();
        }
        break;
    }
}

