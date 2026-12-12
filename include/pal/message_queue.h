#ifndef PAL_MESSAGE_QUEUE_H
#define PAL_MESSAGE_QUEUE_H

#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/player_slots.h"
#include "pal/global_002215D0.h"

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

extern State D_0023F380[];
extern Queue D_0023F3A8;
extern Options D_00171DB8;
extern s32 D_0021DE3C, D_0021DE98;
extern u32 D_0021DAF0;
extern s32 D_0021E8A4, D_0021E8A8;
extern Message *D_00221484;
extern Slot D_003D7DC8[];

extern s32 func_00453D20(s16 *);
extern void func_0045E1F8(void);
extern void func_0045E1E0(s32);
extern u32 func_0045E748(void);
extern s32 func_0045EB78(s32);
extern void func_0045E710(void);
extern s32 func_0045E020(s32);
extern s32 func_0045EA68(s32);
extern void func_0048B778(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_0048A120(s32, s32, s32, void *, u32);
extern s32 func_0048A3C0(f32, f32, void *, u32);
extern s32 func_0048A430(s32, s32, f32, f32);
extern s32 func_0011AB04(char *);
extern s32 func_0045E780(void);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 func_0045E8E8(void);
extern s32 func_0045E978(void);
extern void func_0045DE38(void);
extern void func_0045DEE0(void);

static inline void updateRecord(s32 record) {
    Type001F1480 *base = D_001F1480;
    Type001F1480 *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DAF0;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
}

#endif
