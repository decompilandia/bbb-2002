// ==== FUN_00428510 @ 00428510 size=110

undefined4 * __fastcall FUN_00428510(undefined4 *param_1)

{
  FUN_00427370(param_1 + 0xa9);
  *param_1 = &PTR_LAB_00442648;
  param_1[0x5f] = 0;
  param_1[0x60] = 0;
  param_1[0xa1] = 0;
  param_1[0xa2] = 0;
  param_1[0xa3] = 0;
  param_1[0xa4] = 0;
  param_1[0xae] = 0;
  param_1[0xaf] = 0;
  param_1[0xb0] = 0;
  param_1[0xb1] = 0;
  param_1[0xa5] = 0;
  param_1[0xa6] = 0;
  param_1[0xa7] = 0;
  param_1[0xa8] = 0;
  return param_1;
}


// ==== FUN_00428760 @ 00428760 size=61

void __fastcall FUN_00428760(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  (**(code **)*param_1)();
  (**(code **)(*param_1 + 4))();
  (**(code **)(*param_1 + 8))();
  (**(code **)(*param_1 + 0x14))();
  (**(code **)(*param_1 + 0x1c))();
  (**(code **)(*param_1 + 0x20))();
  piVar2 = param_1 + 0x61;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar2 = 0;
    piVar2 = piVar2 + 1;
  }
  return;
}


// ==== FUN_00429230 @ 00429230 size=261

void __fastcall FUN_00429230(int param_1)

{
  int iVar1;
  int iVar2;
  
  FUN_00427710((int *)(param_1 + 0x2a4));
  if (*(int *)(param_1 + 0x29c) != 0) {
    FUN_0042d860(DAT_0044b9fc,*(int *)(param_1 + 0x29c));
  }
  if (*(int *)(param_1 + 0x2a0) != 0) {
    FUN_0042d860(DAT_0044b9fc,*(int *)(param_1 + 0x2a0));
  }
  if (*(int *)(param_1 + 0x17c) != 0) {
    iVar2 = 0;
    if (0 < *(int *)(param_1 + 0x174)) {
      do {
        iVar1 = *(int *)(*(int *)(param_1 + 0x17c) + iVar2 * 4);
        if (iVar1 != 0) {
          FUN_00429a40(&DAT_00449350,iVar1,s_E__WORK_VSS_Game_Components_vide_00444c70,0x3b9);
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)(param_1 + 0x174));
    }
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 0x17c),s_E__WORK_VSS_Game_Components_vide_00444c70
                 ,0x3bb);
  }
  if (*(int *)(param_1 + 0x180) != 0) {
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 0x180),s_E__WORK_VSS_Game_Components_vide_00444c70
                 ,0x3be);
  }
  *(undefined4 *)(param_1 + 0x17c) = 0;
  *(undefined4 *)(param_1 + 0x180) = 0;
  *(undefined4 *)(param_1 + 0x284) = 0;
  *(undefined4 *)(param_1 + 0x288) = 0;
  *(undefined4 *)(param_1 + 0x28c) = 0;
  *(undefined4 *)(param_1 + 0x290) = 0;
  *(undefined4 *)(param_1 + 0x2b8) = 0;
  *(undefined4 *)(param_1 + 700) = 0;
  *(undefined4 *)(param_1 + 0x294) = 0;
  *(undefined4 *)(param_1 + 0x298) = 0;
  *(undefined4 *)(param_1 + 0x29c) = 0;
  *(undefined4 *)(param_1 + 0x2a0) = 0;
  return;
}


// ==== FUN_00429340 @ 00429340 size=94

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00429340(byte *param_1,undefined4 *param_2,int param_3,int param_4)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  
  _DAT_0044c108 = param_4 + -0x60;
  iVar4 = 0x18;
  iVar3 = 0x18;
  do {
    do {
      pbVar1 = param_1 + 1;
      puVar5 = param_2 + 1;
      bVar2 = *param_1;
      param_1 = param_1 + 2;
      iVar3 = iVar3 + -1;
      *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                          *(undefined2 *)(param_3 + (uint)bVar2 * 2));
      param_2 = puVar5;
    } while (iVar3 != 0);
    param_2 = (undefined4 *)((int)puVar5 + _DAT_0044c108);
    iVar3 = 0x18;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}


// ==== FUN_004293a0 @ 004293a0 size=96

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004293a0(byte *param_1,int param_2,int param_3,int param_4)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  
  _DAT_0044c108 = param_4 + 0x60;
  iVar4 = 0x18;
  puVar5 = (undefined4 *)(param_2 + 0x60);
  iVar3 = 0x18;
  do {
    do {
      bVar2 = *param_1;
      puVar5 = puVar5 + -1;
      pbVar1 = param_1 + 1;
      param_1 = param_1 + 2;
      iVar3 = iVar3 + -1;
      *puVar5 = CONCAT22(*(undefined2 *)(param_3 + (uint)bVar2 * 2),
                         *(undefined2 *)(param_3 + (uint)*pbVar1 * 2));
    } while (iVar3 != 0);
    puVar5 = (undefined4 *)((int)puVar5 + _DAT_0044c108);
    iVar3 = 0x18;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}


// ==== FUN_00429400 @ 00429400 size=76

undefined4 * __thiscall FUN_00429400(void *this,uint param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  InitializeCriticalSection((LPCRITICAL_SECTION)((int)this + 0x180));
  puVar2 = (undefined4 *)this;
  for (iVar1 = 0x60; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)((int)this + 0x198);
  for (iVar1 = 0x26; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined4 *)((int)this + 0x1ac) = 0x7fffffff;
  *(undefined4 *)((int)this + 0x234) = 0;
  FUN_00429450(this,param_1);
  return (undefined4 *)this;
}


// ==== FUN_00429450 @ 00429450 size=40

void __thiscall FUN_00429450(void *this,uint param_1)

{
  if ((param_1 & 0x1f) != 0) {
    *(uint *)((int)this + 0x230) = param_1 + (0x20 - (param_1 & 0x1f));
    return;
  }
  *(uint *)((int)this + 0x230) = param_1;
  return;
}


// ==== FUN_00429480 @ 00429480 size=1471

