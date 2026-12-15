/* NOTE: found by decomp-permuter (VPS), verified EXACT */
#include "common.h"

extern u8 D_322FC8[];
extern u8 D_323130[];
extern s32 func_00505B20(void);
extern void func_004DC2C8(void);
extern void func_004A1170(void *);
extern void func_004A1440(void *, void *, s32);
extern s32 func_004DC7D8(void);
extern void func_004A1240(void *, s32);

s32 func_004DC200(void)
{
  u8 *record;
  int new_var;
  u8 *p;
  u8 *text;
  s32 i;
  s32 flags;
  record = D_322FC8 + (func_00505B20() * 0x168);
  func_004DC2C8();
  new_var = 0xE4;
  ;
  func_004A1170(record + new_var);
  for (i = 0; i < 9; i++)
  {
    text = D_323130 + (i * 0x24);
    if ((*text) != 0)
    {
      func_004A1440(record + new_var, text, -1);
    }
  }

  if ((*((s32 *) ((record + new_var) + 0x50))) > 0)
  {
    s32 entry = func_004DC7D8();
    func_004A1240(record + new_var, entry);
  }
  flags = *((s32 *) (record + 4));
  flags = (flags | 2) & (~1);
  *((s32 *) (record + 4)) = flags;
  return flags;
}


