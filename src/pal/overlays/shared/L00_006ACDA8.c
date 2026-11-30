#include "common.h"
#include "pal/profile_001721E0.h"

extern u8 D_00171E74[];
extern s32 D_L00_0021DE50;
extern u8 D_L00_00220548;
extern void func_0015EEF0(s32);
extern void func_0015EEF8(s32);
extern s32 func_0015A1A0(u8 *);
extern s32 func_0015AA88(void);
extern void func_L00_006F24F0();
extern void func_L00_006F2DE8(s32 *);
extern void func_L00_00702CA8(void);
extern void func_L00_006A9690(void);
extern void func_L00_006AA088(void);
extern void func_L00_006AA0D8(s32, s32);
extern void func_L00_006F5408(void);
extern void func_L00_006EF9E0(void);
extern void func_L00_006F5998(void);

static inline void initialize_actor_pools(s32 clearFlag) {
    func_L00_006F5408();
    if (clearFlag != 0) {
        D_L00_00220548 = 0;
    }
    func_L00_006EF9E0();
    func_L00_006F5998();
}

/* Install the overlay callbacks and initialize its tables. */
void func_L00_006ACDA8(void) {
    D_00171E74[0] = 0;
    D_L00_0021DE50 = 5;
    func_0015EEF0((s32)func_L00_006F24F0);
    func_0015EEF8((s32)func_L00_006F2DE8);
    func_L00_00702CA8();
    func_L00_006A9690();
    func_L00_006AA088();
    initialize_actor_pools(1);
}

/* Reset profile state before initializing the overlay tables. */
void func_L00_006ACE18(void) {
    Type4 *profile = &D_001721E0;

    profile->f258 = 1;
    profile->f25C = 1;
    profile->f1C = 1;
    profile->f228 = 0;
    profile->f6C9[0] = 0;
    func_0015A1A0(NULL);
    func_0015AA88();
    if (*(s32 *)profile->region20.bytes >= 2) {
        D_00171E74[0] = 0;
    }
    func_L00_00702CA8();
    func_L00_006AA088();
    func_L00_006AA0D8(0, 0);
    initialize_actor_pools(0);
}
