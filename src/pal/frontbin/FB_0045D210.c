#include "common.h"
#include "pal/message_queue.h"

extern State D_0023F100[];
extern Queue D_0023F128;
extern s32 D_0021EE54, D_0021EE58;
extern Message *D_00221404;
extern Slot D_003D7B08[];
extern u8 *D_00336538[];
extern s32 D_00221550;

extern s32 func_FB_004535C8(s16 *);
extern void func_FB_0045E2B8(void);
extern void func_FB_0045E2A0(s32);
extern u32 func_FB_0045E808(void);
extern s32 func_FB_0045E420(s32);
extern void func_FB_0045E7D0(void);
extern s32 func_FB_0045E0E0(s32);
extern s32 func_FB_0045E310(s32);
extern void func_FB_0048B038(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_FB_0048A498(s32, s32, s32, void *, u32);
extern s32 func_FB_0048A738(f32, f32, void *, u32);
extern s32 func_FB_0048A7A8(s32, s32, f32, f32);
extern s32 func_FB_0045E840(void);
extern s32 func_FB_0047B9F8(s32, s32, s32);
extern s32 func_FB_0045E190(void);
extern s32 func_FB_0045E220(void);
extern void func_FB_0045DEF8(void);
extern void func_FB_0045DFA0(void);

/* Process the next frontend message and its sound and subtitle timers. */
void func_FB_0045D210(void)
{
    if (!D_0023F100[0].active) {
        if (func_FB_004535C8(&D_0023F100[0].wait)) {
            D_0023F100[0].active = 1;
        }
        return;
    }
    if (D_0021DE3C != 0 && D_0021DE3C != 4) return;
    if (!D_00171DB8.sound) func_FB_0045E2B8();
    D_0023F100[0].age++;
    switch (D_0023F100[0].mode) {
    case 0:
        if (D_0023F100[0].pending) {
            func_FB_0045E2A0(2);
            return;
        }
        while (!func_FB_0045E840()) {
            s32 index = func_FB_0045E808();
            if (D_0023F128.events[index].id == -1 || (D_0023F100[0].index = func_FB_0045E420(D_0023F128.events[index].id)) == -1) {
                func_FB_0045E7D0();
                continue;
            }

            D_0023F100[0].id = D_0023F128.events[index].id;
            D_0023F100[0].record = D_0023F128.events[index].record;
            D_0023F100[0].line = -1;
            if (!D_00171DB8.layout && D_00221404[D_0023F100[0].index].single != -1) {
                D_0023F100[0].line = func_FB_0045E420(D_00221404[D_0023F100[0].index].single);
                if (func_FB_0045E0E0(D_0023F128.events[index].id)) {
                    func_FB_0045E310(D_0023F128.events[index].id);
                } else if (D_0023F100[0].line != -1) {
                    func_FB_0045E310(D_00221404[D_0023F100[0].index].single);
                }
            }
            if (D_0023F100[0].line == -1 && D_0021EE54 == 0 && D_0021EE58 == 1 && D_00221404[D_0023F100[0].index].special != -1) {
                D_0023F100[0].line = func_FB_0045E420(D_00221404[D_0023F100[0].index].special);
                if (func_FB_0045E0E0(D_0023F128.events[index].id)) {
                    func_FB_0045E310(D_0023F128.events[index].id);
                } else if (D_0023F100[0].line != -1) {
                    func_FB_0045E310(D_00221404[D_0023F100[0].index].special);
                }
            }
            if (D_0023F100[0].line == -1 && D_00221404[D_0023F100[0].index].normal != -1) {
                D_0023F100[0].line = func_FB_0045E420(D_00221404[D_0023F100[0].index].normal);
                if (func_FB_0045E0E0(D_0023F128.events[index].id)) {
                    func_FB_0045E310(D_0023F128.events[index].id);
                } else if (D_0023F100[0].line != -1) {
                    func_FB_0045E310(D_00221404[D_0023F100[0].index].normal);
                }
            }
            if (D_0023F100[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = D_00336538[0]; i < PAL_PLAYER_SLOT_COUNT; player = D_00336538[++i]) {
                    if (player) {
                        s32 kind = D_003D7B08[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_FB_0045E2B8();
            if (D_00171DB8.sound) {
                u16 sound = D_00221404[D_0023F100[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00221404[D_0023F100[0].index].id != 0x3337 || D_00171DB8.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_0023F128.events[index].source;
                    s32 available, size;

                    func_FB_0048B038((s32)&D_00221550, id, 2, &available, &size, 0);
                    if (available) {
                        D_0023F100[0].handle = func_FB_0048A498((s32)&D_00221550, id, 2, source, flag);
                        if (D_0023F100[0].handle != 0xFFFFFFFFu && source) {
                            func_FB_0048A738(D_0023F128.events[index].x, D_0023F128.events[index].y, &D_00221550, D_0023F100[0].handle);
                            func_FB_0048A7A8((s32)&D_00221550, D_0023F100[0].handle, D_0023F128.events[index].nearDist, D_0023F128.events[index].farDist);
                        }
                    }
                }
            }
            if (D_0023F100[0].record >= 0) {
                updateRecord(D_0023F100[0].record);
            }
            func_FB_0045E7D0();
            if ((D_00171DB8.text && D_0023F100[0].line != -1) || D_0023F100[0].handle != 0xFFFFFFFFu) {
                if (D_0023F100[0].line != -1) {
                    u32 length = func_0011AB04(D_00221404[D_0023F100[0].line].text);
                    u32 frames = length << 5;
                    length <<= 3;
                    frames += length;
                    D_0023F100[0].duration = (frames + 2) / 6;
                }
                func_FB_0045E2A0(1);
                return;
            }
        }
        break;
    case 1:
        if (D_0023F100[0].line != -1) func_FB_0047B9F8(0, 17, 0);
        if (func_FB_0045E190() || func_FB_0045E220()) func_FB_0045DEF8();
        break;
    case 2:
        if (!D_0023F100[0].pending || func_FB_004535C8(&D_0023F100[0].delay)) {
            func_FB_0045E2A0(0);
            func_FB_0045DFA0();
        }
        break;
    }
}
