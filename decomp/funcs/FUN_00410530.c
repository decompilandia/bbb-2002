// ==== FUN_00410530 @ 00410530 size=1122


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00410530(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  longlong lVar9;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  FUN_00411bc0();
  puVar7 = (undefined4 *)(param_1 + 0x8d0);
  for (iVar3 = 0x4b; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0x1010101;
    puVar7 = puVar7 + 1;
  }
  FUN_0042adf0(DAT_00449590,0x17,4,0);
  FUN_0042adf0(DAT_00449590,0x17,3,3);
  _DAT_004491e0 = _DAT_004491e0 & 0xffff;
  puVar7 = (undefined4 *)(param_1 + 0x178);
  for (iVar3 = 0x1d6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  lVar9 = FUN_0042b660(DAT_0044ba00);
  *(undefined4 *)(param_1 + 0x178) = (int)lVar9;
  *(undefined4 *)(param_1 + 0x180) = 2000000;
  *(int *)(param_1 + 0x17c) = (int)((ulonglong)lVar9 >> 0x20);
  *(undefined4 *)(param_1 + 0x184) = 0;
  iVar3 = 1;
  iVar4 = 0;
  do {
    if ((&DAT_004491cc)[iVar3] != '\0') {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xd);
  if (iVar4 == 3) {
    *(undefined4 *)(param_1 + 0x188) = 3;
    iVar3 = 1;
    piVar5 = (int *)(param_1 + 0x19c);
    do {
      if ((&DAT_004491cc)[iVar3] != '\0') {
        *piVar5 = iVar3;
        piVar5 = piVar5 + 1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xd);
  }
  else {
    *(undefined4 *)(param_1 + 0x188) = 2;
    *(uint *)(param_1 + 0x19c) = (uint)DAT_004491dc._2_2_;
    *(uint *)(param_1 + 0x1a0) = _DAT_004491e0 & 0xffff;
  }
  FUN_00411a40(param_1);
  iVar3 = *(int *)(param_1 + 0x188);
  iVar1 = 0;
  iVar4 = 0;
  if (0 < iVar3) {
    piVar5 = (int *)(param_1 + 0x1a8);
    do {
      if (iVar4 < *piVar5) {
        *(int *)(param_1 + 0x18c) = iVar1;
        iVar4 = *piVar5;
      }
      iVar1 = iVar1 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar1 < iVar3);
  }
  iVar4 = *(int *)(param_1 + 0x18c);
  *(undefined4 *)(param_1 + 0x194) = *(undefined4 *)(param_1 + 0x1a8 + iVar4 * 4);
  if (iVar4 == 0) {
    *(uint *)(param_1 + 400) = (*(int *)(param_1 + 0x1ac) <= *(int *)(param_1 + 0x1b0)) + 1;
  }
  else if (iVar4 == 1) {
    *(uint *)(param_1 + 400) =
         ((*(int *)(param_1 + 0x1a8) <= *(int *)(param_1 + 0x1b0)) - 1 & 0xfffffffe) + 2;
  }
  else {
    *(uint *)(param_1 + 400) = (uint)(*(int *)(param_1 + 0x1a8) <= *(int *)(param_1 + 0x1ac));
  }
  local_8 = 0;
  if (0 < iVar3) {
    local_c = 0x6f;
    piVar5 = (int *)(param_1 + 0x1a8);
    piVar2 = (int *)(param_1 + 0x1c0);
    do {
      iVar3 = 0;
      piVar8 = piVar2;
      do {
        iVar1 = *piVar5;
        iVar4 = iVar3 + 1;
        if (local_8 == *(int *)(param_1 + 0x18c)) {
          iVar6 = (int)((ulonglong)((longlong)iVar1 * -0x51eb851f) >> 0x20);
          local_4 = FUN_00437960(DAT_004495ac,(iVar6 >> 4) - (iVar6 >> 0x1f),(iVar1 * 2) / 0x32);
          iVar1 = (*piVar5 / 0x32) * iVar4 - local_4;
          *piVar8 = iVar1;
          if (iVar1 < 0) {
            *piVar8 = 0;
          }
          if ((0 < iVar3) && (iVar1 = *(int *)(param_1 + (local_c + iVar3) * 4), *piVar8 < iVar1)) {
            *piVar8 = iVar1;
          }
          if ((iVar3 == 0x31) || (*piVar5 < *piVar8)) {
            *piVar8 = *piVar5;
          }
        }
        else {
          iVar6 = (int)((ulonglong)((longlong)iVar1 * -0x51eb851f) >> 0x20);
          local_4 = FUN_00437960(DAT_004495ac,(iVar6 >> 4) - (iVar6 >> 0x1f),(iVar1 * 2) / 0x32);
          iVar1 = local_4 + (*piVar5 / 0x32) * iVar4;
          *piVar8 = iVar1;
          if ((0 < iVar3) && (iVar6 = *(int *)(param_1 + (local_c + iVar3) * 4), iVar1 < iVar6)) {
            *piVar8 = iVar6;
          }
          if ((iVar3 == 0x31) || (*piVar5 < *piVar8)) {
            *piVar8 = *piVar5;
          }
        }
        piVar2 = piVar8 + 1;
        piVar8[300] = ((*(short *)(*DAT_004495c0 + 0x138) + -2) * *piVar8) /
                      *(int *)(param_1 + 0x194);
        iVar3 = iVar4;
        piVar8 = piVar2;
      } while (iVar4 < 0x32);
      local_8 = local_8 + 1;
      local_c = local_c + 0x32;
      piVar5 = piVar5 + 1;
    } while (local_8 < *(int *)(param_1 + 0x188));
  }
  piVar5 = (int *)(param_1 + 0x418);
  local_8 = 0x32;
  do {
    iVar3 = *(int *)(param_1 + 0x188);
    iVar4 = 0;
    if (0 < iVar3) {
      piVar2 = piVar5 + -0x96;
      iVar1 = iVar3;
      do {
        iVar6 = *piVar2;
        piVar2 = piVar2 + 0x32;
        iVar4 = iVar4 + iVar6;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    iVar1 = 0;
    piVar2 = piVar5;
    if (0 < iVar3) {
      do {
        iVar1 = iVar1 + 1;
        *piVar2 = (piVar2[-0x96] * 100) / iVar4;
        piVar2 = piVar2 + 0x32;
      } while (iVar1 < *(int *)(param_1 + 0x188));
    }
    piVar5 = piVar5 + 1;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  local_10 = 0;
  do {
    iVar1 = 0;
    iVar3 = 0;
    iVar4 = 0;
    if (0 < *(int *)(param_1 + 0x188)) {
      piVar5 = (int *)(param_1 + 0x418 + local_10 * 4);
      do {
        iVar6 = *piVar5;
        iVar1 = iVar1 + iVar6;
        if (iVar3 < iVar6) {
          iVar3 = iVar6;
          local_4 = iVar4;
        }
        iVar4 = iVar4 + 1;
        piVar5 = piVar5 + 0x32;
      } while (iVar4 < *(int *)(param_1 + 0x188));
    }
    if (local_10 == 0x31) {
      *(int *)(param_1 + 0x4dc + *(int *)(param_1 + 0x18c) * 200) =
           *(int *)(param_1 + 0x4dc + *(int *)(param_1 + 0x18c) * 200) + (100 - iVar1);
    }
    else {
      iVar3 = local_10 + local_4 * 0x32;
      *(int *)(param_1 + 0x418 + iVar3 * 4) = *(int *)(param_1 + 0x418 + iVar3 * 4) + (100 - iVar1);
    }
    local_10 = local_10 + 1;
  } while (local_10 < 0x32);
  FUN_004035b0(DAT_004495b0,0x24,100);
  return;
}