undefined4 * __thiscall FUN_00429480(void *this,uint param_1,char *param_2,undefined4 param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  undefined4 *puVar1;
  SIZE_T SVar2;
  int iVar3;
  char *_Source;
  int *piVar4;
  LPVOID pvVar5;
  SIZE_T *pSVar6;
  SIZE_T dwSize;
  uint uVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  DWORD DVar11;
  
  if ((*(int *)((int)this + 0x234) == 0) || (iVar3 = FUN_00429ca0(this,param_2,param_3), iVar3 != 0)
     ) {
    lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x180);
    EnterCriticalSection(lpCriticalSection);
    _Source = FUN_0042a140(param_2);
    uVar8 = param_1;
    if ((param_1 & 0x1f) != 0) {
      uVar8 = (param_1 - (param_1 & 0x1f)) + 0x20;
    }
    if (uVar8 == 0) {
      LeaveCriticalSection(lpCriticalSection);
      FUN_00429e30(&DAT_004495d0,_Source,param_3,0x7d01,0);
      return (undefined4 *)0x0;
    }
    pSVar6 = (SIZE_T *)((int)this + 8);
    param_1 = 0;
    do {
      if ((pSVar6[-1] != 0) && (puVar9 = (undefined4 *)*pSVar6, puVar9 != (undefined4 *)0x0)) {
        do {
          if ((int)(uVar8 + 0x140) <= (int)puVar9[0xd]) {
            puVar1 = (undefined4 *)((int)puVar9 + uVar8 + 0x40);
            *puVar1 = DAT_00444ca8;
            puVar1[1] = DAT_00444cac;
            puVar1[0xe] = DAT_00444c9c;
            puVar1[0xf] = DAT_00444ca0;
            _strncpy((char *)(puVar1 + 2),_Source,0x18);
            puVar1[8] = param_3;
            puVar1[0xd] = (puVar9[0xd] - uVar8) + -0x40;
            iVar3 = puVar9[10];
            puVar1[10] = iVar3;
            puVar1[9] = puVar9;
            if (iVar3 != 0) {
              *(undefined4 **)(iVar3 + 0x24) = puVar1;
            }
            iVar3 = puVar9[0xc];
            puVar1[0xc] = iVar3;
            puVar1[0xb] = puVar9[0xb];
            if (iVar3 != 0) {
              *(undefined4 **)(iVar3 + 0x2c) = puVar1;
            }
            if (puVar1[0xb] == 0) {
              *(undefined4 **)((int)this + param_1 * 0xc + 8) = puVar1;
            }
            else {
              *(undefined4 **)(puVar1[0xb] + 0x30) = puVar1;
            }
            _strncpy((char *)(puVar9 + 2),_Source,0x18);
            puVar9[8] = param_3;
            puVar9[0xd] = -uVar8;
            puVar9[10] = puVar1;
            puVar9[0xc] = 0;
            puVar9[0xb] = 0;
            uVar7 = *(int *)((int)this + 0x1a0) + uVar8;
            *(uint *)((int)this + 0x1a0) = uVar7;
            if (uVar7 <= *(uint *)((int)this + 0x198)) {
              uVar7 = *(uint *)((int)this + 0x198);
            }
            *(uint *)((int)this + 0x198) = uVar7;
            uVar7 = *(uint *)((int)this + 0x1ac);
            if (uVar8 < *(uint *)((int)this + 0x1ac)) {
              uVar7 = uVar8;
            }
            *(uint *)((int)this + 0x1ac) = uVar7;
            uVar7 = *(uint *)((int)this + 0x1a8);
            if (*(uint *)((int)this + 0x1a8) < uVar8) {
              uVar7 = uVar8;
            }
            uVar8 = *(int *)((int)this + 0x1a4) + 1;
            *(uint *)((int)this + 0x1a8) = uVar7;
            *(uint *)((int)this + 0x1a4) = uVar8;
            if (uVar8 <= *(uint *)((int)this + 0x19c)) {
              uVar8 = *(uint *)((int)this + 0x19c);
            }
            *(uint *)((int)this + 0x19c) = uVar8;
            LeaveCriticalSection(lpCriticalSection);
            return puVar9 + 0x10;
          }
          if ((int)uVar8 <= (int)puVar9[0xd]) {
            _strncpy((char *)(puVar9 + 2),_Source,0x18);
            puVar9[8] = param_3;
            puVar9[0xd] = -puVar9[0xd];
            if (puVar9[0xc] != 0) {
              *(undefined4 *)(puVar9[0xc] + 0x2c) = puVar9[0xb];
            }
            if (puVar9[0xb] == 0) {
              *(undefined4 *)((int)this + param_1 * 0xc + 8) = puVar9[0xc];
            }
            else {
              *(undefined4 *)(puVar9[0xb] + 0x30) = puVar9[0xc];
            }
            puVar9[0xc] = 0;
            puVar9[0xb] = 0;
            uVar8 = *(int *)((int)this + 0x1a0) - puVar9[0xd];
            *(uint *)((int)this + 0x1a0) = uVar8;
            if (uVar8 <= *(uint *)((int)this + 0x198)) {
              uVar8 = *(uint *)((int)this + 0x198);
            }
            *(uint *)((int)this + 0x198) = uVar8;
            uVar8 = -puVar9[0xd];
            if (*(uint *)((int)this + 0x1ac) <= (uint)-puVar9[0xd]) {
              uVar8 = *(uint *)((int)this + 0x1ac);
            }
            uVar7 = *(uint *)((int)this + 0x1a8);
            *(uint *)((int)this + 0x1ac) = uVar8;
            uVar8 = -puVar9[0xd];
            if (uVar8 < uVar7 || -uVar7 == puVar9[0xd]) {
              uVar8 = uVar7;
            }
            uVar7 = *(int *)((int)this + 0x1a4) + 1;
            *(uint *)((int)this + 0x1a8) = uVar8;
            *(uint *)((int)this + 0x1a4) = uVar7;
            if (uVar7 <= *(uint *)((int)this + 0x19c)) {
              uVar7 = *(uint *)((int)this + 0x19c);
            }
            *(uint *)((int)this + 0x19c) = uVar7;
            goto LAB_00429a27;
          }
          puVar9 = (undefined4 *)puVar9[0xc];
        } while (puVar9 != (undefined4 *)0x0);
      }
      param_1 = param_1 + 1;
      pSVar6 = pSVar6 + 3;
    } while ((int)param_1 < 0x20);
    for (dwSize = *(SIZE_T *)((int)this + 0x230); (int)dwSize < (int)(uVar8 + 0x40);
        dwSize = dwSize + *(SIZE_T *)((int)this + 0x230)) {
    }
    iVar3 = 0;
    piVar4 = (int *)((int)this + 4);
    do {
      if (*piVar4 == 0) break;
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 3;
    } while (iVar3 < 0x20);
    if (iVar3 == 0x20) {
      LeaveCriticalSection(lpCriticalSection);
      DVar11 = 0;
      uVar10 = 0x7d02;
    }
    else {
      if ((int)dwSize < (int)(uVar8 + 0x180)) {
        pvVar5 = VirtualAlloc((LPVOID)0x0,dwSize,0x1000,4);
        pSVar6 = (SIZE_T *)((int)this + iVar3 * 0xc);
        pSVar6[1] = (SIZE_T)pvVar5;
        if (pvVar5 != (LPVOID)0x0) {
          *pSVar6 = dwSize;
          pSVar6[2] = 0;
          puVar9 = (undefined4 *)pSVar6[1];
          *puVar9 = DAT_00444ca8;
          puVar9[1] = DAT_00444cac;
          puVar9[0xe] = DAT_00444c9c;
          puVar9[0xf] = DAT_00444ca0;
          _strncpy((char *)(puVar9 + 2),_Source,0x18);
          puVar9[8] = param_3;
          puVar9[0xd] = 0x40 - dwSize;
          puVar9[10] = 0;
          puVar9[9] = 0;
          puVar9[0xb] = 0;
          puVar9[0xc] = 0;
          uVar8 = *(int *)((int)this + 0x1a0) - (0x40 - dwSize);
          *(uint *)((int)this + 0x1a0) = uVar8;
          if (uVar8 <= *(uint *)((int)this + 0x198)) {
            uVar8 = *(uint *)((int)this + 0x198);
          }
          *(uint *)((int)this + 0x198) = uVar8;
          uVar8 = -puVar9[0xd];
          if (*(uint *)((int)this + 0x1ac) <= (uint)-puVar9[0xd]) {
            uVar8 = *(uint *)((int)this + 0x1ac);
          }
          uVar7 = *(uint *)((int)this + 0x1a8);
          *(uint *)((int)this + 0x1ac) = uVar8;
          uVar8 = -puVar9[0xd];
          if (uVar8 < uVar7 || -uVar7 == puVar9[0xd]) {
            uVar8 = uVar7;
          }
          uVar7 = *(int *)((int)this + 0x1a4) + 1;
          *(uint *)((int)this + 0x1a8) = uVar8;
          *(uint *)((int)this + 0x1a4) = uVar7;
          if (uVar7 <= *(uint *)((int)this + 0x19c)) {
            uVar7 = *(uint *)((int)this + 0x19c);
          }
          *(uint *)((int)this + 0x19c) = uVar7;
          *(SIZE_T *)((int)this + iVar3 * 4 + 0x1b0) = dwSize;
          goto LAB_00429a27;
        }
      }
      else {
        pvVar5 = VirtualAlloc((LPVOID)0x0,dwSize,0x1000,4);
        pSVar6 = (SIZE_T *)((int)this + iVar3 * 0xc);
        pSVar6[1] = (SIZE_T)pvVar5;
        if (pvVar5 != (LPVOID)0x0) {
          *pSVar6 = dwSize;
          puVar9 = (undefined4 *)pSVar6[1];
          puVar1 = (undefined4 *)((int)puVar9 + uVar8 + 0x40);
          *puVar1 = DAT_00444ca8;
          puVar1[1] = DAT_00444cac;
          puVar1[0xe] = DAT_00444c9c;
          puVar1[0xf] = DAT_00444ca0;
          _strncpy((char *)(puVar1 + 2),_Source,0x18);
          puVar1[8] = param_3;
          SVar2 = *pSVar6;
          puVar1[9] = puVar9;
          puVar1[0xd] = (SVar2 - uVar8) + -0x80;
          puVar1[10] = 0;
          puVar1[0xb] = 0;
          puVar1[0xc] = 0;
          pSVar6[2] = (SIZE_T)puVar1;
          *puVar9 = DAT_00444ca8;
          puVar9[1] = DAT_00444cac;
          puVar9[0xe] = DAT_00444c9c;
          puVar9[0xf] = DAT_00444ca0;
          _strncpy((char *)(puVar9 + 2),_Source,0x18);
          puVar9[0xd] = -uVar8;
          puVar9[8] = param_3;
          puVar9[10] = puVar1;
          puVar9[9] = 0;
          puVar9[0xb] = 0;
          puVar9[0xc] = 0;
          uVar7 = *(int *)((int)this + 0x1a0) + uVar8;
          *(uint *)((int)this + 0x1a0) = uVar7;
          if (uVar7 <= *(uint *)((int)this + 0x198)) {
            uVar7 = *(uint *)((int)this + 0x198);
          }
          *(uint *)((int)this + 0x198) = uVar7;
          uVar7 = *(uint *)((int)this + 0x1ac);
          if (uVar8 < *(uint *)((int)this + 0x1ac)) {
            uVar7 = uVar8;
          }
          *(uint *)((int)this + 0x1ac) = uVar7;
          uVar7 = *(uint *)((int)this + 0x1a8);
          if (*(uint *)((int)this + 0x1a8) < uVar8) {
            uVar7 = uVar8;
          }
          uVar8 = *(int *)((int)this + 0x1a4) + 1;
          *(uint *)((int)this + 0x1a8) = uVar7;
          *(uint *)((int)this + 0x1a4) = uVar8;
          if (uVar8 <= *(uint *)((int)this + 0x19c)) {
            uVar8 = *(uint *)((int)this + 0x19c);
          }
          *(uint *)((int)this + 0x19c) = uVar8;
          *(SIZE_T *)((int)this + iVar3 * 4 + 0x1b0) = dwSize;
LAB_00429a27:
          LeaveCriticalSection(lpCriticalSection);
          return puVar9 + 0x10;
        }
      }
      LeaveCriticalSection(lpCriticalSection);
      DVar11 = GetLastError();
      uVar10 = 0x7d03;
    }
    FUN_00429e30(&DAT_004495d0,_Source,param_3,uVar10,DVar11);
  }
  return (undefined4 *)0x0;
}


