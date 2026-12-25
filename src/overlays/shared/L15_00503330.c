#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[0x74];
    u16 flags;
    u8 f76[0x46];
    s16 classId;
} Type1;

typedef struct {
    u8 f0[0x70];
    s32 mode;
    u8 f74[0x10];
    s16 count;
    u8 f86[0x16A];
    Type1 *objects[0];
} Type2;

typedef struct {
    u8 f0[0x31];
    u8 f31;
} Type3;

typedef struct {
    u8 f0[0x2EF0];
    Type3 *f2EF0;
} Type4;

extern Type2 D_0023C100;
extern Type4 *D_00362C38[11];
extern s32 current_level;
extern void func_L00_00596A28(s32, s32, u32, u32);
extern void func_L15_00500480(void);
extern void func_L00_00598118(s32);

/* Sets class-specific effects and resets a state byte on each player. */
void func_L15_00503330(void) {
    Type1 *object;
    s32 index;
    s32 remaining;
    Type4 *player;
    Type4 **slot;

    for (index = 0; index < D_0023C100.count; ++index) {
        s32 classId;

        object = D_0023C100.objects[index];
        if (object == NULL) {
            continue;
        }
        classId = object->classId;
        if (classId == 0x216A || classId == 0x2691 ||
            (classId == 0x2429 && current_level == 0x2574) ||
            classId == 0x20FD || classId == 0x2703 || classId == 0x2505) {
            func_L00_00596A28(index, 150, 0, 0);
        }
        if (object->classId == 0x216A || object->classId == 0x2691) {
            D_0023C100.objects[index]->flags |= 0x1000;
        }
        if (object->classId == 0xA) {
            Type1 *current = D_0023C100.objects[index];
            if (D_0023C100.mode == 2) {
                current->flags |= 0x1000;
            } else {
                current->flags |= 0x1002;
            }
            func_L00_00596A28(index, 110, 0x80306629, 0x8058B856);
        }
        if (object->classId == 0x243D) {
            func_L00_00596A28(index, 360, 0xC0808080, 0x80505050);
        }
        if (object->classId == 0x247F || object->classId == 0x24D9 ||
            object->classId == 0x24D5) {
            func_L00_00596A28(index, 90, 0xFFC0C0C0, 0xB0505050);
        }
    }

    func_L15_00500480();
    func_L00_00598118(0);
    player = D_00362C38[0];
    slot = D_00362C38;
    remaining = 9;
    do {
        ++slot;
        --remaining;
        if (player != NULL) {
            player->f2EF0->f31 = 0;
        }
        player = *slot;
    } while (remaining >= 0);
}
