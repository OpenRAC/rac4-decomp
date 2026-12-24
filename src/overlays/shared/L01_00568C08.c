#include "common.h"
extern void *func_0046D428(s32, s32, s32);

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
} Rule;

typedef struct {
    s32 f00;
    s32 f04;
} ClassPair;

typedef struct {
    u8 pad00[0x14];
    s32 (*condition)(void);
} RuleCallback;

typedef struct {
    u8 pad00[0xBC];
    u16 classId;
} SceneObject;

extern s32 func_0045CEC8(s32 id);
extern s32 func_0054AB98(s32 id, s32 *value);
extern s32 func_L01_005926C8(void *object, s32 to, s32 from);
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern ClassPair D_L01_003BAC08[];
extern Rule D_L01_003BAC60[];
s32 D_0021E824 = 0;
s32 D_0021E828 = 0;

/* Unless a mode callback takes over or the object is class 0x2726/0x2727, looks up the object class
 * in the replacement rules for the current level and swaps its class when a rule applies. */
void func_L01_00568C08(SceneObject *object)
{
    RuleCallback *callback;
    s32 found;
    s32 i;
    s32 t;

    callback = func_0046D428(0x20A3, 0x10, 0x1C);
    if (callback != NULL && callback->condition != NULL && callback->condition() != 0)
        return;
    if (object->classId == 0x2726 || object->classId == 0x2727)
        return;
    found = 0;
    i = 0;
    func_0045CEC8((s16)object->classId);
    for (; D_L01_003BAC60[i].f00 != -1; i++) {
        Rule *rule = &D_L01_003BAC60[i];
        if ((s16)object->classId == D_L01_003BAC08[rule->f00].f00) {
            t = rule->f04;
            if (D_0021E824 == 0 && D_0021E828 == 1 ? D_0021DE10 - 0x14 == t : D_0021DE10 == t) {
                if (rule->f08 == 0 || func_0054AB98(rule->f08, NULL) == D_0021EBD8) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (found)
        func_L01_005926C8(object, D_L01_003BAC08[D_L01_003BAC60[i].f00].f04,
                          D_L01_003BAC08[D_L01_003BAC60[i].f00].f00);
}
