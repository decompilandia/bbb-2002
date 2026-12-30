// ==== FUN_00434d80 @ 00434d80 size=193

undefined4 __thiscall
FUN_00434d80(void *this,int param_1,int param_2,undefined2 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined2 local_34;
  undefined2 uStack_32;
  int local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 local_24 [4];
  undefined2 *local_14;
  undefined4 uStack_4;
  
  local_30 = param_1;
  local_2c = param_1 * param_2 >> 3;
  puVar3 = local_24;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  local_24[1] = param_5;
  local_14 = &local_34;
  _local_34 = CONCAT22(param_3,1);
  local_28 = CONCAT22((short)param_2,(short)(param_2 >> 3));
  local_24[0] = 0x24;
  local_24[2] = param_4;
  iVar2 = (**(code **)(**(int **)((int)this + 4) + 0xc))
                    (*(int **)((int)this + 4),local_24,&param_3,0);
  if (iVar2 < 0) {
    uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x179,0xb3b8,
                         iVar2);
    return uVar1;
  }
  return uStack_4;
}


// ==== FUN_00434e50 @ 00434e50 size=1422

undefined4 __thiscall FUN_00434e50(void *this,int param_1,uint param_2,uint param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 unaff_EBX;
  int iVar6;
  int unaff_EDI;
  undefined4 *puVar7;
  int iVar8;
  longlong lVar9;
  int unaff_retaddr;
  LPCRITICAL_SECTION lpCriticalSection_00;
  int iStack_1c;
  uint uStack_14;
  int iStack_10;
  int iStack_c;
  undefined8 uStack_8;
  
  lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x4ec);
  EnterCriticalSection(lpCriticalSection);
  FUN_004357c0((int)this);
  uStack_8 = FUN_0042b660(DAT_0044ba00);
  iVar3 = FUN_00435570(this,param_1,param_2,param_3);
  if (iVar3 == -1) {
    LeaveCriticalSection(lpCriticalSection);
    return 0;
  }
  iVar6 = param_1 * 0x28;
  iStack_10 = iVar6;
  if (*(int *)(iVar6 + *(int *)((int)this + 0x10)) != 0) {
    FUN_004358d0(this,iVar3);
    puVar7 = (undefined4 *)(iVar6 + *(int *)((int)this + 0x10));
    if ((param_2 != *(byte *)(puVar7 + 2)) || (param_3 != *(byte *)((int)puVar7 + 9))) {
      *(undefined1 *)(puVar7 + 2) = (undefined1)param_2;
      *(undefined1 *)((int)puVar7 + 9) = (undefined1)param_3;
      iVar4 = *(int *)((int)this + param_2 * 4 + 0x1ac);
      iVar8 = *(int *)((int)this + param_3 * 4 + 0x1ac);
      if (iVar4 <= iVar8) {
        iVar4 = iVar8;
      }
      (**(code **)(*(int *)*puVar7 + 0x3c))((int *)*puVar7,iVar4);
      (**(code **)(*(int *)*puVar7 + 0x40))((int *)*puVar7,iVar8 - param_1);
    }
    lpCriticalSection_00 = *(LPCRITICAL_SECTION *)(iVar6 + *(int *)((int)this + 0x10));
    (*(code *)lpCriticalSection_00->DebugInfo[1].ContentionCount)(lpCriticalSection_00,0);
    puVar7 = (undefined4 *)(*(int *)((int)this + 0x10) + iVar6);
    piVar1 = (int *)*puVar7;
    iVar4 = (**(code **)(*piVar1 + 0x30))(piVar1,0,0,*(char *)((int)puVar7 + 0x27) != '\0');
    if (iVar4 == -0x7787ff6a) {
      FUN_00435c80((int)this);
      puVar7 = (undefined4 *)(iVar6 + *(int *)((int)this + 0x10));
      lVar9 = FUN_0042b660(DAT_0044ba00);
      lVar9 = lVar9 - CONCAT44(iStack_1c,lpCriticalSection);
      iVar6 = (int)((ulonglong)lVar9 >> 0x20);
      if ((*(int *)((int)puVar7 + 0x1a) <= iVar6) &&
         ((*(int *)((int)puVar7 + 0x1a) < iVar6 || (*(uint *)((int)puVar7 + 0x16) < (uint)lVar9))))
      {
        LeaveCriticalSection(lpCriticalSection_00);
        return 0;
      }
      iVar6 = (**(code **)(*(int *)*puVar7 + 0x30))
                        ((int *)*puVar7,0,0,*(char *)((int)puVar7 + 0x27) != '\0');
      if (iVar6 < 0) {
        LeaveCriticalSection(lpCriticalSection_00);
        return 0;
      }
    }
    else if (iVar4 != 0) {
      LeaveCriticalSection(lpCriticalSection_00);
      return 0;
    }
    iVar3 = iVar3 * 0x18;
    *(uint *)(iVar3 + 4 + *(int *)((int)this + 8)) = uStack_14;
    *(undefined4 *)(iVar3 + 8 + *(int *)((int)this + 8)) = 0xffffffff;
    iVar6 = *(int *)((int)this + 8);
    *(LPCRITICAL_SECTION *)(iVar3 + 0x10 + iVar6) = lpCriticalSection;
    *(int *)(iVar3 + 0x14 + iVar6) = iStack_1c;
    iVar6 = *(int *)((int)this + 0x348) + 1;
    *(int *)((int)this + 0x348) = iVar6;
    if (iVar6 == 0) {
      *(undefined4 *)((int)this + 0x348) = 1;
    }
    *(undefined4 *)(iVar3 + *(int *)((int)this + 8)) = *(undefined4 *)((int)this + 0x348);
LAB_004352c6:
    LeaveCriticalSection(lpCriticalSection_00);
    return *(undefined4 *)(iVar3 + *(int *)((int)this + 8));
  }
  iVar6 = *(int *)(iVar6 + *(int *)((int)this + 0x10) + 0x12);
  iStack_c = iVar6;
  if (iVar6 == -1) {
    if (*(int *)((int)this + 0x4d8) < 0x10) {
      iVar3 = *(int *)((int)this + 0x348) + 1;
      *(int *)((int)this + 0x348) = iVar3;
      if (iVar3 == 0) {
        *(undefined4 *)((int)this + 0x348) = 1;
      }
      uVar2 = *(undefined4 *)((int)this + 0x348);
      *(undefined4 *)((int)this + *(int *)((int)this + 0x4d0) * 0x18 + 0x350) = uVar2;
      *(int *)((int)this + (*(int *)((int)this + 0x4d0) + 0x24) * 0x18) = param_1;
      iVar3 = *(int *)((int)this + 0x4d0);
      *(undefined4 *)((int)this + iVar3 * 0x18 + 0x358) = (undefined4)uStack_8;
      *(undefined4 *)((int)this + iVar3 * 0x18 + 0x35c) = uStack_8._4_4_;
      *(undefined1 *)((int)this + *(int *)((int)this + 0x4d0) * 0x18 + 0x364) = (undefined1)param_2;
      *(undefined1 *)((int)this + *(int *)((int)this + 0x4d0) * 0x18 + 0x365) = (undefined1)param_3;
      uVar5 = *(int *)((int)this + 0x4d0) + 1U & 0x8000000f;
      if ((int)uVar5 < 0) {
        uVar5 = (uVar5 - 1 | 0xfffffff0) + 1;
      }
      *(uint *)((int)this + 0x4d0) = uVar5;
      *(int *)((int)this + 0x4d8) = *(int *)((int)this + 0x4d8) + 1;
      *(int *)((int)this + 100) = *(int *)((int)this + 100) + 1;
      LeaveCriticalSection(lpCriticalSection);
      SetEvent(*(HANDLE *)((int)this + 0x4e8));
      return uVar2;
    }
    LeaveCriticalSection(lpCriticalSection);
    return 0;
  }
  FUN_004358d0(this,iVar3);
  iVar3 = *(int *)((int)this + 0xc);
  iVar8 = 0;
  iVar4 = iVar6 * 100;
  iStack_1c = iVar4;
  if (0 < *(int *)(iVar3 + 0x50 + iVar4)) {
    while( true ) {
      (**(code **)(**(int **)(iStack_1c + iVar3) + 0x24))(*(int **)(iStack_1c + iVar3),&uStack_14);
      if ((uStack_14 & 1) == 0) break;
      iVar3 = *(int *)((int)this + 0xc);
      iVar8 = iVar8 + 1;
      iStack_1c = iStack_1c + 10;
      if (*(int *)(iVar3 + 0x50 + iVar4) <= iVar8) {
        LeaveCriticalSection(lpCriticalSection);
        return 0;
      }
    }
    if (iVar8 != -1) {
      iVar6 = (iVar8 + iVar6 * 10) * 10;
      puVar7 = (undefined4 *)(iVar6 + *(int *)((int)this + 0xc));
      if ((param_2 != *(byte *)(puVar7 + 2)) || (param_3 != *(byte *)((int)puVar7 + 9))) {
        *(undefined1 *)(puVar7 + 2) = (undefined1)param_2;
        *(undefined1 *)((int)puVar7 + 9) = (undefined1)param_3;
        iVar3 = *(int *)((int)this + param_2 * 4 + 0x1ac);
        iVar8 = *(int *)((int)this + param_3 * 4 + 0x1ac);
        if (iVar8 < iVar3) {
          iVar8 = iVar3;
        }
        (**(code **)(*(int *)*puVar7 + 0x3c))((int *)*puVar7,iVar8);
        (**(code **)(*(int *)*puVar7 + 0x40))((int *)*puVar7,param_1 - unaff_retaddr);
      }
      iVar3 = iStack_10;
      lpCriticalSection_00 = *(LPCRITICAL_SECTION *)(*(int *)((int)this + 0xc) + iVar6);
      (*(code *)lpCriticalSection_00->DebugInfo[1].ContentionCount)
                (lpCriticalSection_00,
                 *(int *)(*(int *)((int)this + 0xc) + 0x54 + iVar4) -
                 *(int *)(iStack_10 + 0xe + *(int *)((int)this + 0x10)));
      piVar1 = *(int **)(*(int *)((int)this + 0xc) + iVar6);
      iVar8 = (**(code **)(*piVar1 + 0x30))(piVar1,0,0,0);
      if (iVar8 == -0x7787ff6a) {
        FUN_00435c80((int)this);
        iVar3 = iVar3 + *(int *)((int)this + 0x10);
        lVar9 = FUN_0042b660(DAT_0044ba00);
        lVar9 = lVar9 - CONCAT44(iStack_1c,lpCriticalSection);
        iVar8 = (int)((ulonglong)lVar9 >> 0x20);
        if ((*(int *)(iVar3 + 0x1a) <= iVar8) &&
           ((*(int *)(iVar3 + 0x1a) < iVar8 || (*(uint *)(iVar3 + 0x16) < (uint)lVar9)))) {
          LeaveCriticalSection(lpCriticalSection_00);
          return 0;
        }
        piVar1 = *(int **)(*(int *)((int)this + 0xc) + iVar6);
        (**(code **)(*piVar1 + 0x34))
                  (piVar1,*(int *)(*(int *)((int)this + 0xc) + 0x54 + iVar4) - *(int *)(iVar3 + 0xe)
                  );
        piVar1 = *(int **)(*(int *)((int)this + 0xc) + iVar6);
        iVar3 = (**(code **)(*piVar1 + 0x30))(piVar1,0,0,0);
        if (iVar3 < 0) {
          LeaveCriticalSection(lpCriticalSection_00);
          return 0;
        }
      }
      else if (iVar8 != 0) {
        LeaveCriticalSection(lpCriticalSection_00);
        return 0;
      }
      iVar3 = unaff_EDI * 0x18;
      *(uint *)(iVar3 + 4 + *(int *)((int)this + 8)) = uStack_14;
      *(undefined4 *)(iVar3 + 8 + *(int *)((int)this + 8)) = unaff_EBX;
      iVar8 = *(int *)((int)this + 8);
      *(LPCRITICAL_SECTION *)(iVar3 + 0x10 + iVar8) = lpCriticalSection;
      *(int *)(iVar3 + 0x14 + iVar8) = iStack_1c;
      iVar8 = *(int *)((int)this + 0x348) + 1;
      *(int *)((int)this + 0x348) = iVar8;
      if (iVar8 == 0) {
        *(undefined4 *)((int)this + 0x348) = 1;
      }
      *(undefined4 *)(iVar3 + *(int *)((int)this + 8)) = *(undefined4 *)((int)this + 0x348);
      *(undefined4 *)(*(int *)((int)this + 0xc) + 4 + iVar6) =
           *(undefined4 *)(iVar3 + *(int *)((int)this + 8));
      iVar6 = *(int *)((int)this + 0xc);
      *(LPCRITICAL_SECTION *)(iVar4 + 0x5c + iVar6) = lpCriticalSection;
      *(int *)(iVar4 + 0x60 + iVar6) = iStack_1c;
      *(int *)((int)this + 0x60) = *(int *)((int)this + 0x60) + 1;
      goto LAB_004352c6;
    }
  }
  LeaveCriticalSection(lpCriticalSection);
  return 0;
}


