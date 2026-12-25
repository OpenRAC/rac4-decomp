/* cflags:  */
typedef int s128 __attribute__((mode(TI)));
typedef struct { char pad0[0x30]; s128 value; float x; char pad1[0x1c]; float y; char pad2[0x70]; float a; float b; } Type1;
extern float func_0055D828(float, float);
extern void func_L01_00520938(int, s128);
extern void func_L01_005209A0(int, void *);
/* Passes two numbers of the record through func_0055D828 with their two other values, then sends
   the record's quadword and a vector of the results to func_L01_00520938 and func_L01_005209A0
   for slot `slot`. */
void func_L01_00563CF0(Type1 *p, int slot) {
    float v[4];
    v[0] = 0.0f;
    v[1] = p->y;
    v[2] = p->x;
    v[3] = 0.0f;
    v[1] = func_0055D828(v[1], p->a);
    v[2] = func_0055D828(v[2], p->b);
    func_L01_00520938(slot, p->value);
    func_L01_005209A0(slot, v);
}