// ==== FUN_00429a40 @ 00429a40 size=599

void __thiscall FUN_00429a40(void *this,int param_1,char *param_2,int param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  int iVar2;
  int iVar3;
  char *_Source;
  int iVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  
  if ((*(int *)((int)this + 0x234) == 0) || (iVar3 = FUN_00429ca0(this,param_2,param_3), iVar3 != 0)
     ) {
    lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x180);
    EnterCriticalSection(lpCriticalSection);
    _Source = FUN_0042a140(param_2);
    piVar1 = *(int **)(param_1 + -0x1c);
    iVar3 = *(int *)(param_1 + -0x18);
    piVar6 = (int *)(param_1 - 0x40);
    if (*(int *)(param_1 + -0xc) < 0) {
      iVar4 = 2;
      bVar9 = true;
      piVar7 = piVar6;
      piVar8 = &DAT_00444ca8;
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        bVar9 = *piVar7 == *piVar8;
        piVar7 = piVar7 + 1;
        piVar8 = piVar8 + 1;
      } while (bVar9);
      if (bVar9) {
        iVar4 = 2;
        bVar9 = true;
        piVar7 = (int *)(param_1 + -8);
        piVar8 = &DAT_00444c9c;
        do {
          if (iVar4 == 0) break;
          iVar4 = iVar4 + -1;
          bVar9 = *piVar7 == *piVar8;
          piVar7 = piVar7 + 1;
          piVar8 = piVar8 + 1;
        } while (bVar9);
        if (bVar9) {
          iVar4 = *(int *)(param_1 + -0xc);
          *(int *)(param_1 + -0xc) = -iVar4;
          *(int *)((int)this + 0x1a0) = *(int *)((int)this + 0x1a0) + iVar4;
          *(int *)((int)this + 0x1a4) = *(int *)((int)this + 0x1a4) + -1;
          iVar4 = 0;
          puVar5 = (undefined4 *)((int)this + 4);
          do {
            if (((int *)*puVar5 <= piVar6) && (piVar6 < (int *)(puVar5[-1] + (int)*puVar5))) break;
            iVar4 = iVar4 + 1;
            puVar5 = puVar5 + 3;
          } while (iVar4 < 0x20);
          if (iVar4 != 0x20) {
            bVar9 = false;
            if ((piVar1 != (int *)0x0) && (0 < piVar1[0xd])) {
              iVar2 = *(int *)(param_1 + -0xc);
              bVar9 = true;
              piVar1[10] = iVar3;
              piVar1[0xd] = piVar1[0xd] + 0x40 + iVar2;
              piVar6 = piVar1;
              if (iVar3 != 0) {
                *(int **)(iVar3 + 0x24) = piVar1;
              }
            }
            if ((iVar3 != 0) && (0 < *(int *)(iVar3 + 0x34))) {
              piVar6[0xd] = piVar6[0xd] + *(int *)(iVar3 + 0x34) + 0x40;
              piVar6[10] = *(int *)(iVar3 + 0x28);
              if (*(int *)(iVar3 + 0x28) != 0) {
                *(int **)(*(int *)(iVar3 + 0x28) + 0x24) = piVar6;
              }
              if (!bVar9) {
                piVar6[0xc] = *(int *)(iVar3 + 0x30);
                piVar6[0xb] = *(int *)(iVar3 + 0x2c);
                if (*(int *)(iVar3 + 0x30) != 0) {
                  *(int **)(*(int *)(iVar3 + 0x30) + 0x2c) = piVar6;
                }
                if (*(int *)(iVar3 + 0x2c) == 0) {
                  *(int **)((int)this + iVar4 * 0xc + 8) = piVar6;
                }
                else {
                  *(int **)(*(int *)(iVar3 + 0x2c) + 0x30) = piVar6;
                }
                goto LAB_00429c11;
              }
              if (piVar6[0xc] != 0) {
                *(int *)(piVar6[0xc] + 0x2c) = piVar6[0xb];
              }
              if (piVar6[0xb] == 0) {
                *(int *)((int)this + iVar4 * 0xc + 8) = piVar6[0xc];
              }
              else {
                *(int *)(piVar6[0xb] + 0x30) = piVar6[0xc];
              }
              if (*(int *)(iVar3 + 0x30) != 0) {
                *(undefined4 *)(*(int *)(iVar3 + 0x30) + 0x2c) = *(undefined4 *)(iVar3 + 0x2c);
              }
              if (*(int *)(iVar3 + 0x2c) == 0) {
                *(undefined4 *)((int)this + iVar4 * 0xc + 8) = *(undefined4 *)(iVar3 + 0x30);
              }
              else {
                *(undefined4 *)(*(int *)(iVar3 + 0x2c) + 0x30) = *(undefined4 *)(iVar3 + 0x30);
              }
              iVar3 = *(int *)((int)this + iVar4 * 0xc + 8);
              piVar6[0xb] = 0;
              piVar6[0xc] = iVar3;
              *(int **)((int)this + iVar4 * 0xc + 8) = piVar6;
              if (piVar6[0xc] != 0) {
                *(int **)(piVar6[0xc] + 0x2c) = piVar6;
              }
            }
            if (!bVar9) {
              piVar6[0xc] = *(int *)((int)this + iVar4 * 0xc + 8);
              piVar6[0xb] = 0;
              *(int **)((int)this + iVar4 * 0xc + 8) = piVar6;
              if (piVar6[0xc] != 0) {
                *(int **)(piVar6[0xc] + 0x2c) = piVar6;
              }
            }
LAB_00429c11:
            _strncpy((char *)(piVar6 + 2),_Source,0x18);
            piVar6[8] = param_3;
            LeaveCriticalSection(lpCriticalSection);
            return;
          }
        }
      }
    }
    LeaveCriticalSection(lpCriticalSection);
    FUN_00429e30(&DAT_004495d0,_Source,param_3,0x7d01,0);
  }
  return;
}