// ==== FUN_004353e0 @ 004353e0 size=251

uint __thiscall FUN_004353e0(void *this,int param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  LPCRITICAL_SECTION unaff_EBX;
  int *piVar5;
  int *piVar6;
  int iStack_8;
  
  lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x4ec);
  EnterCriticalSection(lpCriticalSection);
  iStack_8 = 0;
  if (0 < *(int *)((int)this + 0x188)) {
    piVar5 = *(int **)((int)this + 8);
    do {
      if (*piVar5 == param_1) {
        iVar2 = piVar5[2];
        if (iVar2 == -1) {
          piVar5 = *(int **)(*(int *)((int)this + 0x10) + piVar5[1] * 0x28);
          (**(code **)(*piVar5 + 0x24))(piVar5,&param_1);
          LeaveCriticalSection(lpCriticalSection);
          return (uint)lpCriticalSection & 1;
        }
        iVar4 = 0;
        iVar1 = *(int *)((int)this + 0xc) + iVar2 * 100;
        iVar3 = *(int *)(iVar1 + 0x50);
        if (0 < iVar3) {
          piVar6 = (int *)(iVar1 + 4);
          do {
            if (*piVar6 == param_1) {
              piVar5 = *(int **)(*(int *)((int)this + 0xc) + (iVar4 + iVar2 * 10) * 10);
              (**(code **)(*piVar5 + 0x24))(piVar5,&param_1);
              LeaveCriticalSection(unaff_EBX);
              return (uint)lpCriticalSection & 1;
            }
            iVar4 = iVar4 + 1;
            piVar6 = (int *)((int)piVar6 + 10);
          } while (iVar4 < iVar3);
        }
      }
      iStack_8 = iStack_8 + 1;
      piVar5 = piVar5 + 6;
    } while (iStack_8 < *(int *)((int)this + 0x188));
  }
  LeaveCriticalSection(lpCriticalSection);
  return 0;
}


// ==== FUN_004354e0 @ 004354e0 size=129

void __thiscall FUN_004354e0(void *this,int param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  int iVar2;
  
  lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x4ec);
  EnterCriticalSection(lpCriticalSection);
  if (param_1 == 0) {
    iVar2 = 0;
    if (0 < *(int *)((int)this + 0x188)) {
      do {
        FUN_004358d0(this,iVar2);
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)((int)this + 0x188));
      LeaveCriticalSection(lpCriticalSection);
      return;
    }
  }
  else {
    iVar2 = 0;
    if (0 < *(int *)((int)this + 0x188)) {
      piVar1 = *(int **)((int)this + 8);
      while (*piVar1 != param_1) {
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 6;
        if (*(int *)((int)this + 0x188) <= iVar2) {
          LeaveCriticalSection(lpCriticalSection);
          return;
        }
      }
      FUN_004358d0(this,iVar2);
    }
  }
  LeaveCriticalSection(lpCriticalSection);
  return;
}


// ==== FUN_00435570 @ 00435570 size=590

int __thiscall FUN_00435570(void *this,int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  byte *pbVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  uint local_c;
  int local_4;
  
  local_1c = 0;
  local_10 = -1;
  local_c = 0x100;
  local_18 = 0;
  local_14 = 0;
  local_4 = -1;
  local_24 = 0;
  iVar7 = -1;
  if (0 < *(int *)((int)this + 0x188)) {
    iVar8 = *(int *)((int)this + 8);
    iVar9 = 0;
    local_20 = -0x18;
    do {
      iVar7 = *(int *)(iVar9 + 4 + iVar8);
      iVar2 = local_24;
      if (iVar7 != -1) {
        local_18 = local_18 + 1;
        iVar2 = *(int *)((int)this + 0x10) + iVar7 * 0x28;
        uVar5 = (uint)*(byte *)(iVar2 + 0x26);
        if (uVar5 < local_c) {
LAB_00435626:
          local_c = uVar5;
          local_10 = local_24;
          local_20 = iVar9;
        }
        else if (uVar5 == local_c) {
          iVar4 = *(int *)(iVar9 + 0x14 + iVar8);
          iVar3 = *(int *)(local_20 + 0x14 + iVar8);
          if ((iVar4 <= iVar3) &&
             ((uVar5 = local_c, iVar4 < iVar3 ||
              (*(uint *)(iVar9 + 0x10 + iVar8) < *(uint *)(local_20 + 0x10 + iVar8)))))
          goto LAB_00435626;
        }
        iVar3 = *(int *)((int)this + 0x10) + param_1 * 0x28;
        if (*(byte *)(iVar3 + 0x26) <= *(byte *)(iVar2 + 0x26)) {
          local_14 = local_14 + 1;
        }
        iVar3 = *(int *)(iVar3 + 0x22);
        if ((iVar3 != 0) && (iVar3 == *(int *)(iVar2 + 0x22))) {
          return -1;
        }
        iVar2 = local_4;
        if (iVar7 == param_1) {
          iVar8 = *(int *)((int)this + 8);
          local_1c = local_1c + 1;
          lVar10 = FUN_0042b660(DAT_0044ba00);
          lVar10 = lVar10 - CONCAT44(*(undefined4 *)(iVar9 + 0x14 + iVar8),
                                     *(undefined4 *)(iVar9 + 0x10 + iVar8));
          iVar7 = (int)((ulonglong)lVar10 >> 0x20);
          if ((iVar7 < *(int *)((int)this + 0x1a0)) ||
             ((iVar7 <= *(int *)((int)this + 0x1a0) && ((uint)lVar10 < *(uint *)((int)this + 0x19c))
              ))) {
            piVar1 = (int *)(*(int *)((int)this + 8) + local_24 * 0x18);
            iVar7 = piVar1[2];
            if (iVar7 != -1) {
              iVar9 = 0;
              iVar7 = *(int *)((int)this + 0xc) + iVar7 * 100;
              iVar8 = *(int *)(iVar7 + 0x50);
              if (iVar8 < 1) {
                return -1;
              }
              pbVar6 = (byte *)(iVar7 + 9);
              while ((*(int *)(pbVar6 + -5) != *piVar1 ||
                     (param_3 + param_2 <= (int)((uint)pbVar6[-1] + (uint)*pbVar6)))) {
                iVar9 = iVar9 + 1;
                pbVar6 = pbVar6 + 10;
                if (iVar8 <= iVar9) {
                  return -1;
                }
              }
              return local_24;
            }
            if (param_2 + param_3 <=
                (int)((uint)*(byte *)(*(int *)((int)this + 0x10) + param_1 * 0x28 + 9) +
                     (uint)*(byte *)(*(int *)((int)this + 0x10) + 8 + param_1 * 0x28))) {
              return -1;
            }
            return local_24;
          }
        }
      }
      local_4 = iVar2;
      local_24 = local_24 + 1;
      iVar9 = iVar9 + 0x18;
      iVar7 = local_4;
    } while (local_24 < *(int *)((int)this + 0x188));
  }
  if (*(int *)(*(int *)((int)this + 0x10) + 10 + param_1 * 0x28) <= local_1c) {
    return -1;
  }
  if (*(int *)((int)this + 0x184) <= local_18) {
    if (*(int *)((int)this + 0x184) <= local_14) {
      return -1;
    }
    if (iVar7 == -1) {
      iVar7 = local_10;
    }
  }
  return iVar7;
}


// ==== FUN_004357c0 @ 004357c0 size=268

