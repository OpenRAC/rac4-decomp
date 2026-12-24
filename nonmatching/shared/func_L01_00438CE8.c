/* Not matching yet: SIZE ours 680 / disc 684 (tools/try_func.py func_L01_00438CE8 --diff). Not part of the build. */
/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "vu0.h"
extern u8 *D_00298958[];
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0035FEC8;
extern u8 D_00142637[];
typedef struct { u8 pad; u8 kind; u8 rest[238]; } Row_0035FEC8;
extern Row_0035FEC8 D_L01_002C5600_0035FEC8[];

void func_L01_00438CE8(u8 *blast) {
    extern void func_003C5180(void *,void *,s32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *,f32,f32,f32);
    extern f32 func_L00_005EC1D0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern u8 *func_00494078(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    extern void func_00382580(void *,f32,f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void *func_00494B40(void *,void *,s32,f32);
    V_0035FEC8 scratch,vel,pos;
    s32 i,gun_level;
    f32 yaw,pitch,size;
    u8 *particle;
    s32 color;
    func_003C5180(blast+16,&scratch,1);
    gun_level=((Row_0035FEC8 *)(D_00142637[0]*sizeof(Row_0035FEC8)+(s32)D_L01_002C5600_0035FEC8))->kind;
    for(i=2;i>=0;i--) {
        pitch=func_003824E0(-0.9599310755729675f,-1.3962633609771729f);
        yaw=func_00382538();
        func_00382760(&vel,func_003824E0(0.0f,0.5f)*0.016704103f,yaw,pitch);
        size=func_003824E0(0.65f,0.85f)*210000.0f;
        pos.x=*(f32 *)(blast+16)+func_L00_005EC1D0(0.0f,0.3f);
        pos.y=*(f32 *)(blast+20)+func_L00_005EC1D0(0.0f,0.3f);
        pos.z=*(f32 *)(blast+24)+func_L00_005EC1D0(0.0f,0.3f);
        color=0x28323232;
        if(gun_level>=2) color=(color&0xFF000000)|0x204080;
        particle=func_00494078(&pos,&vel,color,0x08101010,size,0.5f,func_00382498(12,25),1,1,-1,1);
        if(particle) {
            particle[2]=D_00298958[0x5b][1];
            if(gun_level==2) particle[2]=D_00298958[0x5b][3];
            if(gun_level==3) particle[2]=D_00298958[0x5b][3];
        }
    }
    func_00382580(&vel,0.0f,0.025f);
    vec_add_ab(&vel,&vel,blast+16);
    vec_sub_ab(&pos,blast+16,&vel);
    func_0038CF68(&pos,&pos,-0.015000000596046448f);
    func_00494B40(&vel,&pos,20,5.0f);
}