// ==== FUN_00429ca0 @ 00429ca0 size=286

undefined4 __thiscall FUN_00429ca0(void *this,char *param_1,undefined4 param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  int *piVar9;
  bool bVar10;
  uint uStack_4;
  
  lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x180);
  EnterCriticalSection(lpCriticalSection);
  pcVar2 = FUN_0042a140(param_1);
  uStack_4 = 0;
  puVar7 = (undefined4 *)((int)this + 4);
  do {
    if ((int *)*puVar7 != (int *)0x0) {
      iVar6 = 0;
      piVar1 = (int *)*puVar7;
      while (piVar1 != (int *)0x0) {
        iVar4 = 2;
        bVar10 = true;
        piVar8 = piVar1;
        piVar9 = &DAT_00444ca8;
        do {
          if (iVar4 == 0) break;
          iVar4 = iVar4 + -1;
          bVar10 = *piVar8 == *piVar9;
          piVar8 = piVar8 + 1;
          piVar9 = piVar9 + 1;
        } while (bVar10);
        if (!bVar10) {
LAB_00429d62:
          LeaveCriticalSection(lpCriticalSection);
          uVar3 = FUN_00429e30(&DAT_004495d0,pcVar2,param_2,32000,0);
          return uVar3;
        }
        iVar4 = 2;
        bVar10 = true;
        piVar8 = piVar1 + 0xe;
        piVar9 = &DAT_00444c9c;
        do {
          if (iVar4 == 0) break;
          iVar4 = iVar4 + -1;
          bVar10 = *piVar8 == *piVar9;
          piVar8 = piVar8 + 1;
          piVar9 = piVar9 + 1;
        } while (bVar10);
        if (((!bVar10) ||
            ((piVar8 = (int *)piVar1[10], piVar8 != (int *)0x0 && ((int *)piVar8[9] != piVar1)))) ||
           ((piVar1[0xc] != 0 && (*(int **)(piVar1[0xc] + 0x2c) != piVar1)))) goto LAB_00429d62;
        uVar5 = piVar1[0xd] >> 0x1f;
        iVar6 = iVar6 + 0x40 + ((piVar1[0xd] ^ uVar5) - uVar5);
        piVar1 = piVar8;
      }
      if (puVar7[-1] != iVar6) {
        LeaveCriticalSection(lpCriticalSection);
        uVar3 = FUN_00429e30(&DAT_004495d0,pcVar2,param_2,32000,0);
        return uVar3;
      }
    }
    puVar7 = puVar7 + 3;
    uStack_4 = uStack_4 + 1;
    if (0x1f < uStack_4) {
      LeaveCriticalSection(lpCriticalSection);
      return 1;
    }
  } while( true );
}