void __fastcall FUN_004357c0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int local_14;
  int local_10;
  byte local_c [4];
  int *local_8;
  byte local_4 [4];
  
  local_10 = 0;
  if (0 < *(int *)(param_1 + 0x188)) {
    local_14 = 0;
    do {
      local_8 = (int *)(*(int *)(param_1 + 8) + local_14);
      if (local_8[1] != -1) {
        iVar5 = local_8[2];
        if (iVar5 == -1) {
          piVar4 = *(int **)(*(int *)(param_1 + 0x10) + local_8[1] * 0x28);
          (**(code **)(*piVar4 + 0x24))(piVar4,local_c);
          if ((local_c[0] & 1) == 0) {
            *(undefined4 *)(local_14 + 4 + *(int *)(param_1 + 8)) = 0xffffffff;
            *(undefined4 *)(local_14 + *(int *)(param_1 + 8)) = 0;
          }
        }
        else {
          iVar1 = *(int *)(param_1 + 0xc);
          iVar3 = 0;
          iVar2 = *(int *)(iVar1 + 0x50 + iVar5 * 100);
          if (0 < iVar2) {
            piVar4 = (int *)(iVar1 + iVar5 * 100 + 4);
            do {
              if (*piVar4 == *local_8) {
                iVar5 = (iVar3 + iVar5 * 10) * 10;
                piVar4 = *(int **)(iVar5 + iVar1);
                (**(code **)(*piVar4 + 0x24))(piVar4,local_4);
                if ((local_4[0] & 1) == 0) {
                  *(undefined4 *)(local_14 + 4 + *(int *)(param_1 + 8)) = 0xffffffff;
                  *(undefined4 *)(local_14 + 8 + *(int *)(param_1 + 8)) = 0xffffffff;
                  *(undefined4 *)(local_14 + *(int *)(param_1 + 8)) = 0;
                  *(undefined4 *)(iVar5 + 4 + *(int *)(param_1 + 0xc)) = 0;
                }
                break;
              }
              iVar3 = iVar3 + 1;
              piVar4 = (int *)((int)piVar4 + 10);
            } while (iVar3 < iVar2);
          }
        }
      }
      local_10 = local_10 + 1;
      local_14 = local_14 + 0x18;
    } while (local_10 < *(int *)(param_1 + 0x188));
  }
  return;
}


// ==== FUN_004358d0 @ 004358d0 size=200

void __thiscall FUN_004358d0(void *this,int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = param_1 * 0x18;
  iVar7 = *(int *)(*(int *)((int)this + 8) + 4 + iVar6);
  piVar1 = (int *)(*(int *)((int)this + 8) + iVar6);
  if (iVar7 != -1) {
    iVar2 = piVar1[2];
    if (iVar2 == -1) {
      piVar1 = *(int **)(*(int *)((int)this + 0x10) + iVar7 * 0x28);
      (**(code **)(*piVar1 + 0x48))(piVar1);
      *(undefined4 *)(*(int *)((int)this + 8) + 4 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + iVar6) = 0;
      return;
    }
    iVar4 = 0;
    iVar7 = *(int *)((int)this + 0xc) + iVar2 * 100;
    iVar3 = *(int *)(iVar7 + 0x50);
    if (0 < iVar3) {
      piVar5 = (int *)(iVar7 + 4);
      while (*piVar5 != *piVar1) {
        iVar4 = iVar4 + 1;
        piVar5 = (int *)((int)piVar5 + 10);
        if (iVar3 <= iVar4) {
          return;
        }
      }
      iVar7 = (iVar4 + iVar2 * 10) * 10;
      piVar1 = *(int **)(iVar7 + *(int *)((int)this + 0xc));
      (**(code **)(*piVar1 + 0x48))(piVar1);
      *(undefined4 *)(*(int *)((int)this + 8) + 4 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + 8 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + iVar6) = 0;
      *(undefined4 *)(*(int *)((int)this + 0xc) + 4 + iVar7) = 0;
    }
  }
  return;
}


// ==== FUN_004359a0 @ 004359a0 size=453

int __thiscall FUN_004359a0(void *this,int param_1,int param_2,ushort param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  undefined4 *puVar6;
  undefined4 local_44;
  int local_40;
  int local_3c;
  ushort local_38;
  undefined2 uStack_36;
  undefined4 local_24 [4];
  undefined4 *local_14;
  undefined4 uStack_4;
  
  iVar4 = 0;
  piVar2 = (int *)((int)this + 0x14);
  do {
    if (*piVar2 == 0) break;
    iVar4 = iVar4 + 1;
    piVar2 = piVar2 + 2;
  } while (iVar4 < 8);
  if (iVar4 == 8) {
    return 0;
  }
  uVar5 = (short)(param_2 >> 3) * param_3;
  local_3c = (uint)uVar5 * param_1;
  local_40 = param_1;
  _local_38 = CONCAT22((short)param_2,uVar5);
  puVar6 = local_24;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)this + iVar4 * 8 + 0x14);
  local_44 = CONCAT22(param_3 & 0xff,1);
  local_24[0] = 0x24;
  local_24[1] = 0x101c8;
  local_24[2] = param_4;
  local_14 = &local_44;
  iVar3 = (**(code **)(**(int **)((int)this + 4) + 0xc))(*(int **)((int)this + 4),local_24,puVar6,0)
  ;
  if (iVar3 < 0) {
    iVar4 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x316,0xb3be,
                         iVar3);
    return iVar4;
  }
  if (param_1 != 0) {
    puVar1 = (undefined4 *)((int)this + iVar4 * 8 + 0x18);
    iVar3 = (*(code *)**(undefined4 **)*puVar6)((undefined4 *)*puVar6,&DAT_004426a8,puVar1);
    if (iVar3 < 0) {
      (**(code **)(*(int *)*puVar6 + 8))((int *)*puVar6);
      *puVar6 = 0;
      iVar4 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x321,0xb3bf,
                           iVar3);
      return iVar4;
    }
    local_44 = uStack_4;
    iVar3 = (**(code **)(*(int *)*puVar1 + 0xc))((int *)*puVar1,2,&stack0xffffffb0);
    if (iVar3 < 0) {
      (**(code **)(*(int *)*puVar1 + 8))((int *)*puVar1);
      (**(code **)(*(int *)*puVar6 + 8))((int *)*puVar6);
      *puVar1 = 0;
      *puVar6 = 0;
      iVar4 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x330,0xb3c0,
                           iVar3);
      return iVar4;
    }
  }
  return iVar4 + 1;
}


// ==== FUN_00435b70 @ 00435b70 size=74

void __thiscall FUN_00435b70(void *this,int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x48))(piVar1);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 0x34))(piVar1,0);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0x10);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
    }
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  *(undefined4 *)((int)this + param_1 * 8 + 0x10) = 0;
  *(undefined4 *)((int)this + param_1 * 8 + 0xc) = 0;
  return;
}


// ==== FUN_00435bc0 @ 00435bc0 size=189

undefined4 __thiscall
FUN_00435bc0(void *this,int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EDI;
  undefined4 uVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
  uVar3 = param_6;
  uVar4 = param_7;
  iVar2 = (**(code **)(*piVar1 + 0x2c))(piVar1,param_2,param_3,param_4,param_5,param_6,param_7,0);
  if (iVar2 == -0x7787ff6a) {
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 0x50))(piVar1);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    iVar2 = (**(code **)(*piVar1 + 0x2c))(piVar1,uVar3,uVar4,uVar5,unaff_EDI,param_6,param_7,0);
    if (iVar2 < 0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x35c,0xb3c1,
                           iVar2);
      return uVar3;
    }
  }
  else if (iVar2 != 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x363,0xb3c1,
                         iVar2);
    return uVar3;
  }
  return 1;
}


// ==== FUN_00435c80 @ 00435c80 size=539

void __fastcall FUN_00435c80(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  uint uVar3;
  FILE *pFVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcStack_18;
  byte local_14 [4];
  undefined4 uStack_10;
  FILE *local_c;
  int iStack_8;
  int local_4;
  
  local_c = (FILE *)FUN_00438ff5(param_1 + 0x80,&DAT_00444578);
  if (local_c != (FILE *)0x0) {
    iVar6 = 0;
    if (0 < *(int *)(param_1 + 400)) {
      iVar8 = 0;
      do {
        piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
        if ((piVar2 != (int *)0x0) &&
           ((**(code **)(*piVar2 + 0x24))(piVar2,local_14), (local_14[0] & 2) != 0)) {
          piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
          (**(code **)(*piVar2 + 0x50))(piVar2);
          piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
          iVar5 = (**(code **)(*piVar2 + 0x2c))
                            (piVar2,0,*(undefined4 *)(*(int *)(param_1 + 0x10) + iVar8 + 0xe),
                             &stack0xffffffe4,local_14,0,0,2);
          pFVar4 = local_c;
          if (-1 < iVar5) {
            FUN_00438925((int *)local_c,*(int *)(*(int *)(param_1 + 0x10) + 0x1e + iVar8),0);
            FUN_00438791(pcStack_18,*(uint *)(*(int *)(param_1 + 0x10) + 0xe + iVar8),1,
                         (int *)pFVar4);
            piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
            (**(code **)(*piVar2 + 0x4c))(piVar2,pcStack_18,uStack_10,0,0);
          }
        }
        iVar6 = iVar6 + 1;
        iVar8 = iVar8 + 0x28;
      } while (iVar6 < *(int *)(param_1 + 400));
    }
    iVar6 = 0;
    local_4 = 0;
    if (0 < *(int *)(param_1 + 0x18c)) {
      do {
        iVar8 = *(int *)(param_1 + 0xc);
        iVar7 = 0;
        iStack_8 = 0;
        iVar5 = iVar6;
        if (0 < *(int *)(iVar6 + 0x50 + iVar8)) {
          do {
            (**(code **)(**(int **)(iVar8 + iVar5) + 0x24))(*(int **)(iVar8 + iVar5),local_14);
            if ((local_14[0] & 2) != 0) {
              piVar2 = *(int **)(*(int *)(param_1 + 0xc) + iVar5);
              (**(code **)(*piVar2 + 0x50))(piVar2);
              iStack_8 = 1;
            }
            iVar8 = *(int *)(param_1 + 0xc);
            iVar7 = iVar7 + 1;
            iVar5 = iVar5 + 10;
          } while (iVar7 < *(int *)(iVar6 + 0x50 + iVar8));
          if (((iStack_8 != 0) &&
              (puVar1 = (undefined4 *)(iVar6 + *(int *)(param_1 + 0xc)),
              *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) != -1)) &&
             (piVar2 = (int *)*puVar1,
             iVar8 = (**(code **)(*piVar2 + 0x2c))
                               (piVar2,0,puVar1[0x15],&pcStack_18,&uStack_10,0,0,2),
             pFVar4 = local_c, -1 < iVar8)) {
            FUN_00438925((int *)local_c,
                         *(int *)(*(int *)(param_1 + 0x10) + 0x1e +
                                 *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) * 0x28),0);
            uVar3 = *(uint *)(*(int *)(param_1 + 0x10) + 0xe +
                             *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) * 0x28);
            FUN_00438791(pcStack_18 + (*(int *)(iVar6 + *(int *)(param_1 + 0xc) + 0x54) - uVar3),
                         uVar3,1,(int *)pFVar4);
            piVar2 = *(int **)(iVar6 + *(int *)(param_1 + 0xc));
            (**(code **)(*piVar2 + 0x4c))(piVar2,pcStack_18,uStack_10,0,0);
          }
        }
        local_4 = local_4 + 1;
        iVar6 = iVar6 + 100;
      } while (local_4 < *(int *)(param_1 + 0x18c));
    }
    FUN_004388a8(local_c);
  }
  return;
}


