#include "common.h"
#include "pal/message_queue.h"

extern s32 D_0021EE54, D_0021EE58;
extern u8 *D_003367B8[];
extern s32 D_002215D0;

/* Process the next frontend message and its sound and subtitle timers. */
void func_0045D968(void)
{
    if (!D_0023F380[0].active) {
        if (func_00453D20(&D_0023F380[0].wait)) {
            D_0023F380[0].active = 1;
        }
        return;
    }
    if (D_0021DE3C != 0 && D_0021DE3C != 4) return;
    if (!D_00171DB8.sound) func_0045E1F8();
    D_0023F380[0].age++;
    switch (D_0023F380[0].mode) {
    case 0:
        if (D_0023F380[0].pending) {
            func_0045E1E0(2);
            return;
        }
        while (!func_0045E780()) {
            s32 index = func_0045E748();
            if (D_0023F3A8.events[index].id == -1 || (D_0023F380[0].index = func_0045EB78(D_0023F3A8.events[index].id)) == -1) {
                func_0045E710();
                continue;
            }

            D_0023F380[0].id = D_0023F3A8.events[index].id;
            D_0023F380[0].record = D_0023F3A8.events[index].record;
            D_0023F380[0].line = -1;
            if (!D_00171DB8.layout && D_00221484[D_0023F380[0].index].single != -1) {
                D_0023F380[0].line = func_0045EB78(D_00221484[D_0023F380[0].index].single);
                if (func_0045E020(D_0023F3A8.events[index].id)) {
                    func_0045EA68(D_0023F3A8.events[index].id);
                } else if (D_0023F380[0].line != -1) {
                    func_0045EA68(D_00221484[D_0023F380[0].index].single);
                }
            }
            if (D_0023F380[0].line == -1 && D_0021EE54 == 0 && D_0021EE58 == 1 && D_00221484[D_0023F380[0].index].special != -1) {
                D_0023F380[0].line = func_0045EB78(D_00221484[D_0023F380[0].index].special);
                if (func_0045E020(D_0023F3A8.events[index].id)) {
                    func_0045EA68(D_0023F3A8.events[index].id);
                } else if (D_0023F380[0].line != -1) {
                    func_0045EA68(D_00221484[D_0023F380[0].index].special);
                }
            }
            if (D_0023F380[0].line == -1 && D_00221484[D_0023F380[0].index].normal != -1) {
                D_0023F380[0].line = func_0045EB78(D_00221484[D_0023F380[0].index].normal);
                if (func_0045E020(D_0023F3A8.events[index].id)) {
                    func_0045EA68(D_0023F3A8.events[index].id);
                } else if (D_0023F380[0].line != -1) {
                    func_0045EA68(D_00221484[D_0023F380[0].index].normal);
                }
            }
            if (D_0023F380[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = D_003367B8[0]; i < PAL_PLAYER_SLOT_COUNT; player = D_003367B8[++i]) {
                    if (player) {
                        s32 kind = D_003D7DC8[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_0045E1F8();
            if (D_00171DB8.sound) {
                u16 sound = D_00221484[D_0023F380[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00221484[D_0023F380[0].index].id != 0x3337 || D_00171DB8.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_0023F3A8.events[index].source;
                    s32 available, size;

                    func_0048B778((s32)&D_002215D0, id, 2, &available, &size, 0);
                    if (available) {
                        D_0023F380[0].handle = func_0048A120((s32)&D_002215D0, id, 2, source, flag);
                        if (D_0023F380[0].handle != 0xFFFFFFFFu && source) {
                            func_0048A3C0(D_0023F3A8.events[index].x, D_0023F3A8.events[index].y, &D_002215D0, D_0023F380[0].handle);
                            func_0048A430((s32)&D_002215D0, D_0023F380[0].handle, D_0023F3A8.events[index].nearDist, D_0023F3A8.events[index].farDist);
                        }
                    }
                }
            }
            if (D_0023F380[0].record >= 0) {
                updateRecord(D_0023F380[0].record);
            }
            func_0045E710();
            if ((D_00171DB8.text && D_0023F380[0].line != -1) || D_0023F380[0].handle != 0xFFFFFFFFu) {
                if (D_0023F380[0].line != -1) {
                    u32 length = func_0011AB04(D_00221484[D_0023F380[0].line].text);
                    u32 frames = length << 5;
                    length <<= 3;
                    frames += length;
                    D_0023F380[0].duration = (frames + 2) / 6;
                }
                func_0045E1E0(1);
                return;
            }
        }
        break;
    case 1:
        if (D_0023F380[0].line != -1) func_0047B7F8(0, 17, 0);
        if (func_0045E8E8() || func_0045E978()) func_0045DE38();
        break;
    case 2:
        if (!D_0023F380[0].pending || func_00453D20(&D_0023F380[0].delay)) {
            func_0045E1E0(0);
            func_0045DEE0();
        }
        break;
    }
}
