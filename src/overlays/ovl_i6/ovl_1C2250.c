#include "common.h"

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/overlays/ovl_i6/ovl_1C2250/func_i6_802C5800.s")

extern Gfx* func_i6_802C5C2C(Gfx*);
extern Gfx* func_i6_802C6B34(Gfx*);

Gfx* func_i6_802C5B74(Gfx* arg0) {
    if (D_801CE63C != 0) {
        D_801CE63C = 0;
        if ((gGameState == 0x32) && (gPrevGameState != 0x64)) {
            return func_80093C44(arg0);
        }
    }

    D_800DAB2C = 0;
    arg0 = func_i6_802C5C2C(Draw_WaterEffects(func_800949B8(func_8008FB74(arg0), gCourseID)));
    if (gGameState == 0x32) {
        func_i6_802C6B34(arg0);
    }
    return arg0;
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/overlays/ovl_i6/ovl_1C2250/func_i6_802C5C2C.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/overlays/ovl_i6/ovl_1C2250/func_i6_802C6B34.s")