// ==== FUN_00435ea0 @ 00435ea0 size=1823

void __fastcall FUN_00435ea0(void *param_1)

{
  uint *puVar1;
  byte bVar2;
  int *piVar3;
  float fVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  bool bVar15;
  longlong lVar16;
  undefined8 uVar17;
  int iStack_4c;
  int iStack_48;
  int iStack_40;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int *piStack_28;
  undefined4 uStack_24;
  byte abStack_20 [4];
  int iStack_1c;
  uint uStack_18;
  int iStack_14;
  undefined8 uStack_10;
  longlong lStack_8;
  
  iVar12 = *(int *)((int)param_1 + 0x4e0);
  do {
    if (iVar12 != 0) {
      return;
    }
    iVar12 = *(int *)((int)param_1 + 0x4d8);
    while (iVar12 == 0) {
      WaitForSingleObject(*(HANDLE *)((int)param_1 + 0x4e8),0xffffffff);
      if (*(int *)((int)param_1 + 0x4e0) != 0) {
        return;
      }
      iVar12 = *(int *)((int)param_1 + 0x4d8);
    }
    EnterCriticalSection((LPCRITICAL_SECTION)((int)param_1 + 0x4ec));
    iVar8 = *(int *)((int)param_1 + (*(int *)((int)param_1 + 0x4d4) + 0x24) * 0x18);
    uStack_18 = *(uint *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x358);
    iStack_14 = *(int *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x35c);
    iStack_1c = *(int *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x350);
    iVar10 = iVar8 * 0x28;
    iVar12 = *(int *)((int)param_1 + 0x10) + iVar10;
    lVar16 = FUN_0042b660(DAT_0044ba00);
    lVar16 = lVar16 - CONCAT44(iStack_14,uStack_18);
    iVar7 = (int)((ulonglong)lVar16 >> 0x20);
    if ((iVar7 < *(int *)(iVar12 + 0x1a)) ||
       ((iVar7 <= *(int *)(iVar12 + 0x1a) && ((uint)lVar16 <= *(uint *)(iVar12 + 0x16))))) {
      iStack_4c = *(int *)(iVar12 + 0x12);
      if (iStack_4c == -1) {
        uStack_10 = FUN_0042b660(DAT_0044ba00);
        uStack_10 = uStack_10 + 1;
        bVar2 = *(byte *)(*(int *)((int)param_1 + 0x10) + 0x26 + iVar10);
        iStack_48 = 0;
        iStack_34 = -1;
        iStack_40 = -1;
        if (*(int *)((int)param_1 + 0x18c) < 1) {
LAB_004360d2:
          iStack_4c = iStack_34;
          if (iStack_34 == -1) goto LAB_00436529;
        }
        else {
          iStack_2c = *(int *)(*(int *)((int)param_1 + 0x10) + 0xe + iVar10);
          do {
            piStack_28 = (int *)(*(int *)((int)param_1 + 0xc) + iStack_48 * 100);
            lVar16 = uStack_10;
            if ((iStack_2c <= piStack_28[0x15]) &&
               (*(int *)(*(int *)((int)param_1 + 0x10) + 10 + iVar10) <= piStack_28[0x14])) {
              iVar12 = piStack_28[0x16];
              if (iVar12 == -1) {
                bVar5 = 0;
              }
              else {
                bVar5 = *(byte *)(*(int *)((int)param_1 + 0x10) + 0x26 + iVar12 * 0x28);
              }
              if (bVar5 < bVar2) {
                iStack_34 = iStack_48;
                bVar2 = bVar5;
              }
              bVar15 = false;
              if (iVar12 != -1) {
                iVar7 = 0;
                if (0 < *(int *)((int)param_1 + 0x188)) {
                  iVar11 = 0;
                  do {
                    if (bVar15) goto LAB_004360b0;
                    bVar15 = *(int *)(*(int *)((int)param_1 + 8) + 4 + iVar11) == iVar12;
                    iVar7 = iVar7 + 1;
                    iVar11 = iVar11 + 0x18;
                  } while (iVar7 < *(int *)((int)param_1 + 0x188));
                  if (bVar15) goto LAB_004360b0;
                }
              }
              if (iStack_40 == -1) {
                iStack_40 = piStack_28[0x15];
              }
              if (piStack_28[0x15] == iStack_40) {
                if ((piStack_28[0x18] <= uStack_10._4_4_) &&
                   ((piStack_28[0x18] < uStack_10._4_4_ ||
                    ((uint)piStack_28[0x17] < (uint)uStack_10)))) {
                  iStack_4c = iStack_48;
                  lVar16 = *(longlong *)(piStack_28 + 0x17);
                }
              }
              else {
                iStack_48 = *(int *)((int)param_1 + 0x18c);
              }
            }
LAB_004360b0:
            uStack_10 = lVar16;
            iStack_48 = iStack_48 + 1;
          } while (iStack_48 < *(int *)((int)param_1 + 0x18c));
          if (iStack_4c == -1) goto LAB_004360d2;
        }
        iVar12 = iStack_4c * 100;
        if (*(int *)(iVar12 + 0x58 + *(int *)((int)param_1 + 0xc)) != -1) {
          iVar7 = 0;
          if (0 < *(int *)((int)param_1 + 0x188)) {
            iStack_40 = 0;
            do {
              if (*(int *)(*(int *)((int)param_1 + 8) + 4 + iStack_40) ==
                  *(int *)(iVar12 + 0x58 + *(int *)((int)param_1 + 0xc))) {
                FUN_004358d0(param_1,iVar7);
              }
              iVar7 = iVar7 + 1;
              iStack_40 = iStack_40 + 0x18;
            } while (iVar7 < *(int *)((int)param_1 + 0x188));
          }
          *(undefined4 *)
           (*(int *)((int)param_1 + 0x10) + 0x12 +
           *(int *)(iVar12 + 0x58 + *(int *)((int)param_1 + 0xc)) * 0x28) = 0xffffffff;
        }
        *(undefined4 *)(iVar12 + 0x58 + *(int *)((int)param_1 + 0xc)) = 0xffffffff;
        iVar7 = *(int *)((int)param_1 + 0xc);
        *(undefined4 *)(iVar12 + 0x5c + iVar7) = 0xffffffff;
        *(undefined4 *)(iVar12 + 0x60 + iVar7) = 0xffffffff;
        iVar11 = 8;
        iVar7 = (iStack_48 + iStack_4c * 10) * 10;
        do {
          iVar11 = iVar11 + -1;
          *(undefined4 *)(iVar7 + 4 + *(int *)((int)param_1 + 0xc)) = 0;
          *(undefined1 *)(iVar7 + 8 + *(int *)((int)param_1 + 0xc)) = 100;
          *(undefined1 *)(iVar7 + 9 + *(int *)((int)param_1 + 0xc)) = 100;
        } while (iVar11 != 0);
        puVar14 = (undefined4 *)(iVar12 + *(int *)((int)param_1 + 0xc));
        piVar3 = (int *)*puVar14;
        iVar7 = (**(code **)(*piVar3 + 0x2c))(piVar3,0,puVar14[0x15],&iStack_30,&uStack_24,0,0,2);
        if (-1 < iVar7) {
          LeaveCriticalSection((LPCRITICAL_SECTION)((int)param_1 + 0x4ec));
          FUN_00438925(*(int **)((int)param_1 + 0x1a8),
                       *(int *)(*(int *)((int)param_1 + 0x10) + 0x1e + iVar10),0);
          uVar6 = *(uint *)(*(int *)((int)param_1 + 0x10) + 0xe + iVar10);
          FUN_00438791((char *)((*(int *)(iVar12 + 0x54 + *(int *)((int)param_1 + 0xc)) - uVar6) +
                               iStack_30),uVar6,1,*(int **)((int)param_1 + 0x1a8));
          EnterCriticalSection((LPCRITICAL_SECTION)((int)param_1 + 0x4ec));
          piVar3 = *(int **)(iVar12 + *(int *)((int)param_1 + 0xc));
          iVar7 = (**(code **)(*piVar3 + 0x4c))(piVar3,iStack_30,uStack_24,0,0);
          if (-1 < iVar7) {
            *(int *)(iVar12 + 0x58 + *(int *)((int)param_1 + 0xc)) = iVar8;
            lVar16 = FUN_0042b660(DAT_0044ba00);
            iVar7 = *(int *)((int)param_1 + 0xc);
            *(int *)(iVar12 + 0x5c + iVar7) = (int)lVar16;
            *(int *)(iVar12 + 0x60 + iVar7) = (int)((ulonglong)lVar16 >> 0x20);
            *(int *)(*(int *)((int)param_1 + 0x10) + 0x12 + iVar10) = iStack_4c;
            goto LAB_00436263;
          }
        }
      }
      else {
LAB_00436263:
        lVar16 = FUN_0042b660(DAT_0044ba00);
        lVar16 = lVar16 - CONCAT44(iStack_14,uStack_18);
        iVar12 = (int)((ulonglong)lVar16 >> 0x20);
        puVar1 = (uint *)(*(int *)((int)param_1 + 0x10) + 0x16 + iVar10);
        uVar6 = puVar1[1];
        if ((iVar12 < (int)uVar6) || ((iVar12 <= (int)uVar6 && ((uint)lVar16 <= *puVar1)))) {
          iVar12 = FUN_00435570(param_1,iVar8,
                                (uint)*(byte *)((int)param_1 +
                                               *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x364),
                                (uint)*(byte *)((int)param_1 +
                                               *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x365));
          if (iVar12 != -1) {
            iVar13 = 0;
            iVar7 = *(int *)((int)param_1 + 0xc);
            iVar9 = iStack_4c * 100;
            iVar11 = iVar9;
            if (0 < *(int *)(iVar9 + 0x50 + iVar7)) {
              do {
                (**(code **)(**(int **)(iVar7 + iVar11) + 0x24))
                          (*(int **)(iVar7 + iVar11),abStack_20);
                if ((abStack_20[0] & 1) == 0) {
                  if (iVar13 == -1) break;
                  FUN_004358d0(param_1,iVar12);
                  bVar2 = *(byte *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x365);
                  bVar5 = *(byte *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x364);
                  iVar7 = (iVar13 + iStack_4c * 10) * 10;
                  puVar14 = (undefined4 *)(iVar7 + *(int *)((int)param_1 + 0xc));
                  if (((uint)bVar5 != (uint)*(byte *)(puVar14 + 2)) ||
                     ((uint)bVar2 != (uint)*(byte *)((int)puVar14 + 9))) {
                    *(byte *)(puVar14 + 2) = bVar5;
                    *(byte *)((int)puVar14 + 9) = bVar2;
                    iStack_2c = *(int *)((int)param_1 + (uint)bVar5 * 4 + 0x1ac);
                    piStack_28 = *(int **)((int)param_1 + (uint)bVar2 * 4 + 0x1ac);
                    iVar11 = (int)piStack_28;
                    if ((int)piStack_28 < iStack_2c) {
                      iVar11 = iStack_2c;
                    }
                    (**(code **)(*(int *)*puVar14 + 0x3c))((int *)*puVar14,iVar11);
                    (**(code **)(*(int *)*puVar14 + 0x40))((int *)*puVar14);
                  }
                  piStack_28 = *(int **)(*(int *)((int)param_1 + 0xc) + iVar7);
                  (**(code **)(*piStack_28 + 0x34))
                            (piStack_28,
                             *(int *)(iVar9 + 0x54 + *(int *)((int)param_1 + 0xc)) -
                             *(int *)(iVar10 + 0xe + *(int *)((int)param_1 + 0x10)));
                  piVar3 = *(int **)(*(int *)((int)param_1 + 0xc) + iVar7);
                  iVar11 = (**(code **)(*piVar3 + 0x30))(piVar3,0);
                  if (iVar11 == -0x7787ff6a) {
                    FUN_00435c80((int)param_1);
                    iVar10 = iVar10 + *(int *)((int)param_1 + 0x10);
                    lVar16 = FUN_0042b660(DAT_0044ba00);
                    lVar16 = lVar16 - CONCAT44(iStack_14,uStack_18);
                    iVar11 = (int)((ulonglong)lVar16 >> 0x20);
                    if ((*(int *)(iVar10 + 0x1a) <= iVar11) &&
                       ((*(int *)(iVar10 + 0x1a) < iVar11 ||
                        (*(uint *)(iVar10 + 0x16) < (uint)lVar16)))) {
                      *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
                      break;
                    }
                    piVar3 = *(int **)(*(int *)((int)param_1 + 0xc) + iVar7);
                    (**(code **)(*piVar3 + 0x34))
                              (piVar3,*(int *)(iVar9 + 0x54 + *(int *)((int)param_1 + 0xc)) -
                                      *(int *)(iVar10 + 0xe));
                    piVar3 = *(int **)(*(int *)((int)param_1 + 0xc) + iVar7);
                    iVar10 = (**(code **)(*piVar3 + 0x30))(piVar3,0);
                    if (iVar10 < 0) break;
                  }
                  else if (iVar11 != 0) break;
                  iVar12 = iVar12 * 0x18;
                  *(int *)(*(int *)((int)param_1 + 8) + 4 + iVar12) = iVar8;
                  *(int *)(*(int *)((int)param_1 + 8) + 8 + iVar12) = iStack_4c;
                  lVar16 = FUN_0042b660(DAT_0044ba00);
                  iVar8 = *(int *)((int)param_1 + 8);
                  *(int *)(iVar8 + 0x10 + iVar12) = (int)lVar16;
                  *(int *)(iVar8 + 0x14 + iVar12) = (int)((ulonglong)lVar16 >> 0x20);
                  *(int *)(*(int *)((int)param_1 + 8) + iVar12) = iStack_1c;
                  *(int *)(*(int *)((int)param_1 + 0xc) + 4 + iVar7) = iStack_1c;
                  iVar8 = *(int *)((int)param_1 + 8);
                  iVar7 = *(int *)((int)param_1 + 0xc);
                  *(undefined4 *)(iVar9 + 0x5c + iVar7) = *(undefined4 *)(iVar8 + 0x10 + iVar12);
                  *(undefined4 *)(iVar9 + 0x60 + iVar7) = *(undefined4 *)(iVar8 + 0x14 + iVar12);
                  iStack_1c = *(int *)((int)param_1 + 0x70) + 1;
                  *(int *)((int)param_1 + 0x70) = iStack_1c;
                  uVar6 = *(uint *)(*(int *)((int)param_1 + 8) + 0x10 + iVar12);
                  fVar4 = (float)iStack_1c;
                  lStack_8 = __alldiv(uVar6 - uStack_18,
                                      (*(int *)(*(int *)((int)param_1 + 8) + 0x14 + iVar12) -
                                      iStack_14) - (uint)(uVar6 < uStack_18),10000,0);
                  *(float *)((int)param_1 + 0x78) =
                       (fVar4 * *(float *)((int)param_1 + 0x78) + (float)lStack_8) / fVar4;
                  break;
                }
                iVar7 = *(int *)((int)param_1 + 0xc);
                iVar13 = iVar13 + 1;
                iVar11 = iVar11 + 10;
              } while (iVar13 < *(int *)(iVar9 + 0x50 + iVar7));
            }
          }
        }
        else {
          *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
        }
      }
    }
    else {
      *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
    }
LAB_00436529:
    lVar16 = FUN_0042b660(DAT_0044ba00);
    iVar12 = iStack_14;
    lVar16 = lVar16 - CONCAT44(iStack_14,uStack_18);
    iVar8 = (int)((ulonglong)lVar16 >> 0x20);
    if ((*(int *)((int)param_1 + 0x6c) <= iVar8) &&
       ((*(int *)((int)param_1 + 0x6c) < iVar8 || (*(uint *)((int)param_1 + 0x68) < (uint)lVar16))))
    {
      lVar16 = FUN_0042b660(DAT_0044ba00);
      lVar16 = lVar16 - CONCAT44(iVar12,uStack_18);
      uVar17 = __alldiv((uint)lVar16,(uint)((ulonglong)lVar16 >> 0x20),10000,0);
      *(undefined8 *)((int)param_1 + 0x68) = uVar17;
    }
    uVar6 = *(int *)((int)param_1 + 0x4d4) + 1U & 0x8000000f;
    if ((int)uVar6 < 0) {
      uVar6 = (uVar6 - 1 | 0xfffffff0) + 1;
    }
    *(uint *)((int)param_1 + 0x4d4) = uVar6;
    *(int *)((int)param_1 + 0x4d8) = *(int *)((int)param_1 + 0x4d8) + -1;
    LeaveCriticalSection((LPCRITICAL_SECTION)((int)param_1 + 0x4ec));
    iVar12 = *(int *)((int)param_1 + 0x4e0);
  } while( true );
}


