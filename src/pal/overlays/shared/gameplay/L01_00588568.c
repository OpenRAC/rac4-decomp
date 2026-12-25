#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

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
s32 D_0021EC64 = 0;
u8 D_0021EC71 = 0;
extern s32 game_difficulty;
extern u32 D_0021DAF0;
extern s32 D_00269A40[];
extern u8 *hero_pointers[10];
extern Row level_progress[];
extern E_001F1480 message_records[];

extern void func_L01_0058A3F8(void);
extern void func_L01_0058A420(void);
extern void func_L01_0058A070(void);
extern void func_L01_00589A48(void);
extern void func_005283E0(u8 *);
extern void func_00528508(u8 *);
extern void *func_00511CC0(s32);
extern void func_L01_00696078(void *);
extern Slot *func_L01_00588328(s32);
extern void func_L01_0066B9C8(void);
extern void func_L01_0066BAA0(void);
extern s32 func_L01_0058A800(void);
extern void func_L01_006547F8(void);
extern void func_0045E708(void);
extern s32 func_00469B80(s32, s32);
extern void func_L00_00637818();
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_0045CD90(s32, s32, void (*)());
extern void func_L01_0058ABA0();
extern void func_L00_00670E18(s32, s32, s32, s32, s32);

/* Finishes the current mission: resets state, restores the heroes, marks it completed in the
   level progress, saves, and after every sixth try offers a lower difficulty. Returns the result
   of the completion action. */
s32 func_L01_00588568(void)
{
    u8 *p;
    s32 i;
    s32 result;
    E12 *progress;
    E_001F1480 *message;
    u32 v;
    s32 n;

    func_L01_0058A3F8();
    func_L01_0058A420();
    func_L01_0058A070();
    func_L01_00589A48();
    if (current_level == 1 || current_level == 0x15) {
        for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
            if (p != NULL) {
                func_005283E0(p);
                func_00528508(p);
                *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            }
        }
        func_L01_00696078(func_00511CC0(0));
    }
    if (func_L01_00588328(current_mission)->x1B != 0) {
        func_L01_0066B9C8();
    }
    func_L01_0066BAA0();
    result = func_L01_0058A800();
    progress = (E12 *)((u8 *)level_progress + (current_mission * 12 + (current_level - 1) % 20 * 0x304));
    n = 2;
    if (!((progress->x8 >> n) & 1)) {
        D_0021EC71 = 1;
    }
    progress->x8 |= 4;
    func_L01_006547F8();
    func_0045E708();
    func_00469B80(0, -1);
    func_L00_00637818(current_level, D_00269A40[0]);
    if (D_0021EC64 > 0 && D_0021EC64 % 6 == 0 && game_difficulty > 0) {
        if (!(message_records[1583].unk8 & (1 << ((current_level - 1) % 20)))) {
            func_0045DFC8(0x2F4D, 0x62F, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (!(message_records[714].unk8 & (1 << ((current_level - 1) % 20)))) {
            func_0045CD90(0x329E, 3, func_L01_0058ABA0);
            message = &message_records[714];
            if (message->count <= 0xFFFE) {
                message->count++;
            }
            v = D_0021DAF0;
            if (message->unk4 < v) {
                message->unk4 = v;
            }
            message->unk8 = message->unk8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
        }
    }
    func_L00_00670E18(0, 0, 0, 0, 0);
    return result;
}