// ==== FUN_00429e00 @ 00429e00 size=40

LPCRITICAL_SECTION __fastcall FUN_00429e00(LPCRITICAL_SECTION param_1)

{
  int iVar1;
  LPCRITICAL_SECTION p_Var2;
  
  InitializeCriticalSection(param_1);
  p_Var2 = param_1 + 1;
  for (iVar1 = 0x880; iVar1 != 0; iVar1 = iVar1 + -1) {
    p_Var2->DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
    p_Var2 = (LPCRITICAL_SECTION)&p_Var2->LockCount;
  }
  param_1[0x16b].SpinCount = 0;
  param_1[0x16b].LockSemaphore = (HANDLE)0x0;
  return param_1;
}


// ==== FUN_00429e30 @ 00429e30 size=191

undefined4 __thiscall
FUN_00429e30(void *this,char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  EnterCriticalSection((LPCRITICAL_SECTION)this);
  if (*(int *)((int)this + 0x2218) < 0x20) {
    _strncpy((char *)(*(int *)((int)this + 0x2218) * 0x110 + 0x18 + (int)this),param_1,0x104);
    *(undefined4 *)(*(int *)((int)this + 0x2218) * 0x110 + 0x11c + (int)this) = param_2;
    *(undefined4 *)(*(int *)((int)this + 0x2218) * 0x110 + 0x120 + (int)this) = param_3;
    *(undefined4 *)(*(int *)((int)this + 0x2218) * 0x110 + 0x124 + (int)this) = param_4;
    *(int *)((int)this + 0x2218) = *(int *)((int)this + 0x2218) + 1;
    LeaveCriticalSection((LPCRITICAL_SECTION)this);
    return 0;
  }
  *(int *)((int)this + 0x221c) = *(int *)((int)this + 0x221c) + 1;
  LeaveCriticalSection((LPCRITICAL_SECTION)this);
  return 0;
}


// ==== FUN_00429ef0 @ 00429ef0 size=51

HANDLE __thiscall FUN_00429ef0(void *this,undefined4 *param_1)

{
  HANDLE pvVar1;
  int iVar2;
  undefined4 *puVar3;
  
  EnterCriticalSection((LPCRITICAL_SECTION)this);
  if (param_1 != (undefined4 *)0x0) {
    puVar3 = (undefined4 *)((int)this + 0x18);
    for (iVar2 = 0x880; iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_1 = *puVar3;
      puVar3 = puVar3 + 1;
      param_1 = param_1 + 1;
    }
  }
  pvVar1 = *(HANDLE *)((int)this + 0x2218);
  LeaveCriticalSection((LPCRITICAL_SECTION)this);
  return pvVar1;
}


// ==== FUN_00429f30 @ 00429f30 size=247

undefined4 __thiscall FUN_00429f30(LPCRITICAL_SECTION param_1,undefined4 param_2)

{
  FILE *pFVar1;
  int iVar2;
  
  pFVar1 = (FILE *)FUN_00438ff5(param_2,&DAT_00444db4);
  if (pFVar1 != (FILE *)0x0) {
    FUN_00439141((int *)pFVar1,(byte *)s_______________________00444d9c);
    FUN_00439141((int *)pFVar1,(byte *)s_Application_Error_Log_00444d84);
    FUN_00439141((int *)pFVar1,(byte *)s_______________________00444d6c);
    FUN_00439141((int *)pFVar1,(byte *)s__________________________________00444d24);
    FUN_00439141((int *)pFVar1,(byte *)s_Code_Code_Aux_Line_Source_File_00444cf8);
    FUN_00439141((int *)pFVar1,(byte *)s__________________________________00444d24);
    EnterCriticalSection(param_1);
    iVar2 = 0;
    if (0 < (int)param_1[0x16b].LockSemaphore) {
      do {
        FUN_00439141((int *)pFVar1,(byte *)s__8d__8d__6d__s_00444ce0);
        iVar2 = iVar2 + 1;
      } while (iVar2 < (int)param_1[0x16b].LockSemaphore);
    }
    if ((int)param_1[0x16b].SpinCount < 1) {
      FUN_00439141((int *)pFVar1,&DAT_00444cb4);
    }
    else {
      FUN_00439141((int *)pFVar1,(byte *)s_Error_Overflow___d_errors_discar_00444cb8);
    }
    LeaveCriticalSection(param_1);
    FUN_004388a8(pFVar1);
    return 1;
  }
  return 0;
}


// ==== FUN_0042a040 @ 0042a040 size=16

void __fastcall FUN_0042a040(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  return;
}


// ==== FUN_0042a050 @ 0042a050 size=190

undefined4 __thiscall FUN_0042a050(void *this,int param_1,byte *param_2)

{
  uint *puVar1;
  FILE *pFVar2;
  DWORD DVar3;
  undefined4 uVar4;
  char *pcVar5;
  
  FUN_0042a110((int *)this);
  pFVar2 = FUN_0042a170(param_1,param_2);
  if (pFVar2 == (FILE *)0x0) {
    DVar3 = GetLastError();
    uVar4 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_General_cpp_00444db8,0x20,43000,DVar3)
    ;
    return uVar4;
  }
  puVar1 = (uint *)((int)this + 4);
  FUN_00438791((char *)puVar1,4,1,(int *)pFVar2);
  pcVar5 = (char *)FUN_00429480(&DAT_00449350,*puVar1 << 2,
                                s_E__WORK_VSS_API_base_General_cpp_00444db8,0x24);
  *(char **)this = pcVar5;
  if (pcVar5 == (char *)0x0) {
    FUN_004388a8(pFVar2);
    DVar3 = GetLastError();
    uVar4 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_General_cpp_00444db8,0x27,0xa7f9,DVar3
                        );
    return uVar4;
  }
  FUN_00438791(pcVar5,4,*puVar1,(int *)pFVar2);
  FUN_004388a8(pFVar2);
  return 1;
}


