/* cflags: -fno-schedule-insns2 -Wuninitialized */
#include "common.h"
#include "names/net.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef long long s128; typedef unsigned long long u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))


/* Returns element `index` of the page's shown element list. */
void *web_page_get_element(void *page, s32 index) {
    s32 var_5;
    void *var_2;

    var_2 = M2C_FIELD(page, void **, 0x6358);
    var_5 = index * 4;
    var_2 += var_5;
    var_2 = M2C_FIELD(var_2, void **, 8);
    return var_2;
}
