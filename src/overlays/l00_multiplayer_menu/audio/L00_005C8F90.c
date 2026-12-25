/* L00 version, adapted from the matched NTSC-U resident subtitle update and
 * PAL src/pal/game/ui/hud/0045D968.c. The U.S. rate is eight ticks per character. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/resident_data.h"
typedef struct Type001F1480 {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Type001F1480;

extern Type001F1480 message_records[];
extern u8 *hero_by_player[];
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

extern State D_00244D00[];
extern Queue D_00244D28;
extern Options D_00171D38;
extern s32 game_state, current_level;
extern u32 D_0021DA70;

extern Message *D_00222364;
extern Slot D_004C8A98[];

extern s32 func_L00_005BC9B8(s16 *);
extern void func_L00_005CA110(void);
extern void func_L00_005CA0F8(s32);
extern u32 func_L00_005CA660(void);
extern s32 func_L00_005CA278(s32);
extern void func_L00_005CA628(void);
extern s32 func_L00_005C9F38(s32);
extern s32 func_L00_005CA168(s32);
extern void func_L00_00600AB0(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_L00_005FFF10(s32, s32, s32, void *, u32);
extern s32 func_L00_006001B0(f32, f32, void *, u32);
extern s32 func_L00_00600220(s32, s32, f32, f32);
extern s32 libc_strlen(char *);
extern s32 func_L00_005CA698(void);
extern s32 func_L00_005F0FC0(s32, s32, s32);
extern s32 func_L00_005C9FE8(void);
extern s32 func_L00_005CA078(void);
extern void func_L00_005C9D50(void);
extern void func_L00_005C9DF8(void);

static inline void updateRecord(s32 record) {
    Type001F1480 *base = message_records;
    Type001F1480 *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
}


extern s32 is_multiplayer, D_0021E6B8;
extern u8 *hero_by_player[];
extern s32 D_00222548;

/* Advances the queued local message: waits for the start timer, picks the next event and its
   subtitle line for the current options, plays its sound, sets how long it shows and ends it
   after its delay. */
void func_L00_005C8F90(void)
{
    if (!D_00244D00[0].active) {
        if (func_L00_005BC9B8(&D_00244D00[0].wait)) {
            D_00244D00[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!D_00171D38.sound) func_L00_005CA110();
    D_00244D00[0].age++;
    switch (D_00244D00[0].mode) {
    case 0:
        if (D_00244D00[0].pending) {
            func_L00_005CA0F8(2);
            return;
        }
        while (!func_L00_005CA698()) {
            s32 index = func_L00_005CA660();
            if (D_00244D28.events[index].id == -1 || (D_00244D00[0].index = func_L00_005CA278(D_00244D28.events[index].id)) == -1) {
                func_L00_005CA628();
                continue;
            }

            D_00244D00[0].id = D_00244D28.events[index].id;
            D_00244D00[0].record = D_00244D28.events[index].record;
            D_00244D00[0].line = -1;
            if (!D_00171D38.layout && D_00222364[D_00244D00[0].index].single != -1) {
                D_00244D00[0].line = func_L00_005CA278(D_00222364[D_00244D00[0].index].single);
                if (func_L00_005C9F38(D_00244D28.events[index].id)) {
                    func_L00_005CA168(D_00244D28.events[index].id);
                } else if (D_00244D00[0].line != -1) {
                    func_L00_005CA168(D_00222364[D_00244D00[0].index].single);
                }
            }
            if (D_00244D00[0].line == -1 && is_multiplayer == 0 && D_0021E6B8 == 1 && D_00222364[D_00244D00[0].index].special != -1) {
                D_00244D00[0].line = func_L00_005CA278(D_00222364[D_00244D00[0].index].special);
                if (func_L00_005C9F38(D_00244D28.events[index].id)) {
                    func_L00_005CA168(D_00244D28.events[index].id);
                } else if (D_00244D00[0].line != -1) {
                    func_L00_005CA168(D_00222364[D_00244D00[0].index].special);
                }
            }
            if (D_00244D00[0].line == -1 && D_00222364[D_00244D00[0].index].normal != -1) {
                D_00244D00[0].line = func_L00_005CA278(D_00222364[D_00244D00[0].index].normal);
                if (func_L00_005C9F38(D_00244D28.events[index].id)) {
                    func_L00_005CA168(D_00244D28.events[index].id);
                } else if (D_00244D00[0].line != -1) {
                    func_L00_005CA168(D_00222364[D_00244D00[0].index].normal);
                }
            }
            if (D_00244D00[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = hero_by_player[0]; i < PLAYER_SLOT_COUNT; player = hero_by_player[++i]) {
                    if (player) {
                        s32 kind = D_004C8A98[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_L00_005CA110();
            if (D_00171D38.sound) {
                u16 sound = D_00222364[D_00244D00[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00222364[D_00244D00[0].index].id != 0x3337 || D_00171D38.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_00244D28.events[index].source;
                    s32 available, size;

                    func_L00_00600AB0((s32)&D_00222548, id, 2, &available, &size, 0);
                    if (available) {
                        D_00244D00[0].handle = func_L00_005FFF10((s32)&D_00222548, id, 2, source, flag);
                        if (D_00244D00[0].handle != 0xFFFFFFFFu && source) {
                            func_L00_006001B0(D_00244D28.events[index].x, D_00244D28.events[index].y, &D_00222548, D_00244D00[0].handle);
                            func_L00_00600220((s32)&D_00222548, D_00244D00[0].handle, D_00244D28.events[index].nearDist, D_00244D28.events[index].farDist);
                        }
                    }
                }
            }
            if (D_00244D00[0].record >= 0) {
                updateRecord(D_00244D00[0].record);
            }
            func_L00_005CA628();
            if ((D_00171D38.text && D_00244D00[0].line != -1) || D_00244D00[0].handle != 0xFFFFFFFFu) {
                if (D_00244D00[0].line != -1) {
                    u32 length = libc_strlen(D_00222364[D_00244D00[0].line].text);
                    D_00244D00[0].duration = length << 3;
                }
                func_L00_005CA0F8(1);
                return;
            }
        }
        break;
    case 1:
        if (D_00244D00[0].line != -1) func_L00_005F0FC0(0, 17, 0);
        if (func_L00_005C9FE8() || func_L00_005CA078()) func_L00_005C9D50();
        break;
    case 2:
        if (!D_00244D00[0].pending || func_L00_005BC9B8(&D_00244D00[0].delay)) {
            func_L00_005CA0F8(0);
            func_L00_005C9DF8();
        }
        break;
    }
}