// ==== FUN_0042a110 @ 0042a110 size=42

void __fastcall FUN_0042a110(int *param_1)

{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_API_base_General_cpp_00444db8,0x38);
    *param_1 = 0;
  }
  param_1[1] = 0;
  return;
}


// ==== FUN_0042a140 @ 0042a140 size=48

char * __cdecl FUN_0042a140(char *param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  
  uVar3 = 0xffffffff;
  pcVar4 = param_1;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  do {
    uVar2 = uVar3;
    uVar3 = uVar2 - 1;
    if ((int)uVar3 < 1) {
      if (param_1[uVar3] != '\\') {
        return param_1 + uVar3;
      }
      break;
    }
  } while (param_1[uVar3] != '\\');
  return param_1 + uVar2;
}


// ==== FUN_0042a170 @ 0042a170 size=147

FILE * __cdecl FUN_0042a170(int param_1,byte *param_2)

{
  byte *pbVar1;
  FILE *pFVar2;
  uint uVar3;
  void *this;
  int iVar4;
  byte local_24 [32];
  int local_4;
  
  pFVar2 = (FILE *)FUN_00438ff5(param_1,&DAT_00444578);
  if (pFVar2 != (FILE *)0x0) {
    FUN_00438791((char *)&param_1,4,1,(int *)pFVar2);
    pbVar1 = param_2;
    iVar4 = 0;
    if (0 < param_1) {
      do {
        FUN_00438791((char *)local_24,0x24,1,(int *)pFVar2);
        uVar3 = FUN_00440200(this,pbVar1,local_24);
        if (uVar3 == 0) {
          FUN_00438925((int *)pFVar2,local_4,0);
          return pFVar2;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_1);
    }
    FUN_004388a8(pFVar2);
  }
  return (FILE *)0x0;
}


// ==== FUN_0042a210 @ 0042a210 size=72

undefined4 * __fastcall FUN_0042a210(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x683; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x683;
  for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x885] = 0;
  param_1[0x883] = 0;
  param_1[0x884] = 0;
  param_1[0x886] = 0;
  param_1[0x887] = 0xffff;
  param_1[0x888] = 0xffff;
  return param_1;
}


// ==== FUN_0042a260 @ 0042a260 size=524

undefined4 __thiscall FUN_0042a260(void *this,int param_1,byte *param_2)

{
  uint *puVar1;
  FILE *pFVar2;
  undefined4 uVar3;
  char *pcVar4;
  undefined4 *puVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint local_8;
  uint local_4;
  
  FUN_0042a470((undefined4 *)this);
  pFVar2 = FUN_0042a170(param_1,param_2);
  if (pFVar2 == (FILE *)0x0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x25,44000,0);
    return uVar3;
  }
  puVar1 = (uint *)((int)this + 0x2218);
  FUN_00438791((char *)puVar1,4,1,(int *)pFVar2);
  FUN_00438791((char *)&local_8,4,1,(int *)pFVar2);
  FUN_00438791((char *)&local_4,4,1,(int *)pFVar2);
  if (0 < (int)*puVar1) {
    pcVar4 = (char *)FUN_00429480(&DAT_00449350,*puVar1 * 0x3f,
                                  s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x30);
    *(char **)((int)this + 0x220c) = pcVar4;
    if (pcVar4 == (char *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x31,0xabe1,0);
      return uVar3;
    }
    FUN_00438791(pcVar4,0x3f,*puVar1,(int *)pFVar2);
  }
  if (0 < (int)local_8) {
    pcVar4 = (char *)FUN_00429480(&DAT_00449350,local_8 << 2,
                                  s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x3b);
    *(char **)((int)this + 0x2210) = pcVar4;
    if (pcVar4 == (char *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x3c,0xabe1,0);
      return uVar3;
    }
    FUN_00438791(pcVar4,4,local_8,(int *)pFVar2);
  }
  FUN_00438791((char *)((int)this + 0x1a0c),8,0x100,(int *)pFVar2);
  if (0 < (int)local_4) {
    puVar5 = FUN_00429480(&DAT_00449350,local_4,s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x49);
    *(undefined4 **)((int)this + 0x2214) = puVar5;
    if (puVar5 == (undefined4 *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x4a,0xabe1,0);
      return uVar3;
    }
    for (uVar7 = local_4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    for (local_4 = local_4 & 3; local_4 != 0; local_4 = local_4 - 1) {
      *(undefined1 *)puVar5 = 0;
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
  }
  FUN_004388a8(pFVar2);
  iVar9 = 0;
  if (0 < (int)*puVar1) {
    iVar8 = 0;
    do {
      pcVar4 = (char *)(*(int *)((int)this + 0x220c) + iVar8);
      if (*pcVar4 == '\x04') {
        *(int *)(pcVar4 + 7) = *(int *)(pcVar4 + 7) + *(int *)((int)this + 0x2214);
      }
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + 0x3f;
    } while (iVar9 < (int)*puVar1);
  }
  piVar6 = (int *)((int)this + 0x1a0c);
  iVar9 = 0x100;
  do {
    if (0 < piVar6[1]) {
      *piVar6 = *piVar6 + *(int *)((int)this + 0x2210);
    }
    piVar6 = piVar6 + 2;
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  return 1;
}


// ==== FUN_0042a470 @ 0042a470 size=160

void __fastcall FUN_0042a470(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (param_1[0x883] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0x883],s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x6a);
  }
  if (param_1[0x884] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0x884],s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x6c);
  }
  if (param_1[0x885] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0x885],s_E__WORK_VSS_API_base_hotspot_cpp_00444dec,0x6e);
  }
  puVar2 = param_1;
  for (iVar1 = 0x683; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x683;
  for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x885] = 0;
  param_1[0x883] = 0;
  param_1[0x884] = 0;
  param_1[0x886] = 0;
  param_1[0x887] = 0xffff;
  param_1[0x888] = 0xffff;
  return;
}


// ==== FUN_0042a510 @ 0042a510 size=630

