/* cflags: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division */
/* NOTE: UYA twin rac3 func_L00_0040DF00-class function (tier C; object+0x68 -> +0xAC in rac4); ported via speedup/port_full.py, offset fixed by hand */
#include "common.h"


 
extern s32 func_0038CB00(void *);

extern void func_003C2880(char *object);

/* from rac2-decomp's func_L00_0040DF00, renamed */
void func_L01_0041BF08(char *object)
{
    char *handle = *(char **)(object + 172);
    if (func_0038CB00(handle) == 0)
        func_0038CB00(handle + 4);
    else
        func_003C2880(object);
}
