#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} E12;

typedef struct Row {
    E12 e[64];
    u8 pad300[4];
} Row;

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

typedef struct Slot {
    u8 pad0[0x1B];
    u8 x1B;
} Slot;

extern s32 current_level;
s32 current_mission = 0;
s32 D_0021EBE4 = 0;
u8 D_0021EBF1 = 0;
extern s32 game_difficulty;
extern u32 D_0021DA70;
extern s32 D_00269940[];
extern u8 *hero_pointers[10];
extern Row level_progress[];
extern E_001F1480 message_records[];

extern void func_L01_00586138(void);
extern void func_L01_00586160(void);
extern void func_L01_00585DB0(void);
extern void func_L01_00585788(void);
extern void func_005271E8(u8 *);
extern void func_00527310(u8 *);
extern void *local_hero_get(s32);
extern void func_L01_00690CF8(void *);
extern Slot *func_L01_00584068(s32);
extern void func_L01_00666830(void);
extern void func_L01_00666908(void);
extern s32 func_L01_00586540(void);
extern void func_L01_0064F6C8(void);
extern void func_0045DEF0(void);
extern s32 func_004692C8(s32, s32);
extern void func_L00_006586F0();
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_0045C598(s32, s32, void (*)());
extern void func_L01_005868E0();
extern void func_L00_0066D810(s32, s32, s32, s32, s32);

/* Finishes the current mission: resets state, restores the heroes, marks it completed in the
   level progress, saves, and after every sixth try offers a lower difficulty. Returns the result
   of the completion action. */
s32 func_L01_005842A8(void)
{
    u8 *p;
    s32 i;
    s32 result;
    E12 *progress;
    E_001F1480 *message;
    u32 v;
    s32 n;

    func_L01_00586138();
    func_L01_00586160();
    func_L01_00585DB0();
    func_L01_00585788();
    if (current_level == 1 || current_level == 0x15) {
        for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
            if (p != NULL) {
                func_005271E8(p);
                func_00527310(p);
                *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            }
        }
        func_L01_00690CF8(local_hero_get(0));
    }
    if (func_L01_00584068(current_mission)->x1B != 0) {
        func_L01_00666830();
    }
    func_L01_00666908();
    result = func_L01_00586540();
    progress = (E12 *)((u8 *)level_progress + (current_mission * 12 + (current_level - 1) % 20 * 0x304));
    n = 2;
    if (!((progress->x8 >> n) & 1)) {
        D_0021EBF1 = 1;
    }
    progress->x8 |= 4;
    func_L01_0064F6C8();
    func_0045DEF0();
    func_004692C8(0, -1);
    func_L00_006586F0(current_level, D_00269940[0]);
    if (D_0021EBE4 > 0 && D_0021EBE4 % 6 == 0 && game_difficulty > 0) {
        if (!(message_records[1583].unk8 & (1 << ((current_level - 1) % 20)))) {
            message_request(0x2F4D, 0x62F, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (!(message_records[714].unk8 & (1 << ((current_level - 1) % 20)))) {
            func_0045C598(0x329E, 3, func_L01_005868E0);
            message = &message_records[714];
            if (message->count <= 0xFFFE) {
                message->count++;
            }
            v = D_0021DA70;
            if (message->unk4 < v) {
                message->unk4 = v;
            }
            message->unk8 = message->unk8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
        }
    }
    func_L00_0066D810(0, 0, 0, 0, 0);
    return result;
}