void __thiscall FUN_0042a510(void *this,int *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar5;
  uint uVar6;
  uint local_4;
  
  uVar6 = 0;
  cVar2 = '\0';
  local_4 = 0;
  iVar3 = FUN_0042ab60(this,*param_1,param_1[1]);
  if (iVar3 != 0xffff) {
    puVar4 = (undefined1 *)(*(int *)((int)this + 0x220c) + iVar3 * 0x3f);
    cVar1 = puVar4[1];
    if (cVar1 != '\x03') {
      switch(*puVar4) {
      case 0:
        cVar2 = (&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(byte)(&DAT_00444de0)[param_1[2]] & (uint)*(ushort *)(puVar4 + 5);
        break;
      case 1:
        cVar2 = (&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(byte)(&DAT_00444de0)[param_1[2]] & (uint)*(ushort *)(puVar4 + 5);
        if ((uVar6 & 2) != 0) {
          local_4 = 4;
        }
        if ((uVar6 & 8) != 0) {
          local_4 = local_4 | 8;
        }
        break;
      case 2:
        if (cVar1 == '\x02') {
LAB_0042a699:
          cVar2 = '\x02';
        }
        else {
          if (((&DAT_00444de0)[param_1[2]] & 2) != 0) {
            uVar6 = 2;
            cVar2 = '\x02';
            iVar5 = FUN_0042b060(this,(uint)(byte)puVar4[4]);
            if (iVar5 != 0xffff) {
              *(undefined1 *)(iVar5 * 0x3f + 1 + *(int *)((int)this + 0x220c)) = 0;
              FUN_0042aa50(this,iVar5,2,0,0,(undefined4 *)0x0);
            }
            break;
          }
LAB_0042a64f:
          cVar2 = '\x01';
        }
        uVar6 = 0;
        break;
      case 3:
        if (cVar1 == '\x02') {
          if (((&DAT_00444de0)[param_1[2]] & 2) == 0) goto LAB_0042a699;
          cVar2 = '\x01';
          uVar6 = 2;
        }
        else {
          if (((&DAT_00444de0)[param_1[2]] & 2) == 0) goto LAB_0042a64f;
          uVar6 = 2;
          cVar2 = '\x02';
        }
        break;
      case 4:
        if (cVar1 == '\x02') goto LAB_0042a699;
        cVar2 = (&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(byte)(&DAT_00444de0)[param_1[2]] & (uint)*(ushort *)(puVar4 + 5) & 2;
      }
    }
  }
  iVar5 = *(int *)((int)this + 0x2220);
  if ((iVar5 != 0xffff) && (iVar5 != iVar3)) {
    puVar4 = (undefined1 *)(iVar5 * 0x3f + *(int *)((int)this + 0x220c));
    switch(*puVar4) {
    case 0:
    case 1:
      if (puVar4[1] == '\x03') goto switchD_0042a6cd_default;
      puVar4[1] = 0;
      iVar5 = *(int *)((int)this + 0x2220);
      break;
    case 2:
    case 3:
    case 4:
      if ((puVar4[1] == '\x03') || (puVar4[1] == '\x02')) goto switchD_0042a6cd_default;
      puVar4[1] = 0;
      iVar5 = *(int *)((int)this + 0x2220);
      break;
    default:
      goto switchD_0042a6cd_default;
    }
    FUN_0042aa50(this,iVar5,2,0,1,param_1);
  }
switchD_0042a6cd_default:
  if (iVar3 != 0xffff) {
    cVar1 = *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3 * 0x3f);
    if (cVar1 != '\x03') {
      if ((iVar3 != *(int *)((int)this + 0x2220)) || (cVar2 != cVar1)) {
        local_4 = local_4 | 2;
      }
      local_4 = local_4 | uVar6 != 0;
      if (local_4 != 0) {
        *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3 * 0x3f) = cVar2;
        FUN_0042aa50(this,iVar3,local_4,uVar6,1,param_1);
      }
    }
  }
  *(int *)((int)this + 0x2220) = iVar3;
  return;
}


// ==== FUN_0042a7b0 @ 0042a7b0 size=508

void __thiscall FUN_0042a7b0(void *this,char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  ushort *puVar6;
  char cVar7;
  uint uVar8;
  uint uVar9;
  int local_8;
  uint local_4;
  
  iVar3 = FUN_0042a9b0((int)this);
  if (iVar3 != 0) {
    return;
  }
  if (*param_1 != '\x01') {
    return;
  }
  uVar8 = 0;
  cVar7 = '\0';
  local_4 = 0;
  local_8 = 0;
  iVar3 = *(int *)((int)this + (uint)(byte)param_1[1] * 8 + 0x1a10);
  if (iVar3 < 1) {
    return;
  }
  iVar5 = *(int *)((int)this + 0x220c);
  puVar6 = *(ushort **)((int)this + (uint)(byte)param_1[1] * 8 + 0x1a0c);
  while( true ) {
    uVar9 = (uint)*puVar6;
    iVar4 = uVar9 * 0x3f + iVar5;
    if ((((*(char *)(iVar4 + 2) == '\0') && (*(char *)(iVar4 + 3) == '\0')) &&
        (*(char *)(iVar4 + 1) != '\x03')) && (puVar6[1] == (ushort)(byte)param_1[3])) break;
    puVar6 = puVar6 + 2;
    local_8 = local_8 + 1;
    if (iVar3 <= local_8) {
      return;
    }
  }
  if (uVar9 == 0xffff) {
    return;
  }
  iVar3 = uVar9 * 0x3f;
  cVar1 = *(char *)(iVar5 + 1 + iVar3);
  if (cVar1 == '\x03') {
    return;
  }
  cVar2 = *(char *)(iVar5 + iVar3);
  if (cVar2 == '\0') {
    cVar7 = (&DAT_00444de4)[(byte)param_1[2]];
    uVar8 = (uint)(byte)(&DAT_00444de8)[(byte)param_1[2]] & (uint)*(ushort *)(iVar5 + 5 + iVar3);
    goto LAB_0042a961;
  }
  if (cVar2 == '\x02') {
    if (cVar1 == '\x02') {
LAB_0042a932:
      cVar7 = '\x02';
      uVar8 = 0;
      goto LAB_0042a961;
    }
    if (((&DAT_00444de8)[(byte)param_1[2]] & 2) != 0) {
      cVar7 = '\x02';
      uVar8 = 2;
      iVar5 = FUN_0042b060(this,(uint)*(byte *)(iVar5 + 4 + iVar3));
      if (iVar5 != 0xffff) {
        *(undefined1 *)(iVar5 * 0x3f + 1 + *(int *)((int)this + 0x220c)) = 0;
        FUN_0042aa50(this,iVar5,2,0,0,(undefined4 *)0x0);
      }
      goto LAB_0042a961;
    }
  }
  else {
    if (cVar2 != '\x03') goto LAB_0042a961;
    if (cVar1 == '\x02') {
      if (((&DAT_00444de8)[(byte)param_1[2]] & 2) != 0) {
        cVar7 = '\0';
        uVar8 = 2;
        goto LAB_0042a961;
      }
      goto LAB_0042a932;
    }
    if (((&DAT_00444de8)[(byte)param_1[2]] & 2) != 0) {
      cVar7 = '\x02';
      uVar8 = 2;
      goto LAB_0042a961;
    }
  }
  cVar7 = '\0';
  uVar8 = 0;
LAB_0042a961:
  if (cVar7 != *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3)) {
    local_4 = 2;
  }
  local_4 = local_4 | uVar8 != 0;
  if (local_4 != 0) {
    *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3) = cVar7;
    FUN_0042aa50(this,uVar9,local_4,uVar8,2,(undefined4 *)param_1);
  }
  return;
}


