#include "common.h"

typedef struct UnkStruct_801DB024 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} UnkStruct_801DB024;

typedef struct UnkStruct_801DB0E4_arg0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC[3];
    f32 unk14[3];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} UnkStruct_801DB0E4_arg0;

typedef struct UnkStruct_801DB0E4_arg1 {
    f32 unk0[3];
    f32 unk4[3];
    f32 unk18;
    s32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} UnkStruct_801DB0E4_arg1;

typedef struct UnkStruct_801DBF68_s0 {
    s32 unk0;
    s32 unk4;
    struct UnkStruct_801DB0E4_arg1* unk8;
    s8 pad[0x1C];
} UnkStruct_801DBF68_s0;

typedef struct UnkStruct_801DBF68 {
    UnkStruct_801DBF68_s0 unk0[4];
} UnkStruct_801DBF68;

extern struct UnkStruct_801DBF68 D_80225CF4;

void func_800AB92C(void);

#define ANG_NORMALIZE_1(x) (x < 0.0f ? 360.0f : 0.0f)
#define ANG_NORMALIZE_2(x) (x > 360.0f ? -360.0f : 0.0f)

#define SIGNF(x) (x >= 0 ? 1.0f : -1.0f)

extern s32 D_80228110;
extern struct UnkStruct_801DB0E4_arg0 D_80228190;
extern s32 D_802287A8;
extern s32 D_802287AC;

// TODO: Improve these matches
void func_801DAFA0(void** arg0, s32 arg1) {
    *(f32*) (((u8*) (*arg0)) + 0x50) = 3.0f;
}

void func_801DAFB8(void* arg0) {
    u32 randVal;
    u32 result;
    void* savedArg0 = arg0;

    randVal = SysUtils_Rand();
    if ((randVal & 7) != 0) {
        result = SysUtils_Rand();
        *(u32*) ((u8*) savedArg0 + 8) = result % 15;
        return;
    }

    result = SysUtils_Rand();
    *(u32*) ((u8*) savedArg0 + 8) = (result % 19) + 0x19;
}

void func_801DB024(struct UnkStruct_801DB0E4_arg0* arg0) {
    if ((arg0->unk8 >= 0) && (((arg0->unk8 < 0x10)))) {
        arg0->unk8 += 2;
        if (arg0->unk8 >= 0x10) {
            if (SysUtils_Rand() & 7) {
                arg0->unk8 = 0;
            } else {
                arg0->unk8 = 0x10;
            }
        }
    } else {
        if ((arg0->unk8 >= 0x19) && (((arg0->unk8 < 0x2D)))) {
            arg0->unk8++;
            if (arg0->unk8 >= 0x2D) {
                if (SysUtils_Rand() & 0xF) {
                    arg0->unk8 = 0x2D;
                    return;
                }
                arg0->unk8 = 0x19;
            }
        } else {
            arg0->unk8++;
            if (arg0->unk8 >= 0x37) {
                arg0->unk8 = 0;
            }
        }
    }
}

void func_801DB0E4(struct UnkStruct_801DB0E4_arg0* arg0, struct UnkStruct_801DB0E4_arg1* arg1, s32* arg2) {
    f32 vec[3];
    f32 magnitud;
    s32 i;

    arg0->unk0 = 3;
    arg0->unk4 = 0;

    func_801DAFB8(arg0);

    for (i = 0; i < 3; i++) {
        arg0->unkC[i] = arg1->unk0[i];
        vec[i] = arg1->unk4[i] - arg1->unk0[i];
    }

    magnitud = sqrtf(SQ(vec[0]) + SQ(vec[1]) + SQ(vec[2]));

    for (i = 0; i < 3; i++) {
        arg0->unk14[i] = vec[i] / magnitud;
    }

    arg0->unk24 = 0.0f;
    arg0->unk28 = 1.0f;
    arg0->unk2C = 0.0f;
    arg0->unk30 = 0.1f;

    *arg2 = arg1->unk1C;
}

void func_801DB1DC(struct UnkStruct_801DB0E4_arg0* arg0, struct UnkStruct_801DB0E4_arg1* arg1, s32* arg2) {
    s32 i;

    func_801DB024(arg0);

    if (*arg2 > 0) {
        for (i = 0; i < 3; i++) {
            arg0->unkC[i] += arg0->unk14[i] * arg1->unk18;
        }
        return;
    }

    arg0->unk0 = 0;
}