// ==== FUN_004365c0 @ 004365c0 size=24

void __cdecl FUN_004365c0(void *param_1)

{
  FUN_00435ea0(param_1);
  *(undefined4 *)((int)param_1 + 0x4e4) = 0;
  return;
}


// ==== FUN_004365e0 @ 004365e0 size=135

undefined4 * __fastcall FUN_004365e0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x100] = 0;
  param_1[0x101] = 0;
  param_1[0x102] = 0;
  param_1[0x103] = 0;
  param_1[0x104] = 0;
  param_1[0x105] = 0;
  param_1[0x106] = 0;
  param_1[0x107] = 0;
  param_1[0x108] = 0;
  param_1[0x109] = 0;
  param_1[0x10a] = 0;
  param_1[0x10b] = 0;
  param_1[0x10c] = 0;
  param_1[0x10d] = 0;
  param_1[0x10e] = 0;
  param_1[0x10f] = 0;
  param_1[0x110] = 0;
  param_1[0x111] = 0;
  param_1[0x112] = 0;
  param_1[0x114] = 0;
  param_1[0x113] = 0x16;
  return param_1;
}


// ==== FUN_00436670 @ 00436670 size=123

undefined4 __thiscall FUN_00436670(void *this,int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  FUN_004366f0((undefined4 *)this);
  *(int *)((int)this + 0x434) = param_1;
  *(undefined4 *)((int)this + 0x430) = param_2;
  uVar1 = FUN_0042d9f0(DAT_0044b9fc,param_1,1);
  *(undefined4 *)((int)this + 0x43c) = uVar1;
  *(undefined4 *)((int)this + 0x438) = uVar1;
  *(undefined4 *)((int)this + 0x440) = uVar1;
  iVar2 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),1);
  *(int *)((int)this + 0x408) = iVar2 + -1;
  iVar2 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),2);
  *(int *)((int)this + 0x40c) = iVar2 + -1;
  return 1;
}


// ==== FUN_004366f0 @ 004366f0 size=123

void __fastcall FUN_004366f0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x100] = 0;
  param_1[0x101] = 0;
  param_1[0x102] = 0;
  param_1[0x103] = 0;
  param_1[0x104] = 0;
  param_1[0x105] = 0;
  param_1[0x106] = 0;
  param_1[0x107] = 0;
  param_1[0x108] = 0;
  param_1[0x109] = 0;
  param_1[0x10a] = 0;
  param_1[0x10b] = 0;
  param_1[0x10c] = 0;
  param_1[0x10d] = 0;
  param_1[0x10e] = 0;
  param_1[0x10f] = 0;
  param_1[0x110] = 0;
  param_1[0x111] = 0;
  param_1[0x112] = 0;
  param_1[0x114] = 0;
  return;
}


// ==== FUN_00436770 @ 00436770 size=471