// ==== FUN_0042a9b0 @ 0042a9b0 size=55

undefined4 __fastcall FUN_0042a9b0(int param_1)

{
  int iVar1;
  
  if (((*(int *)(param_1 + 0x221c) != 0xffff) &&
      (iVar1 = *(int *)(param_1 + 0x220c) + *(int *)(param_1 + 0x221c) * 0x3f,
      *(char *)(iVar1 + 3) == '\0')) && (*(char *)(iVar1 + 2) == '\0')) {
    return 1;
  }
  return 0;
}


// ==== FUN_0042a9f0 @ 0042a9f0 size=94

undefined4 __thiscall FUN_0042a9f0(void *this,undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if (*(int *)((int)this + 0x1a08) == 0) {
    return 0;
  }
  puVar3 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a04) * 0x68);
  for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *puVar3;
    puVar3 = puVar3 + 1;
    param_1 = param_1 + 1;
  }
  uVar2 = *(int *)((int)this + 0x1a04) + 1U & 0x8000003f;
  if ((int)uVar2 < 0) {
    uVar2 = (uVar2 - 1 | 0xffffffc0) + 1;
  }
  *(uint *)((int)this + 0x1a04) = uVar2;
  *(int *)((int)this + 0x1a08) = *(int *)((int)this + 0x1a08) + -1;
  return 1;
}


// ==== FUN_0042aa50 @ 0042aa50 size=267

void __thiscall
FUN_0042aa50(void *this,int param_1,undefined4 param_2,undefined4 param_3,int param_4,
            undefined4 *param_5)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if (*(int *)((int)this + 0x1a08) < 0x40) {
    puVar3 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68);
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68) = param_1;
    *(undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 4) = param_2;
    *(undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 8) = param_3;
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0xc) = param_4;
    puVar3 = (undefined4 *)(*(int *)((int)this + 0x220c) + param_1 * 0x3f);
    puVar4 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0x10);
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
    *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
    if (param_4 == 1) {
      puVar3 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0x50);
      for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar3 = *param_5;
        param_5 = param_5 + 1;
        puVar3 = puVar3 + 1;
      }
    }
    else if (param_4 == 2) {
      *(undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 100) = *param_5;
    }
    uVar1 = *(int *)((int)this + 0x1a00) + 1U & 0x8000003f;
    if ((int)uVar1 < 0) {
      uVar1 = (uVar1 - 1 | 0xffffffc0) + 1;
    }
    *(uint *)((int)this + 0x1a00) = uVar1;
    *(int *)((int)this + 0x1a08) = *(int *)((int)this + 0x1a08) + 1;
  }
  return;
}


// ==== FUN_0042ab60 @ 0042ab60 size=83

int __thiscall FUN_0042ab60(void *this,int param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  if (0 < *(int *)((int)this + 0x2218)) {
    pcVar2 = (char *)(*(int *)((int)this + 0x220c) + 3);
    do {
      if ((((pcVar2[-1] == '\0') && (*pcVar2 == '\0')) && (*(int *)(pcVar2 + 0x2c) <= param_1)) &&
         (((param_1 < *(int *)(pcVar2 + 0x34) && (*(int *)(pcVar2 + 0x30) <= param_2)) &&
          (param_2 < *(int *)(pcVar2 + 0x38))))) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      pcVar2 = pcVar2 + 0x3f;
    } while (iVar1 < *(int *)((int)this + 0x2218));
  }
  return 0xffff;
}


// ==== FUN_0042abc0 @ 0042abc0 size=482

uint __thiscall FUN_0042abc0(void *this,int param_1,undefined4 param_2)

{
  switch(param_2) {
  case 1:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + param_1 * 0x3f);
  case 2:
    return (uint)*(ushort *)(*(int *)((int)this + 0x220c) + 5 + param_1 * 0x3f);
  case 3:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 1 + param_1 * 0x3f);
  case 4:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 2 + param_1 * 0x3f);
  case 5:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 3 + param_1 * 0x3f);
  case 6:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 4 + param_1 * 0x3f);
  case 7:
    return *(uint *)(*(int *)((int)this + 0x220c) + 7 + param_1 * 0x3f);
  case 8:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0xb + param_1 * 0x3f);
  case 9:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0xf + param_1 * 0x3f);
  case 10:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x13 + param_1 * 0x3f);
  case 0xb:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x17 + param_1 * 0x3f);
  case 0xc:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x1b + param_1 * 0x3f);
  case 0xd:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x1f + param_1 * 0x3f);
  case 0xe:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x23 + param_1 * 0x3f);
  case 0xf:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x2f + param_1 * 0x3f);
  case 0x10:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x33 + param_1 * 0x3f);
  case 0x11:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x27 + param_1 * 0x3f);
  case 0x12:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x2b + param_1 * 0x3f);
  default:
    return 0;
  }
}


// ==== FUN_0042adf0 @ 0042adf0 size=330

void __thiscall FUN_0042adf0(void *this,int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  
  switch(param_2) {
  case 2:
    *(undefined2 *)(*(int *)((int)this + 0x220c) + 5 + param_1 * 0x3f) = (undefined2)param_3;
    return;
  case 3:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 1 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 4:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 2 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 5:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 3 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 0xf:
    *(int *)(*(int *)((int)this + 0x220c) + 0x2f + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x37) = *(int *)(iVar1 + 0x27) + param_3;
    return;
  case 0x10:
    *(int *)(*(int *)((int)this + 0x220c) + 0x33 + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x3b) = *(int *)(iVar1 + 0x2b) + param_3;
    return;
  case 0x11:
    *(int *)(*(int *)((int)this + 0x220c) + 0x27 + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x37) = *(int *)(iVar1 + 0x2f) + param_3;
    return;
  case 0x12:
    *(int *)(*(int *)((int)this + 0x220c) + 0x2b + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x3b) = *(int *)(iVar1 + 0x33) + param_3;
  }
  return;
}


