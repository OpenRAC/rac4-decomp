#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern float math_random_curved_scale(float scale);
extern int random_next_int(void);

/* from rac3-decomp's func_L01_00443AC0 */
float math_random_curved_scale(float scale)
{
  float r = ((float) (0xFFF & (random_next_int() >> 16))) * (1.0f / 4096.0f);
  float new_var;
  new_var = r * r;
  new_var = 1.0f - new_var;
  return new_var * scale;
}