bool __thiscall FUN_00436770(void *this,int param_1,int param_2,int param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  if (param_3 != 0) {
    uVar1 = FUN_00436950(param_3);
    *(uint *)((int)this + 0x450) = *(uint *)((int)this + 0x450) | uVar1;
  }
  if (((*(int *)((int)this + 0x450) == 0) && (param_1 == *(int *)((int)this + 0x444))) &&
     (param_2 == *(int *)((int)this + 0x448))) {
    *(int *)((int)this + 0x444) = param_1;
    *(int *)((int)this + 0x448) = param_2;
    return false;
  }
                    /* WARNING: Load size is inaccurate */
  local_4 = 0;
  local_10 = 0;
  local_c = 0;
  local_8 = 0;
  if (*this != '\0') {
    local_8 = (*(int *)((int)this + 0x428) - *(int *)((int)this + 0x420)) + 6;
    iVar2 = (*(int *)((int)this + 0x42c) - *(int *)((int)this + 0x424)) + 6;
    local_10 = param_1 - local_8 / 2;
    local_8 = local_10 + local_8;
    local_c = *(int *)((int)this + 0x44c) + param_2;
    local_4 = local_c + iVar2;
    FUN_00436d10(this,&local_10);
    if (local_c < *(int *)((int)this + 0x44c) + param_2) {
      local_c = (param_2 - iVar2) + -3;
      local_4 = local_c + iVar2;
      FUN_00436d10(this,&local_10);
    }
  }
  if (param_4 != (int *)0x0) {
    if (*(int *)((int)this + 0x410) == *(int *)((int)this + 0x418)) {
      if (local_10 == local_8) {
        *param_4 = 0;
        param_4[1] = 0;
        param_4[2] = 0;
        param_4[3] = 0;
      }
      else {
        *param_4 = local_10;
        param_4[1] = local_c;
        param_4[2] = local_8;
        param_4[3] = local_4;
      }
    }
    else if (local_10 == local_8) {
      *param_4 = *(int *)((int)this + 0x410);
      param_4[1] = *(int *)((int)this + 0x414);
      param_4[2] = *(int *)((int)this + 0x418);
      param_4[3] = *(int *)((int)this + 0x41c);
    }
    else {
      FUN_00436da0((int *)((int)this + 0x410),&local_10,param_4);
    }
  }
  *(undefined4 *)((int)this + 0x450) = 0;
  *(int *)((int)this + 0x448) = param_2;
  *(int *)((int)this + 0x410) = local_10;
  *(int *)((int)this + 0x414) = local_c;
  *(int *)((int)this + 0x418) = local_8;
  *(int *)((int)this + 0x41c) = local_4;
  *(int *)((int)this + 0x444) = param_1;
  return *param_4 != param_4[2];
}


// ==== FUN_00436950 @ 00436950 size=284

undefined4 __thiscall FUN_00436950(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  byte *pbVar6;
  byte *pbVar7;
  bool bVar8;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  float local_4;
  
  pbVar2 = param_2;
  pbVar6 = param_1;
  do {
    bVar1 = *param_2;
    bVar8 = bVar1 < *pbVar6;
    if (bVar1 != *pbVar6) {
LAB_00436989:
      iVar3 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
      goto LAB_0043698e;
    }
    if (bVar1 == 0) break;
    bVar1 = param_2[1];
    bVar8 = bVar1 < pbVar6[1];
    if (bVar1 != pbVar6[1]) goto LAB_00436989;
    param_2 = param_2 + 2;
    pbVar6 = pbVar6 + 2;
  } while (bVar1 != 0);
  iVar3 = 0;
LAB_0043698e:
  if (iVar3 == 0) {
    return 0;
  }
  uVar4 = 0xffffffff;
  param_2 = (byte *)0x447a0000;
  pbVar6 = pbVar2;
  do {
    pbVar7 = pbVar6;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pbVar7 = pbVar6 + 1;
    bVar1 = *pbVar6;
    pbVar6 = pbVar7;
  } while (bVar1 != 0);
  uVar4 = ~uVar4;
  pbVar6 = pbVar7 + -uVar4;
  pbVar7 = param_1;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pbVar7 = *(undefined4 *)pbVar6;
    pbVar6 = pbVar6 + 4;
    pbVar7 = pbVar7 + 4;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pbVar7 = *pbVar6;
    pbVar6 = pbVar6 + 1;
    pbVar7 = pbVar7 + 1;
  }
  pbVar6 = param_1 + 0x420;
  pbVar6[0] = 0;
  pbVar6[1] = 0;
  pbVar6[2] = 0;
  pbVar6[3] = 0;
  param_1[0x424] = 0;
  param_1[0x425] = 0;
  param_1[0x426] = 0;
  param_1[0x427] = 0;
  param_1[0x428] = 0;
  param_1[0x429] = 0;
  param_1[0x42a] = 0;
  param_1[0x42b] = 0;
  param_1[0x42c] = 0;
  param_1[0x42d] = 0;
  param_1[0x42e] = 0;
  param_1[0x42f] = 0;
  iVar3 = *(int *)(param_1 + 0x438);
  param_1[0x450] = 1;
  param_1[0x451] = 0;
  param_1[0x452] = 0;
  param_1[0x453] = 0;
  if (iVar3 <= *(int *)(param_1 + 0x43c)) {
    do {
      FUN_0042ca40(DAT_00448fb0,*(int *)(param_1 + 0x430),(int *)pbVar2,iVar3);
      FUN_0042cf40(DAT_00448fb0,&local_18);
      if (local_4 < (float)param_2) {
        *(int *)(param_1 + 0x440) = iVar3;
        *(undefined4 *)pbVar6 = local_18;
        *(undefined4 *)(param_1 + 0x424) = local_14;
        *(undefined4 *)(param_1 + 0x428) = local_10;
        *(undefined4 *)(param_1 + 0x42c) = local_c;
        param_2 = (byte *)local_4;
      }
      iVar3 = iVar3 + 2;
    } while (iVar3 <= *(int *)(param_1 + 0x43c));
  }
  return 1;
}


// ==== FUN_00436a70 @ 00436a70 size=219

void __thiscall FUN_00436a70(void *this,uint param_1,uint param_2,int param_3,int param_4)

{
  int iVar1;
  
  if ((((param_1 != *(uint *)((int)this + 0x400)) || (param_3 != *(int *)((int)this + 0x408))) ||
      (param_2 != *(uint *)((int)this + 0x404))) || (param_4 != *(int *)((int)this + 0x40c))) {
    *(uint *)((int)this + 0x400) = ((int)param_1 < 1) - 1 & param_1;
    *(uint *)((int)this + 0x404) = ((int)param_2 < 1) - 1 & param_2;
    iVar1 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),1);
    if (iVar1 + -1 <= param_3) {
      iVar1 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),1);
      param_3 = iVar1 + -1;
    }
    *(int *)((int)this + 0x408) = param_3;
    iVar1 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),2);
    if (iVar1 + -1 <= param_4) {
      iVar1 = FUN_0042d9f0(DAT_0044b9fc,*(int *)((int)this + 0x434),2);
      param_4 = iVar1 + -1;
    }
    *(int *)((int)this + 0x40c) = param_4;
    *(undefined4 *)((int)this + 0x450) = 1;
  }
  return;
}


// ==== FUN_00436b50 @ 00436b50 size=377

void __thiscall FUN_00436b50(void *this,uint param_1,uint param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
                    /* WARNING: Load size is inaccurate */
  if ((*this != '\0') &&
     (piVar1 = (int *)((int)this + 0x410),
     *(int *)((int)this + 0x410) != *(int *)((int)this + 0x418))) {
    local_10 = *piVar1;
    local_c = *(int *)((int)this + 0x414);
    local_8 = *(undefined4 *)((int)this + 0x418);
    local_4 = *(undefined4 *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc,param_1,&local_10);
    local_4 = local_c + 1;
    FUN_0042ece0(DAT_0044b9fc,param_2,&local_10);
    local_10 = *piVar1;
    local_8 = local_10 + 1;
    local_c = *(undefined4 *)((int)this + 0x414);
    local_4 = *(undefined4 *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc,param_2,&local_10);
    local_10 = *piVar1;
    local_8 = *(undefined4 *)((int)this + 0x418);
    local_4 = *(int *)((int)this + 0x41c);
    local_c = local_4 + -1;
    FUN_0042ece0(DAT_0044b9fc,param_2,&local_10);
    local_c = *(undefined4 *)((int)this + 0x414);
    local_8 = *(int *)((int)this + 0x418);
    local_10 = local_8 + -1;
    local_4 = *(undefined4 *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc,param_2,&local_10);
    if ((param_3 & 0x80) == 0) {
      if ((param_3 & 0x40) == 0) {
        iVar2 = *piVar1 + 3;
      }
      else {
        iVar2 = *(int *)((int)this + 0x418) + -3;
      }
    }
    else {
      iVar2 = (*(int *)((int)this + 0x418) - *piVar1) / 2 + *piVar1;
    }
    FUN_0042bb30(DAT_00448fb0,*(int *)((int)this + 0x430),(byte *)this,iVar2,
                 *(int *)((int)this + 0x414) + 3,*(int *)((int)this + 0x440),param_3 | 5,0);
  }
  return;
}


// ==== FUN_00436cd0 @ 00436cd0 size=63

undefined4 __thiscall FUN_00436cd0(void *this,undefined4 *param_1)

{
  if (*(int *)((int)this + 0x410) == *(int *)((int)this + 0x418)) {
    return 0;
  }
  *param_1 = *(undefined4 *)((int)this + 0x410);
  param_1[1] = *(undefined4 *)((int)this + 0x414);
  param_1[2] = *(undefined4 *)((int)this + 0x418);
  param_1[3] = *(undefined4 *)((int)this + 0x41c);
  return 1;
}


// ==== FUN_00436d10 @ 00436d10 size=143

void __thiscall FUN_00436d10(void *this,int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 < *(int *)((int)this + 0x400)) {
    param_1[2] = param_1[2] + (*(int *)((int)this + 0x400) - iVar1);
    *param_1 = *(int *)((int)this + 0x400);
  }
  else if (*(int *)((int)this + 0x408) <= param_1[2]) {
    *param_1 = (*(int *)((int)this + 0x408) - param_1[2]) + -1 + iVar1;
    param_1[2] = *(int *)((int)this + 0x408) + -1;
  }
  iVar1 = param_1[1];
  if (iVar1 < *(int *)((int)this + 0x404)) {
    param_1[3] = param_1[3] + (*(int *)((int)this + 0x404) - iVar1);
    param_1[1] = *(int *)((int)this + 0x404);
    return;
  }
  if (*(int *)((int)this + 0x40c) <= param_1[3]) {
    param_1[1] = (*(int *)((int)this + 0x40c) - param_1[3]) + -1 + iVar1;
    param_1[3] = *(int *)((int)this + 0x40c) + -1;
  }
  return;
}


// ==== FUN_00436da0 @ 00436da0 size=80

void FUN_00436da0(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (*param_1 < *param_2) {
    iVar1 = *param_1;
  }
  *param_3 = iVar1;
  iVar1 = param_1[1];
  if (param_2[1] <= param_1[1]) {
    iVar1 = param_2[1];
  }
  param_3[1] = iVar1;
  iVar1 = param_1[2];
  if (param_1[2] <= param_2[2]) {
    iVar1 = param_2[2];
  }
  param_3[2] = iVar1;
  if (param_2[3] < param_1[3]) {
    param_3[3] = param_1[3];
    return;
  }
  param_3[3] = param_2[3];
  return;
}


// ==== FUN_00436df0 @ 00436df0 size=464

