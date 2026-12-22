#include "common.h"
typedef struct PalCallbackQueue PalCallbackQueue;
typedef struct PalCallbackQueueEntry PalCallbackQueueEntry;

PalCallbackQueueEntry *func_L00_00700650(PalCallbackQueue *queue);

/* The byte member is an object-representation view of the existing opaque region. */
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(Type4) == 0x8B0) ? 1 : -1];
extern Type4 D_00172160;

typedef void (*Update)(u8 *);
typedef void (*SlotMethod)(u8 *, s32);

extern s32 D_0021DDB8, D_0022218C, D_0021E6B4;
extern u8 D_L00_002204C4[8];
extern void func_00473868(u8 *, s32, s32, f32);
extern void func_00473980(u8 *, s32, s32, s32, f32);
extern void func_005168E0(u8 *);
extern void func_00516AB8(u8 *, s32, s32);
extern void func_00516C30(u8 *, s32);
extern s64 func_L00_006CB920(u8 *, s32);
extern s32 func_005229A0(u8 *, u8, s32, void *);
extern void func_L00_006FF428(u8 *, s32);
extern void func_L00_006FF458(u8 *, s32);
extern void func_L00_007023C8(s32);

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

static inline s32 timed_out(Type4 *profile, u32 start)
{
    s32 result = 0;
    if ((s32)(start + 1200) < (s32)profile->region20.words.f218) result = 1;
    return result;
}

static inline s32 now(Type4 *profile)
{
    return (s32)profile->region20.words.f218;
}

static inline void update_queue(u8 *p)
{
    u8 *queue, *entry;
    u8 index;
    s32 result;

    func_L00_007023C8(F(p, s32, 0x26E4));
    queue = F(p, u8 *, 0x26E4);
    entry = F(queue, u8 *, 0x2C);
    index = p[0x2F10];
    if (entry && now(&D_00172160) >= F(entry, s32, 4) && index == entry[1]) {
        switch (entry[3]) {
        case 1:
            func_L00_006FF428(queue, index);
            result = 1;
            break;
        case 2:
            func_L00_006FF458(queue, index);
            result = 1;
            break;
        default:
            result = timed_out(&D_00172160, F(entry, u32, 4));
            break;
        }
        if (result) func_L00_00700650(F(p, PalCallbackQueue *, 0x26E4));
    }
}

static inline void update_slot(u8 *p, u8 *obj)
{
    u8 deferred = 0;
    D_L00_002204C4[7] = deferred;
    if (!D_L00_002204C4[2] || (F(p, s32, 0x2F10) & 7) == (D_0021DDB8 & 7) || p[0x266D] ||
        func_005229A0(p, 0, 1, 0) || func_L00_006CB920(p, 0) || F(obj, s16, 0xBC) == 0x18DF) {
        F(obj, Update, 0xA8)(obj);
    } else {
        deferred = 1;
        D_L00_002204C4[7] = deferred;
    }
    if (D_L00_002204C4[7]) {
        if (F(p, s32, 0x38C) >= 21) func_005168E0(p);
        if (obj[0x55] & 2) {
            if (obj[0x54] != 1 && F(obj, u8 *, 0x24)[0xC] >= 2)
                func_00473980(obj, 1, 2, 0, 0.0f);
            else if (D_0021E6B4 == 1)
                F(obj, s32, 0x48) = 0;
        }
    }
}

/* Update six player slots, process the first slot's queue and dispatch active object callbacks. */
void func_L00_006BAC80(u8 *p)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        u8 *slot = p + i * 0x50;
        u8 *obj = F(slot, u8 *, 0x22F0);
        if (obj) {
            switch (F(slot, s32, 0x2314)) {
            case 2:
                F(slot, s32, 0x2310)++;
                func_00516C30(p, i);
                if (((obj[0x55] & 2) || D_0021DDB8 < 10) && !obj[0x54] && F(obj, u8 *, 0x24)[0xC] >= 2) {
                    func_00473868(obj, 1, 2, 0.0f);
                    obj[0x55] &= 0xEF;
                    if (i == 0 && F(p, s32, 0x2318) == 2 && F(p, u8 *, 0x22F4)) {
                        func_00473868(F(p, u8 *, 0x22F4), 1, 2, 0.0f);
                        F(p, u8 *, 0x22F4)[0x55] &= 0xEF;
                    }
                }
                break;
            case 3:
                slot[0x230B]++;
                if ((obj[0x55] & 2) || i == 1 || i == 0)
                    func_00516AB8(p, i, D_0022218C + 2);
                break;
            }
            F(F(p, u8 *, 0x14), SlotMethod, 0x44)(p, i);
            if (!i) update_queue(p);
            if (F(p, s32, 0x1AE0) == 2 && p[0x266D] && !i && F(p, s32, 0x2318) != 1)
                continue;
            if (obj && obj[0x20] != 0xFE && obj[0x20] != 0xFD && i != 5 && F(obj, Update, 0xA8)) {
                update_slot(p, obj);
                if (!i && F(p, s32, 0x2318) == 2) {
                    obj = F(p, u8 *, 0x22F4);
                    if (obj) update_slot(p, obj);
                }
            }
        } else {
            func_00516C30(p, i);
        }
    }
}
