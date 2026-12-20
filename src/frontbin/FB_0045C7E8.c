/* Adapted from independently verified project NTSC-U resident subtitle updater 0045D168; this proof is frontbin only. */
/* Adapted from the PAL subtitle update in merged src/pal/game/0045D968.c.
 * NTSC-U uses eight duration ticks per character rather than the PAL rate. */
#include "common.h"
typedef struct Type001F1480 {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Type001F1480;

extern Type001F1480 D_001F1400[];
extern u8 *D_003365B8[];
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

extern State D_0023F080[];
extern Queue D_0023F0A8;
extern Options D_00171D38;
extern s32 D_0021DDB4, D_0021DE10;
extern u32 D_0021DA70;

extern Message *D_00221384;
extern Slot D_003D7B48[];

extern s32 func_FB_00452B88(s16 *);
extern void func_FB_0045D878(void);
extern void func_FB_0045D860(s32);
extern u32 func_FB_0045DDC8(void);
extern s32 func_FB_0045D9E0(s32);
extern void func_FB_0045DD90(void);
extern s32 func_FB_0045D6A0(s32);
extern s32 func_FB_0045D8D0(s32);
extern void func_FB_004899B0(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_FB_00488E10(s32, s32, s32, void *, u32);
extern s32 func_FB_004890B0(f32, f32, void *, u32);
extern s32 func_FB_00489120(s32, s32, f32, f32);
extern s32 func_0011AB04(char *);
extern s32 func_FB_0045DE00(void);
extern s32 func_FB_0047A5B8(s32, s32, s32);
extern s32 func_FB_0045D750(void);
extern s32 func_FB_0045D7E0(void);
extern void func_FB_0045D4B8(void);
extern void func_FB_0045D560(void);

static inline void updateRecord(s32 record) {
    Type001F1480 *base = D_001F1400;
    Type001F1480 *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
}


extern s32 D_0021EDC4, D_0021EDC8;
extern u8 *D_003365B8[];
extern s32 D_002214D0;

/* Process the next frontend message and its sound and subtitle timers. */
void func_FB_0045C7E8(void)
{
    if (!D_0023F080[0].active) {
        if (func_FB_00452B88(&D_0023F080[0].wait)) {
            D_0023F080[0].active = 1;
        }
        return;
    }
    if (D_0021DDB4 != 0 && D_0021DDB4 != 4) return;
    if (!D_00171D38.sound) func_FB_0045D878();
    D_0023F080[0].age++;
    switch (D_0023F080[0].mode) {
    case 0:
        if (D_0023F080[0].pending) {
            func_FB_0045D860(2);
            return;
        }
        while (!func_FB_0045DE00()) {
            s32 index = func_FB_0045DDC8();
            if (D_0023F0A8.events[index].id == -1 || (D_0023F080[0].index = func_FB_0045D9E0(D_0023F0A8.events[index].id)) == -1) {
                func_FB_0045DD90();
                continue;
            }

            D_0023F080[0].id = D_0023F0A8.events[index].id;
            D_0023F080[0].record = D_0023F0A8.events[index].record;
            D_0023F080[0].line = -1;
            if (!D_00171D38.layout && D_00221384[D_0023F080[0].index].single != -1) {
                D_0023F080[0].line = func_FB_0045D9E0(D_00221384[D_0023F080[0].index].single);
                if (func_FB_0045D6A0(D_0023F0A8.events[index].id)) {
                    func_FB_0045D8D0(D_0023F0A8.events[index].id);
                } else if (D_0023F080[0].line != -1) {
                    func_FB_0045D8D0(D_00221384[D_0023F080[0].index].single);
                }
            }
            if (D_0023F080[0].line == -1 && D_0021EDC4 == 0 && D_0021EDC8 == 1 && D_00221384[D_0023F080[0].index].special != -1) {
                D_0023F080[0].line = func_FB_0045D9E0(D_00221384[D_0023F080[0].index].special);
                if (func_FB_0045D6A0(D_0023F0A8.events[index].id)) {
                    func_FB_0045D8D0(D_0023F0A8.events[index].id);
                } else if (D_0023F080[0].line != -1) {
                    func_FB_0045D8D0(D_00221384[D_0023F080[0].index].special);
                }
            }
            if (D_0023F080[0].line == -1 && D_00221384[D_0023F080[0].index].normal != -1) {
                D_0023F080[0].line = func_FB_0045D9E0(D_00221384[D_0023F080[0].index].normal);
                if (func_FB_0045D6A0(D_0023F0A8.events[index].id)) {
                    func_FB_0045D8D0(D_0023F0A8.events[index].id);
                } else if (D_0023F080[0].line != -1) {
                    func_FB_0045D8D0(D_00221384[D_0023F080[0].index].normal);
                }
            }
            if (D_0023F080[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = D_003365B8[0]; i < PLAYER_SLOT_COUNT; player = D_003365B8[++i]) {
                    if (player) {
                        s32 kind = D_003D7B48[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_FB_0045D878();
            if (D_00171D38.sound) {
                u16 sound = D_00221384[D_0023F080[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00221384[D_0023F080[0].index].id != 0x3337 || D_00171D38.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_0023F0A8.events[index].source;
                    s32 available, size;

                    func_FB_004899B0((s32)&D_002214D0, id, 2, &available, &size, 0);
                    if (available) {
                        D_0023F080[0].handle = func_FB_00488E10((s32)&D_002214D0, id, 2, source, flag);
                        if (D_0023F080[0].handle != 0xFFFFFFFFu && source) {
                            func_FB_004890B0(D_0023F0A8.events[index].x, D_0023F0A8.events[index].y, &D_002214D0, D_0023F080[0].handle);
                            func_FB_00489120((s32)&D_002214D0, D_0023F080[0].handle, D_0023F0A8.events[index].nearDist, D_0023F0A8.events[index].farDist);
                        }
                    }
                }
            }
            if (D_0023F080[0].record >= 0) {
                updateRecord(D_0023F080[0].record);
            }
            func_FB_0045DD90();
            if ((D_00171D38.text && D_0023F080[0].line != -1) || D_0023F080[0].handle != 0xFFFFFFFFu) {
                if (D_0023F080[0].line != -1) {
                    u32 length = func_0011AB04(D_00221384[D_0023F080[0].line].text);
                    D_0023F080[0].duration = length << 3;
                }
                func_FB_0045D860(1);
                return;
            }
        }
        break;
    case 1:
        if (D_0023F080[0].line != -1) func_FB_0047A5B8(0, 17, 0);
        if (func_FB_0045D750() || func_FB_0045D7E0()) func_FB_0045D4B8();
        break;
    case 2:
        if (!D_0023F080[0].pending || func_FB_00452B88(&D_0023F080[0].delay)) {
            func_FB_0045D860(0);
            func_FB_0045D560();
        }
        break;
    }
}