void FUN_00436df0(int param_1,int param_2,uint *param_3,uint *param_4,uint param_5,int param_6)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  uint local_24;
  
  do {
    uVar16 = param_5 >> 8 | param_5 << 0x18;
    uVar4 = param_5 ^ *param_3;
    uVar5 = uVar16 >> 8;
    uVar17 = uVar5 | (param_5 >> 8) << 0x18;
    puVar1 = param_3 + 1;
    puVar2 = param_3 + 2;
    puVar3 = param_3 + 3;
    param_3 = param_3 + 4;
    uVar10 = (uVar16 ^ *puVar1) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar16 = (uVar17 ^ *puVar2) + *(int *)(param_1 + (uVar10 & 0x7fc));
    uVar17 = ((uVar17 >> 8 | uVar5 << 0x18) ^ *puVar3) + *(int *)(param_1 + (uVar16 & 0x7fc));
    uVar5 = (uVar4 >> 9 | uVar4 << 0x17) + *(int *)(param_1 + (uVar17 & 0x7fc));
    uVar4 = (uVar10 >> 9 | uVar10 * 0x800000) + *(int *)(param_1 + (uVar5 & 0x7fc));
    uVar11 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar16 >> 9 | uVar16 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar16 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar17 >> 9 | uVar17 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar10 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar5 = (uVar5 >> 9 | uVar5 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar4 = uVar11 + *(int *)(param_1 + (uVar5 & 0x7fc));
    uVar12 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = uVar16 + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar17 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = uVar10 + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar8 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar5 >> 9 | uVar5 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    local_24 = 1;
    do {
      uVar6 = uVar4 >> 9 | uVar4 << 0x17;
      uVar12 = uVar12 + *(int *)(param_1 + (uVar4 & 0x7fc)) ^ uVar6;
      uVar13 = uVar12 >> 9 | uVar12 << 0x17;
      uVar17 = (uVar17 ^ *(uint *)(param_1 + (uVar12 & 0x7fc))) + uVar13;
      uVar14 = (uVar4 & 0x7fc) + uVar17 & 0x7fc;
      uVar7 = uVar17 >> 9 | uVar17 * 0x800000;
      uVar4 = uVar8 + *(int *)(param_1 + uVar14) ^ uVar7;
      uVar17 = (uVar12 & 0x7fc) + uVar4 & 0x7fc;
      uVar9 = uVar4 >> 9 | uVar4 << 0x17;
      uVar4 = (uVar6 ^ *(uint *)(param_1 + uVar17)) + uVar9;
      uVar8 = uVar14 + uVar4 & 0x7fc;
      uVar13 = uVar13 ^ *(uint *)(param_1 + uVar8);
      uVar6 = uVar17 + uVar13 & 0x7fc;
      uVar12 = uVar13 >> 9 | uVar13 << 0x17;
      uVar7 = uVar7 + *(int *)(param_1 + uVar6);
      uVar17 = uVar7 >> 9 | uVar7 * 0x800000;
      uVar9 = uVar9 ^ *(uint *)(param_1 + (uVar8 + uVar7 & 0x7fc));
      uVar8 = uVar9 >> 9 | uVar9 << 0x17;
      uVar4 = (uVar4 >> 9 | uVar4 * 0x800000) + *(int *)(param_1 + (uVar6 + uVar9 & 0x7fc));
      iVar15 = local_24 * 0x10 + param_2;
      *param_4 = *param_4 ^ uVar12 + *(int *)(iVar15 + -0x10);
      param_4[1] = param_4[1] ^ uVar17 ^ *(uint *)(iVar15 + -0xc);
      param_4[2] = param_4[2] ^ uVar8 + *(int *)(iVar15 + -8);
      param_4[3] = param_4[3] ^ uVar4 ^ *(uint *)(iVar15 + -4);
      param_4 = param_4 + 4;
      iVar15 = param_6 + -0x10;
      if (iVar15 == 0 || param_6 < 0x10) {
        return;
      }
      uVar6 = uVar5;
      uVar7 = uVar16;
      if ((local_24 & 1) != 0) {
        uVar6 = uVar10;
        uVar7 = uVar11;
      }
      uVar12 = uVar12 + uVar7;
      uVar8 = uVar8 ^ uVar7;
      uVar17 = uVar17 ^ uVar6;
      uVar4 = uVar4 + uVar6;
      local_24 = local_24 + 1;
      param_6 = iVar15;
    } while (local_24 < 0x41);
  } while( true );
}


// ==== FUN_00436fc0 @ 00436fc0 size=713

void __cdecl FUN_00436fc0(uint *param_1,uint *param_2,uint *param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined4 *puVar9;
  uint *puVar10;
  uint uVar11;
  uint local_164 [8];
  uint local_144 [5];
  uint local_130 [7];
  uint local_114 [20];
  uint local_c4 [20];
  uint local_74 [20];
  uint *local_24;
  undefined4 *local_20;
  uint local_1c [4];
  uint local_c;
  int local_8;
  
  if (param_2 == (uint *)0x0) {
    *param_3 = 0x67452301;
    param_3[1] = 0xefcdab89;
    param_3[2] = 0x98badcfe;
    param_3[3] = 0x10325476;
    param_3[4] = 0xc3d2e1f0;
  }
  else {
    puVar2 = param_3;
    for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar2 = *param_2;
      param_2 = param_2 + 1;
      puVar2 = puVar2 + 1;
    }
  }
  local_24 = param_1;
  if (0 < (int)param_4) {
    local_20 = (undefined4 *)((int)local_164 + param_4);
    uVar1 = -param_4;
    do {
      uVar1 = uVar1 + 0x40;
      if ((int)param_4 < 0x40) {
        puVar2 = local_24;
        puVar10 = local_164;
        for (uVar3 = param_4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar10 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar10 = puVar10 + 1;
        }
        for (uVar3 = param_4 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(char *)puVar10 = (char)*puVar2;
          puVar2 = (uint *)((int)puVar2 + 1);
          puVar10 = (uint *)((int)puVar10 + 1);
        }
        puVar9 = local_20;
        for (uVar3 = uVar1 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar9 = 0;
          puVar9 = puVar9 + 1;
        }
        for (uVar3 = uVar1 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(undefined1 *)puVar9 = 0;
          puVar9 = (undefined4 *)((int)puVar9 + 1);
        }
      }
      else {
        puVar2 = local_24;
        puVar10 = local_164;
        for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar10 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar10 = puVar10 + 1;
        }
      }
      puVar2 = local_164 + 2;
      iVar4 = 0x40;
      do {
        uVar3 = puVar2[0xb] ^ puVar2[6] ^ puVar2[-2] ^ *puVar2;
        puVar2[0xe] = uVar3 << 1 | (uint)((int)uVar3 < 0);
        puVar2 = puVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      local_8 = 0x14;
      puVar2 = param_3;
      puVar10 = local_1c;
      for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar10 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar10 = puVar10 + 1;
      }
      param_2 = local_164;
      uVar3 = local_1c[0];
      do {
        local_1c[0] = uVar3;
        uVar5 = local_1c[2];
        uVar6 = local_1c[3];
        uVar3 = (~local_1c[1] & uVar6 | local_1c[1] & uVar5) + *param_2 + DAT_004470e0 +
                (local_1c[0] << 5 | local_1c[0] >> 0x1b) + local_c;
        local_1c[2] = local_1c[1] >> 2 | local_1c[1] << 0x1e;
        local_1c[1] = local_1c[0];
        param_2 = param_2 + 1;
        local_8 = local_8 + -1;
        local_1c[3] = uVar5;
        local_c = uVar6;
      } while (local_8 != 0);
      param_2 = local_114;
      local_8 = 0x14;
      uVar8 = local_1c[0];
      do {
        local_1c[0] = uVar3;
        uVar11 = local_1c[2];
        uVar7 = uVar5;
        uVar3 = (uVar8 ^ uVar11 ^ uVar7) + *param_2 + DAT_004470e4 +
                (local_1c[0] << 5 | local_1c[0] >> 0x1b) + uVar6;
        local_1c[2] = uVar8 >> 2 | uVar8 << 0x1e;
        param_2 = param_2 + 1;
        local_8 = local_8 + -1;
        uVar5 = uVar11;
        uVar6 = uVar7;
        uVar8 = local_1c[0];
      } while (local_8 != 0);
      param_2 = local_c4;
      local_8 = 0x14;
      uVar5 = local_1c[0];
      do {
        local_1c[0] = uVar3;
        uVar6 = local_1c[2];
        uVar8 = uVar11;
        uVar3 = ((uVar6 | uVar8) & uVar5 | uVar6 & uVar8) + DAT_004470e8 +
                (local_1c[0] << 5 | local_1c[0] >> 0x1b) + uVar7 + *param_2;
        local_1c[2] = uVar5 >> 2 | uVar5 << 0x1e;
        param_2 = param_2 + 1;
        local_8 = local_8 + -1;
        uVar11 = uVar6;
        uVar7 = uVar8;
        uVar5 = local_1c[0];
      } while (local_8 != 0);
      param_2 = local_74;
      local_8 = 0x14;
      uVar5 = local_1c[2];
      uVar11 = local_1c[0];
      local_1c[0] = uVar3;
      do {
        local_c = uVar6;
        local_1c[1] = local_1c[0];
        local_1c[3] = uVar5;
        local_1c[2] = uVar11 >> 2 | uVar11 << 0x1e;
        local_1c[0] = (uVar11 ^ uVar5 ^ local_c) + *param_2 + DAT_004470ec +
                      (local_1c[0] << 5 | local_1c[0] >> 0x1b) + uVar8;
        param_2 = param_2 + 1;
        local_8 = local_8 + -1;
        uVar6 = uVar5;
        uVar5 = local_1c[2];
        uVar8 = local_c;
        uVar11 = local_1c[1];
      } while (local_8 != 0);
      iVar4 = 5;
      puVar2 = param_3;
      do {
        *puVar2 = *puVar2 + *(int *)(((int)local_1c - (int)param_3) + (int)puVar2);
        puVar2 = puVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      param_4 = param_4 - 0x40;
      local_20 = local_20 + -0x10;
      local_24 = local_24 + 0x10;
    } while (0 < (int)param_4);
  }
  return;
}


// ==== FUN_00437290 @ 00437290 size=562