void func_801DB284(struct UnkStruct_801DB0E4_arg0* arg0, struct UnkStruct_801DB0E4_arg1* arg1, f32 arg2[1][2],
                   s32 arg3) {
    s32 var_s1;
    s32 var_s6;

    for (var_s6 = 0; var_s6 < arg3; var_s6++, arg0++) {
        arg0->unk0 = 3;
        arg0->unk4 = 0;

        func_801DAFB8(arg0);

        for (var_s1 = 0; var_s1 < 3; var_s1++) {
            arg0->unkC[var_s1] = ((arg1->unk0[var_s1] + arg1->unk4[var_s1]) - (arg1->unk4[var_s1 + 3] * 0.5f)) +
                                 (((f32) (SysUtils_Rand() % 256) / 256) * arg1->unk4[var_s1 + 3]);
        }

        arg0->unk30 = 0.1f;
        arg2[var_s6][0] = SysUtils_Rand() % 360;
        arg2[var_s6][1] = SysUtils_Rand() % 360;
    }
}

void func_801DB430(struct UnkStruct_801DB0E4_arg0* arg0, struct UnkStruct_801DB0E4_arg1* arg1, f32 arg2[1][2],
                   s32 arg3) {
    f32 magnitude; // f20
    s32 i;
    f32 vec[3];
    s32 j;

    for (i = 0; i < arg3; i++, arg0++) {
        func_801DB024(arg0);
        vec[0] = COS((s32) ((arg2[i][0] * 4096.0f) / 360.0f));
        vec[2] = SIN((s32) ((arg2[i][0] * 4096.0f) / 360.0f));
        vec[1] =
            (SIN((s32) ((arg2[i][1] * 4096.0f) / 360.0f)) * arg1->unk30) * (1.0f - ((SysUtils_Rand() & 3) / 20.0f));

        if (vec[1] * ((arg1->unk0[1] - arg0->unkC[1])) > 0) {
            vec[1] *= 1.2f;
        }

        magnitude = sqrtf(SQ(vec[0]) + SQ(vec[1]) + SQ(vec[2]));

        for (j = 0; j < 3; j++) {
            arg0->unk14[j] = vec[j] / magnitude;
            arg0->unkC[j] += arg0->unk14[j] * (arg1->unk24 + (f32) (SysUtils_Rand() & 1));
        }

        vec[0] = arg1->unk0[0] - arg0->unkC[0];

        vec[2] = arg1->unk0[2] - arg0->unkC[2];

        magnitude = sqrtf(SQ(vec[0]) + SQ(vec[2]));

        if (magnitude > 0.0f) {
            magnitude = 1 / magnitude;
        }

        vec[0] *= magnitude * 3.0f;
        vec[2] *= magnitude * 3.0f;
        vec[1] = arg1->unk24 / arg1->unk28;

        magnitude = sqrtf(SQ(vec[0]) + SQ(vec[1]) + SQ(vec[2]));

        arg0->unk24 = vec[0] / magnitude;
        arg0->unk28 = vec[1] / magnitude;
        arg0->unk2C = vec[2] / magnitude;

        magnitude = (arg0->unk14[0] * vec[2]) - (arg0->unk14[2] * vec[0]);

        arg2[i][0] += (SIGNF(magnitude) * (arg1->unk28 + (SysUtils_Rand() % 31U * 0.125f)));
        arg2[i][0] += ANG_NORMALIZE_2(arg2[i][0]) + ANG_NORMALIZE_1(arg2[i][0]);
        arg2[i][1] += ((arg1->unk2C * (0.9f + ((f32) (SysUtils_Rand() & 3) / 20.0f))));
        arg2[i][1] += ANG_NORMALIZE_2(arg2[i][1]);
    }
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DB8F0.s")

void func_801DBF68(struct UnkStruct_801DB0E4_arg0* arg0) {
    s32 var_s2;
    UnkStruct_801DBF68 sp4C = D_80225CF4;
    s32 i;

    if (arg0->unk8 == 0) {
        func_800AB92C();
    }

    for (var_s2 = 0; var_s2 < D_802287AC; var_s2++) {
        if ((arg0->unk8 >= sp4C.unk0[var_s2].unk0) && (arg0->unk8 < sp4C.unk0[var_s2].unk4)) {
            D_802287A8 = 1;

            if (arg0->unk8 == sp4C.unk0[var_s2].unk0) {
                func_801DB0E4(&D_80228190, (UnkStruct_801DB0E4_arg1*) &sp4C.unk0[var_s2].unk8, &D_80228110);
            }
            func_801DB1DC(&D_80228190, (UnkStruct_801DB0E4_arg1*) &sp4C.unk0[var_s2].unk8, &D_80228110);
        }
    }
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DC0AC.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DC274.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DC404.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DC5A8.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DC60C.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DCD34.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DD2D0.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DD6B4.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DD85C.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DDA24.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DDAB8.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DDE48.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DDEDC.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DE3CC.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DE690.s")

void func_801DEA94(s32 arg0[][2], s32 arg1) {
    s32 i;

    for (i = 0; i < arg1; i++) {
        arg0[i][0] = arg0[i][1] = 0;
    }
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DEB08.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DEC00.s")

void func_801DEC00(void* arg0, void* arg1, void* arg2);
void func_801DEB08(void* arg0, void* arg1, void* arg2);

void func_801DED44(void* arg0, void* arg1, void* arg2) {
    func_801DEC00(arg0, arg1, arg2);
    func_801DEC00((u8*)arg0 + 0xC, (u8*)arg1 + 8, (u8*)arg2 + 0x14);
}

void func_801DED88(void* arg0, void* arg1, void* arg2) {
    func_801DEC00(arg0, arg1, arg2);
    func_801DEC00((u8*)arg0 + 0xC, (u8*)arg1 + 8, (u8*)arg2 + 0x14);
    func_801DEC00((u8*)arg0 + 0x18, (u8*)arg1 + 0x10, (u8*)arg2 + 0x28);
}

void func_801DED88(void* arg0, void* arg1, void* arg2);
void func_801DEE48(void* arg0, void* arg1, void* arg2);

void func_801DEDE8(void* arg0, void* arg1, void* arg2) {
    void* savedArg0 = arg0;
    void* savedArg1 = arg1;
    void* savedArg2 = arg2;

    func_801DEC00(arg0, arg1, arg2);
    func_801DEC00((u8*)savedArg0 + 0xC, (u8*)savedArg1 + 8, (u8*)savedArg2 + 0x14);
    func_801DEB08((u8*)savedArg0 + 0x18, (u8*)savedArg1 + 0x10, (u8*)savedArg2 + 0x28);
}

void func_801DEE48(void* arg0, void* arg1, void* arg2) {
    void* savedArg0 = arg0;
    void* savedArg1 = arg1;
    void* savedArg2 = arg2;

    func_801DEC00(arg0, arg1, arg2);
    func_801DEC00((u8*)savedArg0 + 0xC, (u8*)savedArg1 + 8, (u8*)savedArg2 + 0x14);
    func_801DEC00((u8*)savedArg0 + 0x18, (u8*)savedArg1 + 0x10, (u8*)savedArg2 + 0x28);
    func_801DEB08((u8*)savedArg0 + 0x24, (u8*)savedArg1 + 0x18, (u8*)savedArg2 + 0x3C);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DEEC4.s")

typedef struct UnkStruct_801DF1F8_arg1 {
    u32 unk0[0x16];
} UnkStruct_801DF1F8_arg1;

typedef struct UnkStruct_801DF008_unk58 {
    u32 unk0[8];
} UnkStruct_801DF008_unk58;

void func_801DEF84(void* arg0, void* arg1, void* arg2) {
    *(s32*)arg0 = 1;
    *(UnkStruct_801DF1F8_arg1*)((u8*)arg0 + 4) = *(UnkStruct_801DF1F8_arg1*)arg1;
    *(UnkStruct_801DF008_unk58*)((u8*)arg0 + 0x5C) = *(UnkStruct_801DF008_unk58*)arg2;
}

void func_801DF008(void* arg0, void* arg1) {
    *(s32*)arg0 = 1;
    *(UnkStruct_801DF1F8_arg1*)((u8*)arg0 + 4) = *(UnkStruct_801DF1F8_arg1*)arg1;
    *(UnkStruct_801DF008_unk58*)((u8*)arg0 + 0x5C) =
        *(UnkStruct_801DF008_unk58*)((u8*)arg1 + 0x58);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF08C.s")

void func_801DF08C(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4);

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF128.s")

typedef struct UnkStruct_801DF1F8_arg2 {
    u32 unk0[0x0E];
} UnkStruct_801DF1F8_arg2;

void func_801DF1F8(void* arg0, s32 arg1, void* arg2, void* arg3) {
    *(s32*)arg0 = arg1;
    *(UnkStruct_801DF1F8_arg1*)((u8*)arg0 + 4) = *(UnkStruct_801DF1F8_arg1*)arg2;
    *(UnkStruct_801DF1F8_arg2*)((u8*)arg0 + 0x5C) = *(UnkStruct_801DF1F8_arg2*)arg3;
}

void func_801DF278(void* arg0, s32 arg1, void* arg2) {
    *(s32*)arg0 = arg1;
    *(UnkStruct_801DF1F8_arg1*)((u8*)arg0 + 4) = *(UnkStruct_801DF1F8_arg1*)arg2;
    *(UnkStruct_801DF1F8_arg2*)((u8*)arg0 + 0x5C) =
        *(UnkStruct_801DF1F8_arg2*)((u8*)arg2 + 0x58);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF2F8.s")

void func_801DF2F8(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4);

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF38C.s")

typedef struct UnkStruct_801DF5F0_unk4 {
    s32 unk0[0x16];
} UnkStruct_801DF5F0_unk4;

typedef struct UnkStruct_801DF5F0_unk5C {
    s32 unk0[0x21];
} UnkStruct_801DF5F0_unk5C;

typedef struct UnkStruct_801DF5F0_arg0 {
    s32 unk0;
    UnkStruct_801DF5F0_unk4 unk4;
    UnkStruct_801DF5F0_unk5C unk5C;
} UnkStruct_801DF5F0_arg0;

typedef struct UnkStruct_801DF5F0_arg1 {
    UnkStruct_801DF5F0_unk4 unk0;
    UnkStruct_801DF5F0_unk5C unk58;
} UnkStruct_801DF5F0_arg1;

void func_801DF578(UnkStruct_801DF5F0_arg0* arg0, UnkStruct_801DF5F0_unk4* arg1,
                   UnkStruct_801DF5F0_unk5C* arg2) {
    arg0->unk0 = 5;
    arg0->unk4 = *arg1;
    arg0->unk5C = *arg2;
}

void func_801DF5F0(UnkStruct_801DF5F0_arg0* arg0, UnkStruct_801DF5F0_arg1* arg1) {
    arg0->unk0 = 5;
    arg0->unk4 = arg1->unk0;
    arg0->unk5C = arg1->unk58;
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF668.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DF744.s")

void func_801DF128(void);
void func_801DF38C(void);
void func_801DF744(void);

void func_801DFC48(s32* arg0) {
    switch (*arg0) {
        case 1:
            func_801DF128();
            break;

        case 2:
        case 3:
            func_801DF38C();
            break;

        case 5:
            func_801DF744();
            break;
    }
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DFCB8.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DFD8C.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DFD94.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DFDA0.s")

void func_801DFDA8(struct_801C3C58* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10) {
    arg0->unk10 = arg1;
    arg0->unk14 = arg2;
    arg0->unk18 = arg3;
    arg0->unk1C = arg4;
    arg0->unk20 = arg5;
    arg0->unk24 = arg6;
    arg0->unk28 = arg7;
    arg0->unk2C = arg8;
    arg0->unk30 = arg9;
    arg0->unk34 = arg10;
}

void func_801DFDF0(void** arg0, s32 arg1) {
    func_801DEA94(arg0[3], arg1);
}

void func_801DFE10(void** arg0, void* arg1) {
    func_801DF008(*arg0, arg1);
}

void func_801DFE30(void** arg0, void* arg1) {
    func_801DF278(*arg0, 2, arg1);
}

void func_801DFE58(void** arg0, void* arg1) {
    func_801DF278(*arg0, 3, arg1);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801DFE80.s")

void func_801DFF5C(void** arg0, void* arg1) {
    Vec3f vectors[2];

    func_801DED44(vectors, arg0[3], arg1);
    func_801DF08C(*arg0, &vectors[0], &vectors[1], 0, 0);
}

void func_801DFFA8(void** arg0, void* arg1) {
    Vec3f vectors[3];

    func_801DED88(vectors, arg0[3], arg1);
    func_801DF08C(*arg0, &vectors[0], &vectors[1], &vectors[2], 0);
}

void func_801DFFF4(void** arg0, void* arg1) {
    void** savedArg0 = arg0;
    Vec3f vectors[2];

    func_801DEDE8(vectors, savedArg0[3], arg1);
    func_801DF08C(*savedArg0, &vectors[0], &vectors[1], 0, &vectors[2]);
}

void func_801E0044(void** arg0, void* arg1) {
    void** savedArg0 = arg0;
    Vec3f vectors[3];

    func_801DEE48(vectors, savedArg0[3], arg1);
    func_801DF08C(*savedArg0, &vectors[0], &vectors[1], &vectors[2], &vectors[3]);
}

void func_801E0094(void** arg0, void* arg1) {
    Vec3f vectors[2];

    func_801DED44(vectors, arg0[3], arg1);
    func_801DF2F8(*arg0, &vectors[0], &vectors[1], 0, 0);
}

void func_801E00E0(void** arg0, void* arg1) {
    Vec3f vectors[3];

    func_801DED88(vectors, arg0[3], arg1);
    func_801DF2F8(*arg0, &vectors[0], &vectors[1], &vectors[2], 0);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E012C.s")

void func_801E017C(void** arg0, void* arg1) {
    void** savedArg0 = arg0;
    Vec3f vectors[3];

    func_801DEE48(vectors, savedArg0[3], arg1);
    func_801DF2F8(*savedArg0, &vectors[0], &vectors[1], &vectors[2], &vectors[3]);
}

void func_801E01CC(void** arg0, void* arg1) {
    Vec3f vectors[2];

    func_801DED44(vectors, arg0[3], arg1);
    func_801DF2F8(*arg0, &vectors[1], &vectors[0], 0, 0);
}

void func_801E0218(void** arg0, void* arg1) {
    Vec3f vectors[3];

    func_801DED88(vectors, arg0[3], arg1);
    func_801DF2F8(*arg0, &vectors[1], &vectors[0], &vectors[2], 0);
}

void func_801E0264(void** arg0, void* arg1) {
    void** savedArg0 = arg0;
    Vec3f vectors[2];

    func_801DEDE8(vectors, savedArg0[3], arg1);
    func_801DF2F8(*savedArg0, &vectors[1], &vectors[0], 0, &vectors[2]);
}

void func_801E02B4(void** arg0, void* arg1) {
    void** savedArg0 = arg0;
    Vec3f vectors[3];

    func_801DEE48(vectors, savedArg0[3], arg1);
    func_801DF2F8(*savedArg0, &vectors[1], &vectors[0], &vectors[2], &vectors[3]);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0304.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0454.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E05A4.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E06F8.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E084C.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0A18.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0BE8.s")

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0DB8.s")

void func_801E0F8C(void* arg0, void* arg1) {
    *(f32*) ((u8*) arg0 + 0x4C) = *(f32*) ((u8*) arg1 + 0x10);
    *(f32*) ((u8*) arg0 + 0x50) = *(f32*) ((u8*) arg1 + 0x14);
    *(f32*) ((u8*) arg0 + 0x54) = *(f32*) ((u8*) arg1 + 0x18);
    *(f32*) ((u8*) arg0 + 0x7C) = *(f32*) ((u8*) arg1 + 0x04);
    *(f32*) ((u8*) arg0 + 0x80) = *(f32*) ((u8*) arg1 + 0x08);
    *(f32*) ((u8*) arg0 + 0x84) = *(f32*) ((u8*) arg1 + 0x0C);
    *(f32*) ((u8*) arg0 + 0x70) = *(f32*) ((u8*) arg1 + 0x1C);
    *(f32*) ((u8*) arg0 + 0x74) = *(f32*) ((u8*) arg1 + 0x20);
    *(f32*) ((u8*) arg0 + 0x78) = *(f32*) ((u8*) arg1 + 0x24);
    *(f32*) ((u8*) arg0 + 0x88) = *(f32*) ((u8*) arg1 + 0x38);
    *(f32*) ((u8*) arg0 + 0x94) = *(f32*) ((u8*) arg1 + 0x44);
    *(f32*) ((u8*) arg0 + 0x98) = *(f32*) ((u8*) arg1 + 0x48);
}

#pragma GLOBAL_ASM("asm/us/rev1/nonmatchings/codeseg/A95D0/func_801E0FF0.s")

void func_800484C8(Mtx* arg0, MtxF* arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                   f32 arg8, f32 arg9, f32 argA);

void func_801E11B4(GfxPool* arg0, UnkStruct_func_8009CCE8* arg1) {
    func_800481E0(&arg0->unkE008[arg1->unkE8], (u16*) ((u8*) arg1 + 0xE4),
                  *(f32*) ((u8*) arg1 + 0x88), 1.3333334f, *(f32*) ((u8*) arg1 + 0x9C),
                  *(f32*) ((u8*) arg1 + 0xA0), *(f32*) ((u8*) arg1 + 0x94),
                  *(f32*) ((u8*) arg1 + 0x98));
    func_800484C8(&arg0->unkE088[arg1->unkE8], (MtxF*) ((u8*) arg1 + 0xA4), arg1->unk4C,
                  arg1->unk50, arg1->unk54, arg1->unk7C, arg1->unk80, arg1->unk84, arg1->unk70,
                  arg1->unk74, arg1->unk78);
}
