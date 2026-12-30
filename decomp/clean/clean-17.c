```c
// Cleaned Ghidra decompilation for object 0x0041d7c0..0x004214c0 range.
// Function names follow the supplied address map; only mapped FUN_ calls were renamed.

// 0x0041d7c0: EndCombatAction
unsigned int __fastcall EndCombatAction(void *param_1)
{
  int iVar1;
  int iVar2;

  FUN_0041a090(param_1, 0);
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) +
                   (unsigned int)*(unsigned short *)((int)param_1 + 0x254) * 4);
  iVar2 = *(int *)((int)param_1 + 0x228) - 1;
  *(int *)((int)param_1 + 0x228) = iVar2;
  *(int *)(iVar1 + 0x228) = iVar2;
  if (*(int *)((int)param_1 + 0x228) < 1) {
    *(unsigned char *)((int)param_1 + 0x12) |= 1;
    return 0;
  }
  if ((*(int *)((int)param_1 + 0x22c) == 0) &&
      (*(int *)((int)param_1 + 0x228) <= *(int *)((int)param_1 + 0x250) >> 1)) {
    iVar1 = BBB_SelectObjectRecord(DAT_004495cc, 0, 1);
    *(int *)((int)param_1 + 0x218) = iVar1;
    *(int *)((int)param_1 + 0x22c) += 1;
  }
  return 1;
}

// 0x00420d90: BBB_ChooseNextNpcAction
void __fastcall BBB_ChooseNextNpcAction(int param_1)
{
  short sVar1;
  unsigned int uVar2;
  int iVar3;
  int iVar4;

  if (*(int *)(param_1 + 0x1f8) < 1) {
    if (((*(short *)(param_1 + 10) == (short)DAT_004491dc) &&
         (*(int *)(param_1 + 0x220) == 0)) &&
        ((sVar1 = *(short *)(param_1 + 0xe), sVar1 == 0 ||
          (sVar1 == 10 || sVar1 == 0x23)))) {
      iVar3 = *(int *)(param_1 + 0x20c);
      uVar2 = 0xffffffffu;
      iVar4 = 0xf4241;
      if ((iVar3 < 250000) && (iVar3 < 0xf4241)) {
        uVar2 = 0;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x208);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 1;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x1fc);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 2;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x200);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 3;
        iVar4 = iVar3;
      }
      if (((*(int *)(param_1 + 0x204) < 250000) &&
           (*(int *)(param_1 + 0x204) < iVar4)) ||
          (uVar2 < 5)) {
        switch (uVar2) {
        case 0:
          *(unsigned int *)(param_1 + 0x21c) = 0;
          uVar2 = FUN_004378e0(DAT_004495ac, 100);
          iVar3 = *(int *)(param_1 + 0x21c);
          iVar4 = 10 - (int)(uVar2 < 0x32);
          break;
        case 1:
          iVar4 = -1;
          *(unsigned int *)(param_1 + 0x21c) = 8;
          iVar3 = 8;
          break;
        case 2:
          iVar4 = -1;
          *(unsigned int *)(param_1 + 0x21c) = 9;
          iVar3 = 9;
          break;
        case 3:
          iVar4 = -1;
          *(unsigned int *)(param_1 + 0x21c) = 10;
          iVar3 = 10;
          break;
        default:
          iVar4 = -1;
          *(unsigned int *)(param_1 + 0x21c) = 0xb;
          iVar3 = 0xb;
        }
        iVar3 = BBB_SelectObjectRecord(DAT_004495cc, iVar3, iVar4);
        *(int *)(param_1 + 0x218) = iVar3;
        iVar3 = *(int *)(*DAT_004495c0 + 0xcdc);
        *(unsigned int *)(param_1 + 0x224) = 1;
        *(int *)(param_1 + 0x220) = -iVar3;
        *(unsigned int *)(param_1 + 0x1f8) = *(unsigned int *)(*DAT_004495c0 + 0xc10);
      }
    }
    return;
  }
  *(int *)(param_1 + 0x1f8) -= 1;
}

// 0x00420f40: BBB_UpdateNearbyAgentSpawns
void __fastcall BBB_UpdateNearbyAgentSpawns(void *param_1)
{
  int iVar1;
  unsigned int uVar2;
  unsigned int uVar3;
  int iVar4;
  int *piVar5;
  unsigned int uVar6;
  int iVar7;
  int iVar8;

  iVar4 = 0;
  iVar1 = 1;
  do {
    iVar4 += (unsigned int)(unsigned char)(&DAT_004491cc)[iVar1];
    iVar1 += 1;
  } while (iVar1 < 0xd);
  uVar6 = 1;
  piVar5 = (int *)((int)param_1 + 300);
  do {
    if ((uVar6 != *(unsigned short *)((int)param_1 + 10)) &&
        ((&DAT_004491cc)[uVar6] != '\0') &&
        ((iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) +
                           (-0x128 - (int)param_1) + (int)piVar5),
          uVar2 = (int)*(short *)((int)param_1 + 0x54) -
                  (int)*(short *)(iVar1 + 0x54),
          uVar3 = (int)uVar2 >> 0x1f, 6 < (int)((uVar2 ^ uVar3) - uVar3) ||
          (uVar2 = (int)*(short *)((int)param_1 + 0x56) -
                   (int)*(short *)(iVar1 + 0x56),
          uVar3 = (int)uVar2 >> 0x1f, 6 < (int)((uVar2 ^ uVar3) - uVar3))))) {
      if (*piVar5 < 200000) {
        iVar8 = 199999;
        iVar7 = 0;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      } else if (*piVar5 < 800000) {
        iVar8 = 799999;
        iVar7 = 200000;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      } else {
        iVar8 = 1000000;
        iVar7 = 800000;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      }
      FUN_00419f70(param_1, iVar1 / iVar4, uVar6, iVar7, iVar8);
    }
    uVar6 += 1;
    piVar5 += 1;
  } while ((int)uVar6 < 0xd);
}

// 0x00421050: BBB_DecrementAgentTimers
void __fastcall BBB_DecrementAgentTimers(int param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;

  piVar2 = (int *)(param_1 + 0xa8);
  iVar3 = 0x20;
  do {
    if ((1000 < *piVar2) &&
        (iVar1 = *piVar2 - (int)(1000 / (long long)*(int *)(*DAT_004495c0 + 0x4b4)),
         *piVar2 = iVar1, iVar1 < 1000)) {
      *piVar2 = 1000;
    }
    piVar2 += 1;
    iVar3 -= 1;
  } while (iVar3 != 0);
}

// 0x004210a0: BBB_PlayProximitySound
void __thiscall BBB_PlayProximitySound(void *this, int param_1, short param_2)
{
  unsigned int uVar1;
  unsigned int uVar2;
  unsigned int uVar3;
  int iVar4;

  if ((*(short *)((int)this + 10) == (short)DAT_004491dc) ||
      (param_2 == (short)DAT_004491dc)) {
    iVar4 = 100;
  } else {
    iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
    uVar1 = (int)*(short *)((int)this + 0x58) -
            (int)*(short *)(iVar4 + 0x58);
    uVar3 = (int)uVar1 >> 0x1f;
    if (6 < (int)((uVar1 ^ uVar3) - uVar3)) {
      return;
    }
    uVar1 = (int)*(short *)((int)this + 0x5a) -
            (int)*(short *)(iVar4 + 0x5a);
    uVar3 = (int)uVar1 >> 0x1f;
    if (6 < (int)((uVar1 ^ uVar3) - uVar3)) {
      return;
    }
    iVar4 = 0x32;
  }
  uVar2 = FUN_004035b0(DAT_004495b0, param_1, iVar4);
  *(unsigned int *)((int)this + 0x260) = uVar2;
}

// 0x00421120: ObjBaseCtor_TypeA
unsigned int *__thiscall ObjBaseCtor_TypeA(void *this, unsigned short param_1,
                                          short param_2, short param_3)
{
  FUN_00424fa0(this, param_1, param_2, param_3);
  *(unsigned int ***)this = &PTR_LAB_00442294;
  return (unsigned int *)this;
}

// 0x00421150: ObjBaseCtor_TypeB
unsigned int *__thiscall ObjBaseCtor_TypeB(void *this, unsigned short param_1,
                                          short param_2, short param_3)
{
  FUN_00424fa0(this, param_1, param_2, param_3);
  *(unsigned int ***)this = &PTR_LAB_00442310;
  *(unsigned short *)((int)this + 0x44) = 0;
  *(unsigned int *)((int)this + 0x48) = 0;
  *(unsigned int *)((int)this + 0x4c) = 0;
  *(unsigned int *)((int)this + 0x50) = 0;
  *(unsigned int *)((int)this + 0x54) = 0;
  *(unsigned int *)((int)this + 0x58) = 1;
  return (unsigned int *)this;
}

// 0x004212a0: BBB_LoadResourceBlock
unsigned int __thiscall BBB_LoadResourceBlock(void *this, int param_1, int *param_2)
{
  int iVar1;

  iVar1 = FUN_00424450(this, param_1, param_2);
  if (iVar1 != 0) {
    if (0 < param_1) {
      param_2[1] = *(int *)(*(int *)(DAT_0044b9fc + 0x1480c +
                                    *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) +
                           4 + *param_2 * 0x14) +
                   (unsigned int)*(unsigned short *)(param_2 + 8) * 0x200;
    }
    return 1;
  }
  return 0;
}

// 0x00421300: BBB_AudioChannelStateStep
void __fastcall BBB_AudioChannelStateStep(int *param_1)
{
  int iVar1;
  unsigned int uVar2;

  iVar1 = param_1[0x14];
  if (iVar1 != 0) {
    if (iVar1 != 1) {
      if (iVar1 == 2) {
        (**(code **)(*param_1 + 0x54))(2, 1);
        (**(code **)(*param_1 + 0x54))(3, 1);
      }
      if (0 < param_1[0x14]) {
        param_1[0x14] -= 1;
        return;
      }
      (**(code **)(*param_1 + 0x2c))(2);
      (**(code **)(*param_1 + 0x2c))(3);
      (**(code **)(*param_1 + 0x54))(2, 0);
      (**(code **)(*param_1 + 0x54))(3, 0);
      param_1[0x14] = -param_1[0x14];
      return;
    }
    uVar2 = (**(code **)(*param_1 + 0x44))(2);
    if ((uVar2 & 0x20) != 0) {
      (**(code **)(*param_1 + 0x30))(2);
      (**(code **)(*param_1 + 0x30))(3);
      param_1[0x14] = 0;
    }
  }
}

// 0x00421390: ZeroFourInts
void __fastcall ZeroFourInts(unsigned int *param_1)
{
  param_1[1] = 0;
  param_1[0] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
}

// 0x004213a0: BBB_LoadObjectData
unsigned int __thiscall BBB_LoadObjectData(void *this, int param_1, unsigned char *param_2)
{
  int *piVar1;
  unsigned int *puVar2;
  FILE *pFVar3;
  unsigned int *puVar4;
  int iVar5;
  unsigned int uVar6;
  int iVar7;
  int iVar8;
  int iVar9;

  FUN_00421690((int *)this);
  pFVar3 = FUN_0042a170(param_1, param_2);
  if (pFVar3 != (FILE *)0x0) {
    piVar1 = (int *)((int)this + 8);
    FUN_00438791((char *)piVar1, 4, 1, (int *)pFVar3);
    puVar2 = (unsigned int *)((int)this + 0xc);
    FUN_00438791((char *)puVar2, 4, 1, (int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350, *piVar1 << 4,
                           s_E__WORK_VSS_APP_BBB_object_cpp_00444548, 0x1832);
    *(unsigned int **)((int)this + 4) = puVar4;
    if (puVar4 != (unsigned int *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350, *puVar2 << 4,
                            s_E__WORK_VSS_APP_BBB_object_cpp_00444548, 0x1833);
      *(unsigned int **)this = puVar4;
      if (puVar4 != (unsigned int *)0x0) {
        puVar4 = *(unsigned int **)((int)this + 4);
        for (uVar6 = (unsigned int)(*piVar1 << 4) >> 2; uVar6 != 0; uVar6 -= 1) {
          *puVar4 = 0;
          puVar4 += 1;
        }
        for (iVar7 = 0; iVar7 != 0; iVar7 -= 1) {
          *(unsigned char *)puVar4 = 0;
          puVar4 = (unsigned int *)((int)puVar4 + 1);
        }
        FUN_00438791(*(char **)this, 0x10, *puVar2, (int *)pFVar3);
        iVar7 = 0;
        if (0 < (int)*puVar2) {
          iVar9 = 0;
          do {
            iVar5 = 0;
            iVar8 = *(int *)this + iVar9;
            if (0 < *(int *)(iVar8 + 0xc)) {
              do {
                iVar8 = *(int *)(iVar8 + 8) + iVar5;
                iVar5 += 1;
                *(int *)(iVar8 * 0x10 + 8 + *(int *)((int)this + 4)) = iVar7;
                iVar8 = *(int *)this + iVar9;
              } while (iVar5 < *(int *)(iVar8 + 0xc));
            }
            iVar7 += 1;
            iVar9 += 0x10;
          } while (iVar7 < (int)*puVar2);
        }
        FUN_004388a8(pFVar3);
        return 1;
      }
    }
  }
  return 0;
}

// 0x004214c0: BBB_SelectObjectRecord
int __thiscall BBB_SelectObjectRecord(void *this, int param_1, int param_2)
{
  int iVar1;
  int iVar2;
  unsigned int uVar3;
  int iVar4;
  unsigned int uVar5;
  unsigned int *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  unsigned int *puVar10;
  long long lVar11;
  long long lVar12;
  unsigned int local_10;
  unsigned int local_c;

  iVar4 = param_1;
  lVar11 = FUN_0042b660(DAT_0044ba00);
  if (param_2 == -1) {
    lVar12 = __allmul(*(unsigned int *)(*DAT_004495c0 + 0x4b0),
                      (int)*(unsigned int *)(*DAT_004495c0 + 0x4b0) >> 0x1f,
                      10000000, 0);
    iVar9 = (int)((unsigned long long)(lVar11 - lVar12) >> 0x20);
    iVar8 = param_1 * 0x10;
    uVar5 = FUN_004378e0(DAT_004495ac,
                          *(unsigned int *)(iVar8 + 0xc + *(int *)this));
    param_1 = 0;
    iVar1 = *(int *)(iVar8 + 8 + *(int *)this);
    iVar7 = iVar1 + uVar5;
    iVar2 = *(int *)(iVar8 + *(int *)this + 0xc);
    iVar8 = iVar7;
    if (0 < iVar2) {
      while (1) {
        iVar8 = (int)(param_1 + uVar5) % iVar2 + iVar1;
        puVar6 = (unsigned int *)(iVar8 * 0x10 +
                                  *(int *)((int)this + 4));
        uVar3 = puVar6[1];
        if ((int)uVar3 < iVar9) {
          break;
        }
        if ((((int)uVar3 <= iVar9) &&
             (*puVar6 < (unsigned int)(lVar11 - lVar12))) ||
            (param_1 += 1, iVar8 = iVar7, iVar2 <= param_1)) {
          break;
        }
      }
    }
  } else {
    iVar8 = param_2 + *(int *)(param_1 * 0x10 + 8 + *(int *)this);
  }
  local_10 = (unsigned int)lVar11;
  local_c = (unsigned int)((unsigned long long)lVar11 >> 0x20);
  puVar10 = (unsigned int *)(iVar8 * 0x10 + *(int *)((int)this + 4));
  *puVar10 = local_10;
  puVar10[1] = local_c;
  puVar10 = (unsigned int *)(iVar4 * 0x10 + *(int *)this);
  *puVar10 = local_10;
  puVar10[1] = local_c;
  return iVar8;
}
```