void __cdecl FUN_00437290(uint *param_1,uint *param_2,uint *param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  uint local_12c [64];
  uint local_2c [4];
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint *local_c;
  uint local_8;
  
  if (param_2 == (uint *)0x0) {
    *param_3 = 0x6a09e667;
    param_3[1] = 0xbb67ae85;
    param_3[2] = 0x3c6ef372;
    param_3[3] = 0xa54ff53a;
    param_3[4] = 0x510e527f;
    param_3[5] = 0x9b05688c;
    param_3[6] = 0x1f83d9ab;
    param_3[7] = 0x5be0cd19;
  }
  else {
    puVar5 = param_3;
    for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
      *puVar5 = *param_2;
      param_2 = param_2 + 1;
      puVar5 = puVar5 + 1;
    }
  }
  local_c = param_1;
  if (0 < (int)param_4) {
    param_1 = (uint *)((int)local_12c + param_4);
    uVar3 = -param_4;
    do {
      uVar3 = uVar3 + 0x40;
      if ((int)param_4 < 0x40) {
        puVar5 = local_c;
        puVar9 = local_12c;
        for (uVar6 = param_4 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *puVar9 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar9 = puVar9 + 1;
        }
        for (uVar6 = param_4 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(char *)puVar9 = (char)*puVar5;
          puVar5 = (uint *)((int)puVar5 + 1);
          puVar9 = (uint *)((int)puVar9 + 1);
        }
        puVar5 = param_1;
        for (uVar6 = uVar3 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *puVar5 = 0;
          puVar5 = puVar5 + 1;
        }
        for (uVar6 = uVar3 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined1 *)puVar5 = 0;
          puVar5 = (uint *)((int)puVar5 + 1);
        }
      }
      else {
        puVar5 = local_c;
        puVar9 = local_12c;
        for (iVar8 = 0x10; iVar8 != 0; iVar8 = iVar8 + -1) {
          *puVar9 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar9 = puVar9 + 1;
        }
      }
      puVar5 = local_12c;
      iVar8 = 0x30;
      do {
        puVar5 = puVar5 + 1;
        uVar6 = puVar5[0xd];
        local_8 = uVar6;
        local_8 = *puVar5;
        iVar8 = iVar8 + -1;
        puVar5[0xf] = puVar5[8] + puVar5[-1] +
                      ((local_8 >> 7 | local_8 << 0x19) ^ (local_8 >> 0x12 | local_8 << 0xe) ^
                      local_8 >> 3) +
                      ((uVar6 >> 0x11 | uVar6 << 0xf) ^ (uVar6 >> 0x13 | uVar6 << 0xd) ^ uVar6 >> 10
                      );
      } while (iVar8 != 0);
      uVar6 = 0;
      puVar5 = param_3;
      puVar9 = local_2c;
      for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
        *puVar9 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar9 = puVar9 + 1;
      }
      do {
        uVar2 = local_2c[3];
        uVar1 = local_2c[1];
        iVar8 = (~local_1c & local_14 ^ local_18 & local_1c) + *(int *)((int)&DAT_004470f0 + uVar6)
                + *(int *)((int)local_12c + uVar6) +
                ((local_1c >> 6 | local_1c << 0x1a) ^ (local_1c >> 0xb | local_1c << 0x15) ^
                (local_1c >> 0x19 | local_1c << 7)) + local_10;
        local_8 = (local_2c[0] >> 2 | local_2c[0] << 0x1e) ^
                  (local_2c[0] >> 0xd | local_2c[0] << 0x13) ^
                  (local_2c[0] >> 0x16 | local_2c[0] << 10);
        uVar6 = uVar6 + 4;
        uVar7 = (local_2c[2] ^ local_2c[0]) & local_2c[1];
        uVar4 = local_2c[2] & local_2c[0];
        local_10 = local_14;
        local_14 = local_18;
        local_18 = local_1c;
        local_2c[3] = local_2c[2];
        local_1c = uVar2 + iVar8;
        local_2c[2] = local_2c[1];
        local_2c[1] = local_2c[0];
        local_2c[0] = (uVar7 ^ uVar4) + local_8 + iVar8;
      } while (uVar6 < 0x100);
      iVar8 = 8;
      puVar5 = param_3;
      do {
        *puVar5 = *puVar5 + *(int *)(((int)local_2c - (int)param_3) + (int)puVar5);
        puVar5 = puVar5 + 1;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
      param_4 = param_4 - 0x40;
      param_1 = param_1 + -0x10;
      local_c = local_c + 0x10;
    } while (0 < (int)param_4);
  }
  return;
}


// ==== FUN_004374d0 @ 004374d0 size=72

/* WARNING: Removing unreachable block (ram,0x004374ee) */
/* WARNING: Removing unreachable block (ram,0x004374da) */

undefined4 FUN_004374d0(uint *param_1,undefined4 *param_2,undefined4 *param_3)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar1 = (uint *)cpuid_Version_info(1);
  if ((puVar1[2] & 0x40000) == 0) {
    *param_1 = *puVar1 & 0xfff3fff;
    uVar3 = 0;
    *param_2 = 0;
    *param_3 = 0;
  }
  else {
    *param_1 = *puVar1;
    puVar2 = (undefined4 *)cpuid_serial_info(3);
    uVar3 = *puVar2;
    uVar4 = puVar2[3];
    *param_2 = puVar2[2];
    *param_3 = uVar4;
  }
  return uVar3;
}


// ==== FUN_00437520 @ 00437520 size=351

void __thiscall FUN_00437520(void *this,uint *param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint local_14;
  undefined4 local_10;
  
  puVar1 = (uint *)((int)this + 0x1000);
  puVar5 = puVar1;
  for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *param_1;
    param_1 = param_1 + 1;
    puVar5 = puVar5 + 1;
  }
  *(undefined4 *)((int)this + 0x1020) = 5;
  uVar4 = 0;
  puVar5 = (uint *)this;
  do {
    uVar2 = uVar4;
    param_1 = (uint *)(uVar2 + 1);
    FUN_00436fc0((uint *)&param_1,puVar1,puVar5,4);
    puVar5 = puVar5 + 5;
    uVar4 = uVar2 + 5;
  } while (uVar2 + 5 < 0x1fe);
  param_1 = (uint *)(uVar2 + 6);
  FUN_00436fc0((uint *)&param_1,puVar1,&local_14,4);
  *(uint *)((int)this + 0x7f8) = local_14;
  *(undefined4 *)((int)this + 0x7fc) = local_10;
  puVar5 = (uint *)((int)this + 0x800);
  uVar4 = 0;
  do {
    uVar2 = uVar4;
    param_1 = (uint *)(uVar2 + 0x1001);
    FUN_00436fc0((uint *)&param_1,puVar1,puVar5,4);
    puVar5 = puVar5 + 5;
    uVar4 = uVar2 + 5;
  } while (uVar2 + 5 < 0xff);
  param_1 = (uint *)(uVar2 + 0x1006);
  FUN_00436fc0((uint *)&param_1,puVar1,&local_14,4);
  *(uint *)((int)this + 0xbfc) = local_14;
  param_2 = param_2 * 4;
  uVar4 = 0;
  puVar5 = (uint *)((int)this + 0xc00);
  while( true ) {
    uVar2 = param_2;
    if (0xff < param_2) {
      uVar2 = 0xff;
    }
    if (uVar2 <= uVar4) break;
    param_1 = (uint *)(uVar4 + 0x2001);
    FUN_00436fc0((uint *)&param_1,puVar1,puVar5,4);
    uVar4 = uVar4 + 5;
    puVar5 = puVar5 + 5;
  }
  if (uVar4 == 0xff) {
    param_1 = (uint *)0x2100;
    FUN_00436fc0((uint *)&param_1,puVar1,&local_14,4);
    *(uint *)((int)this + 0xffc) = local_14;
  }
  return;
}


// ==== FUN_00437680 @ 00437680 size=203

void __thiscall FUN_00437680(void *this,uint *param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar1 = (uint *)((int)this + 0x1000);
  puVar5 = puVar1;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *param_1;
    param_1 = param_1 + 1;
    puVar5 = puVar5 + 1;
  }
  *(undefined4 *)((int)this + 0x1020) = 8;
  uVar3 = 0;
  puVar5 = (uint *)this;
  do {
    param_1 = (uint *)(uVar3 + 1);
    FUN_00437290((uint *)&param_1,puVar1,puVar5,4);
    uVar3 = uVar3 + 8;
    puVar5 = puVar5 + 8;
  } while (uVar3 < 0x200);
  uVar3 = 0;
  puVar5 = (uint *)((int)this + 0x800);
  do {
    param_1 = (uint *)(uVar3 + 0x1001);
    FUN_00437290((uint *)&param_1,puVar1,puVar5,4);
    uVar3 = uVar3 + 8;
    puVar5 = puVar5 + 8;
  } while (uVar3 < 0x100);
  uVar4 = 0;
  uVar3 = param_2 * 4;
  if (uVar3 != 0) {
    puVar5 = (uint *)((int)this + 0xc00);
    do {
      param_1 = (uint *)(uVar4 + 0x2001);
      FUN_00437290((uint *)&param_1,puVar1,puVar5,4);
      uVar4 = uVar4 + 8;
      puVar5 = puVar5 + 8;
    } while (uVar4 < uVar3);
  }
  return;
}


// ==== FUN_00437750 @ 00437750 size=257

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_00437750(void *this,int param_1,uint param_2)

{
  uint auStack_60 [8];
  DWORD DStack_40;
  _SYSTEMTIME _Stack_3c;
  tagPOINT tStack_2c;
  int iStack_24;
  uint uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  DWORD DStack_14;
  DWORD DStack_10;
  DWORD DStack_c;
  uint uStack_8;
  undefined4 uStack_4;
  
  DStack_40 = GetTickCount();
  GetSystemTime(&_Stack_3c);
  GetCursorPos(&tStack_2c);
  iStack_24 = DAT_004505cc;
  DAT_004505cc = DAT_004505cc + 1;
  FUN_004374d0(&uStack_20,&uStack_1c,&uStack_18);
  GetVolumeInformationA(&DAT_004471f0,(LPSTR)0x0,0,&DStack_14,&DStack_10,&DStack_c,(LPSTR)0x0,0);
  _DAT_00450138 = 0x94;
  GetVersionExA((LPOSVERSIONINFOA)&DAT_00450138);
  uStack_4 = DAT_00450144;
  uStack_8 = DAT_0045013c << 0x10 | DAT_00450140;
  if (param_1 == 8) {
    FUN_00437290(&DStack_40,(uint *)0x0,auStack_60,0x40);
    FUN_00437680(this,auStack_60,param_2);
    return;
  }
  FUN_00436fc0(&DStack_40,(uint *)0x0,auStack_60,0x40);
  FUN_00437520(this,auStack_60,param_2);
  return;
}


