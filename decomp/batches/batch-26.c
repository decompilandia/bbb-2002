// ==== FUN_004400db @ 004400db size=293

int __cdecl FUN_004400db(uint param_1,int param_2)

{
  DWORD DVar1;
  DWORD DVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  DWORD *pDVar6;
  HANDLE hFile;
  BOOL BVar7;
  int iVar8;
  uint uVar9;
  char local_1008 [4064];
  undefined4 uStackY_28;
  
  FUN_0043efe0();
  iVar8 = 0;
  DVar1 = FUN_0043b184(param_1,0,1);
  if ((DVar1 == 0xffffffff) || (DVar2 = FUN_0043b184(param_1,0,2), DVar2 == 0xffffffff)) {
    iVar8 = -1;
  }
  else {
    uVar9 = param_2 - DVar2;
    if ((int)uVar9 < 1) {
      if ((int)uVar9 < 0) {
        FUN_0043b184(param_1,param_2,0);
        hFile = (HANDLE)FUN_0043e21a(param_1);
        BVar7 = SetEndOfFile(hFile);
        iVar8 = (BVar7 != 0) - 1;
        if (iVar8 == -1) {
          pDVar6 = FUN_004395e9();
          *pDVar6 = 0xd;
          DVar2 = GetLastError();
          pDVar6 = FUN_004395f2();
          *pDVar6 = DVar2;
        }
      }
    }
    else {
      _memset(local_1008,0,0x1000);
      uStackY_28 = 0x440148;
      iVar3 = FUN_0044066d(param_1,0x8000);
      do {
        uVar4 = 0x1000;
        if ((int)uVar9 < 0x1000) {
          uVar4 = uVar9;
        }
        iVar5 = FUN_0043c3dc(param_1,local_1008,uVar4);
        if (iVar5 == -1) {
          pDVar6 = FUN_004395f2();
          if (*pDVar6 == 5) {
            pDVar6 = FUN_004395e9();
            *pDVar6 = 0xd;
          }
          iVar8 = -1;
          break;
        }
        uVar9 = uVar9 - iVar5;
      } while (0 < (int)uVar9);
      FUN_0044066d(param_1,iVar3);
    }
    FUN_0043b184(param_1,DVar1,0);
  }
  return iVar8;
}


// ==== FUN_00440200 @ 00440200 size=208

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_00440200(void *this,byte *param_1,byte *param_2)

{
  bool bVar1;
  int iVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  uint uVar6;
  void *extraout_ECX;
  void *this_00;
  void *extraout_ECX_00;
  uint uVar7;
  uint uVar8;
  
  iVar2 = _DAT_00450ba8;
  if (DAT_004506ac == 0) {
    bVar5 = 0xff;
    do {
      do {
        if (bVar5 == 0) goto LAB_0044024e;
        bVar5 = *param_2;
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        param_1 = param_1 + 1;
      } while (bVar4 == bVar5);
      bVar3 = bVar5 + 0xbf + (-((byte)(bVar5 + 0xbf) < 0x1a) & 0x20U) + 0x41;
      bVar4 = bVar4 + 0xbf;
      bVar5 = bVar4 + (-(bVar4 < 0x1a) & 0x20U) + 0x41;
    } while (bVar5 == bVar3);
    bVar5 = (bVar5 < bVar3) * -2 + 1;
LAB_0044024e:
    uVar6 = (uint)(char)bVar5;
  }
  else {
    LOCK();
    _DAT_00450ba8 = _DAT_00450ba8 + 1;
    UNLOCK();
    bVar1 = 0 < DAT_00450ba4;
    if (bVar1) {
      LOCK();
      UNLOCK();
      _DAT_00450ba8 = iVar2;
      FUN_0043c647(0x13);
      this = extraout_ECX;
    }
    uVar8 = (uint)bVar1;
    uVar6 = 0xff;
    uVar7 = 0;
    do {
      do {
        if ((char)uVar6 == '\0') goto LAB_004402af;
        bVar5 = *param_2;
        uVar6 = CONCAT31((int3)(uVar6 >> 8),bVar5);
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        uVar7 = CONCAT31((int3)(uVar7 >> 8),bVar4);
        param_1 = param_1 + 1;
      } while (bVar5 == bVar4);
      uVar7 = FUN_0043e545(this,uVar7);
      uVar6 = FUN_0043e545(this_00,uVar6);
      this = extraout_ECX_00;
    } while ((byte)uVar7 == (byte)uVar6);
    uVar7 = (uint)((byte)uVar7 < (byte)uVar6);
    uVar6 = (1 - uVar7) - (uint)(uVar7 != 0);
LAB_004402af:
    if (uVar8 == 0) {
      LOCK();
      _DAT_00450ba8 = _DAT_00450ba8 + -1;
      UNLOCK();
    }
    else {
      FUN_0043c6a8(0x13);
    }
  }
  return uVar6;
}


// ==== FUN_004402d0 @ 004402d0 size=257

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * __cdecl FUN_004402d0(byte *param_1,char *param_2,void *param_3)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  ushort uVar4;
  uint uVar5;
  void *this;
  uint uVar6;
  bool bVar7;
  uint uVar8;
  
  iVar2 = _DAT_00450ba8;
  if (param_3 != (void *)0x0) {
    if (DAT_004506ac == 0) {
      do {
        bVar3 = *param_1;
        cVar1 = *param_2;
        uVar4 = CONCAT11(bVar3,cVar1);
        if (bVar3 == 0) break;
        uVar4 = CONCAT11(bVar3,cVar1);
        uVar6 = (uint)uVar4;
        if (cVar1 == '\0') break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar6 = (uint)CONCAT11(bVar3 + 0x20,cVar1);
        }
        uVar4 = (ushort)uVar6;
        bVar3 = (byte)uVar6;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar4 = (ushort)CONCAT31((int3)(uVar6 >> 8),bVar3 + 0x20);
        }
        bVar3 = (byte)(uVar4 >> 8);
        bVar7 = bVar3 < (byte)uVar4;
        if (bVar3 != (byte)uVar4) goto LAB_0044032f;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      param_3 = (void *)0x0;
      bVar3 = (byte)(uVar4 >> 8);
      bVar7 = bVar3 < (byte)uVar4;
      if (bVar3 != (byte)uVar4) {
LAB_0044032f:
        param_3 = (void *)0xffffffff;
        if (!bVar7) {
          param_3 = (void *)0x1;
        }
      }
    }
    else {
      LOCK();
      _DAT_00450ba8 = _DAT_00450ba8 + 1;
      UNLOCK();
      bVar7 = 0 < DAT_00450ba4;
      if (bVar7) {
        LOCK();
        UNLOCK();
        _DAT_00450ba8 = iVar2;
        FUN_0043c647(0x13);
      }
      uVar8 = (uint)bVar7;
      uVar5 = 0;
      uVar6 = 0;
      do {
        uVar5 = CONCAT31((int3)(uVar5 >> 8),*param_1);
        uVar6 = CONCAT31((int3)(uVar6 >> 8),*param_2);
        if ((uVar5 == 0) || (uVar6 == 0)) break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        uVar6 = FUN_0043e545(param_3,uVar6);
        uVar5 = FUN_0043e545(this,uVar5);
        bVar7 = uVar5 < uVar6;
        if (uVar5 != uVar6) goto LAB_004403a5;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      param_3 = (void *)0x0;
      bVar7 = uVar5 < uVar6;
      if (uVar5 != uVar6) {
LAB_004403a5:
        param_3 = (void *)0xffffffff;
        if (!bVar7) {
          param_3 = (void *)0x1;
        }
      }
      if (uVar8 == 0) {
        LOCK();
        _DAT_00450ba8 = _DAT_00450ba8 + -1;
        UNLOCK();
      }
      else {
        FUN_0043c6a8(0x13);
      }
    }
  }
  return param_3;
}


// ==== FUN_004403d1 @ 004403d1 size=544

void __cdecl FUN_004403d1(int *param_1,int *param_2)

{
  int *piVar1;
  short sVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  ushort uVar9;
  uint uVar10;
  ushort uVar11;
  byte local_28;
  undefined1 uStack_27;
  undefined2 uStack_26;
  short local_24;
  undefined2 uStack_22;
  undefined2 local_20;
  undefined1 uStack_1e;
  byte bStack_1d;
  int *local_1c;
  int local_18;
  int local_14;
  ushort *local_10;
  ushort *local_c;
  short *local_8;
  
  piVar5 = param_2;
  piVar4 = param_1;
  local_18 = 0;
  local_28 = 0;
  uStack_27 = 0;
  uStack_26 = 0;
  local_24 = 0;
  uStack_22 = 0;
  local_20 = 0;
  uStack_1e = 0;
  bStack_1d = 0;
  uVar7 = *(ushort *)((int)param_1 + 10) & 0x7fff;
  uVar10 = *(ushort *)((int)param_2 + 10) & 0x7fff;
  uVar11 = (*(ushort *)((int)param_2 + 10) ^ *(ushort *)((int)param_1 + 10)) & 0x8000;
  uVar6 = (ushort)uVar7;
  piVar1 = (int *)(uVar10 + uVar7);
  if (((uVar6 < 0x7fff) && (uVar9 = (ushort)uVar10, uVar9 < 0x7fff)) && ((ushort)piVar1 < 0xbffe)) {
    if ((ushort)piVar1 < 0x3fc0) {
LAB_00440474:
      piVar4[2] = 0;
      piVar4[1] = 0;
      *piVar4 = 0;
      return;
    }
    if (((uVar6 != 0) || (piVar1 = (int *)((int)piVar1 + 1), (param_1[2] & 0x7fffffffU) != 0)) ||
       ((uVar6 = 0, param_1[1] != 0 || (*param_1 != 0)))) {
      param_1 = piVar1;
      if (((uVar9 == 0) && (param_1 = (int *)((int)param_1 + 1), (param_2[2] & 0x7fffffffU) == 0))
         && ((param_2[1] == 0 && (*param_2 == 0)))) goto LAB_00440474;
      local_14 = 0;
      local_8 = &local_24;
      param_2 = (int *)0x5;
      do {
        if (0 < (int)param_2) {
          local_c = (ushort *)(local_14 * 2 + (int)piVar4);
          local_10 = (ushort *)(piVar5 + 2);
          local_1c = param_2;
          do {
            iVar8 = FUN_0043f7d6(*(uint *)(local_8 + -2),(uint)*local_c * (uint)*local_10,
                                 (uint *)(local_8 + -2));
            if (iVar8 != 0) {
              *local_8 = *local_8 + 1;
            }
            local_c = local_c + 1;
            local_10 = local_10 + -1;
            local_1c = (int *)((int)local_1c + -1);
          } while (local_1c != (int *)0x0);
        }
        local_8 = local_8 + 1;
        local_14 = local_14 + 1;
        param_2 = (int *)((int)param_2 + -1);
      } while (0 < (int)param_2);
      param_1 = (int *)((int)param_1 + 0xc002);
      if ((short)(ushort)param_1 < 1) {
LAB_00440528:
        param_1._0_2_ = (ushort)param_1 - 1;
        if ((short)(ushort)param_1 < 0) {
          iVar8 = -(int)(short)(ushort)param_1;
          param_1._0_2_ = (ushort)param_1 + (short)iVar8;
          do {
            if ((local_28 & 1) != 0) {
              local_18 = local_18 + 1;
            }
            FUN_0043f883((uint *)&local_28);
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
          if (local_18 != 0) {
            local_28 = local_28 | 1;
          }
        }
      }
      else {
        do {
          if ((bStack_1d & 0x80) != 0) break;
          FUN_0043f855((uint *)&local_28);
          param_1 = (int *)((int)param_1 + 0xffff);
        } while (0 < (short)(ushort)param_1);
        if ((short)(ushort)param_1 < 1) goto LAB_00440528;
      }
      if ((0x8000 < CONCAT11(uStack_27,local_28)) ||
         (sVar2 = CONCAT11(bStack_1d,uStack_1e), iVar3 = CONCAT22(local_20,uStack_22),
         iVar8 = CONCAT22(local_24,uStack_26),
         (CONCAT22(uStack_26,CONCAT11(uStack_27,local_28)) & 0x1ffff) == 0x18000)) {
        if (CONCAT22(local_24,uStack_26) == -1) {
          iVar8 = 0;
          if (CONCAT22(local_20,uStack_22) == -1) {
            if (CONCAT11(bStack_1d,uStack_1e) == -1) {
              param_1._0_2_ = (ushort)param_1 + 1;
              sVar2 = -0x8000;
              iVar3 = 0;
              iVar8 = 0;
            }
            else {
              sVar2 = CONCAT11(bStack_1d,uStack_1e) + 1;
              iVar3 = 0;
              iVar8 = 0;
            }
          }
          else {
            sVar2 = CONCAT11(bStack_1d,uStack_1e);
            iVar3 = CONCAT22(local_20,uStack_22) + 1;
          }
        }
        else {
          iVar8 = CONCAT22(local_24,uStack_26) + 1;
          sVar2 = CONCAT11(bStack_1d,uStack_1e);
          iVar3 = CONCAT22(local_20,uStack_22);
        }
      }
      local_24 = (short)((uint)iVar8 >> 0x10);
      uStack_26 = (undefined2)iVar8;
      local_20 = (undefined2)((uint)iVar3 >> 0x10);
      uStack_22 = (undefined2)iVar3;
      bStack_1d = (byte)((ushort)sVar2 >> 8);
      uStack_1e = (undefined1)sVar2;
      if (0x7ffe < (ushort)param_1) goto LAB_004405d1;
      uVar6 = (ushort)param_1 | uVar11;
      *(undefined2 *)piVar4 = uStack_26;
      *(uint *)((int)piVar4 + 2) = CONCAT22(uStack_22,local_24);
      *(uint *)((int)piVar4 + 6) = CONCAT13(bStack_1d,CONCAT12(uStack_1e,local_20));
    }
    *(ushort *)((int)piVar4 + 10) = uVar6;
  }
  else {
LAB_004405d1:
    piVar4[1] = 0;
    *piVar4 = 0;
    piVar4[2] = (-(uint)(uVar11 != 0) & 0x80000000) + 0x7fff8000;
  }
  return;
}


// ==== FUN_004405f1 @ 004405f1 size=124

void __cdecl FUN_004405f1(int *param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  undefined2 local_10;
  undefined4 local_e;
  undefined2 uStack_a;
  int iStack_8;
  
  iVar3 = 0x447e58;
  if (param_2 != 0) {
    if ((int)param_2 < 0) {
      param_2 = -param_2;
      iVar3 = 0x447fb8;
    }
    if (param_3 == 0) {
      *(undefined2 *)param_1 = 0;
    }
    while (param_2 != 0) {
      iVar3 = iVar3 + 0x54;
      uVar1 = (int)param_2 >> 3;
      uVar2 = param_2 & 7;
      param_2 = uVar1;
      if (uVar2 != 0) {
        piVar4 = (int *)(iVar3 + uVar2 * 0xc);
        if (0x7fff < *(ushort *)(iVar3 + uVar2 * 0xc)) {
          local_10 = (undefined2)*piVar4;
          local_e._0_2_ = (undefined2)((uint)*piVar4 >> 0x10);
          local_e._2_2_ = (undefined2)piVar4[1];
          uStack_a = (undefined2)((uint)piVar4[1] >> 0x10);
          iStack_8 = piVar4[2];
          local_e = CONCAT22(local_e._2_2_,(undefined2)local_e) + -1;
          piVar4 = (int *)&local_10;
        }
        FUN_004403d1(param_1,piVar4);
      }
    }
  }
  return;
}


// ==== FUN_0044066d @ 0044066d size=97

int __cdecl FUN_0044066d(uint param_1,int param_2)

{
  byte bVar1;
  DWORD *pDVar2;
  byte bVar3;
  
  bVar1 = *(byte *)((&DAT_00450bc0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24);
  if (param_2 == 0x8000) {
    bVar3 = bVar1 & 0x7f;
  }
  else {
    if (param_2 != 0x4000) {
      pDVar2 = FUN_004395e9();
      *pDVar2 = 0x16;
      return -1;
    }
    bVar3 = bVar1 | 0x80;
  }
  *(byte *)((&DAT_00450bc0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = bVar3;
  return (-(uint)((bVar1 & 0x80) != 0) & 0xffffc000) + 0x8000;
}


// ==== RtlUnwind @ 004407a0 size=6

void RtlUnwind(PVOID TargetFrame,PVOID TargetIp,PEXCEPTION_RECORD ExceptionRecord,PVOID ReturnValue)

{
                    /* WARNING: Could not recover jumptable at 0x004407a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  RtlUnwind(TargetFrame,TargetIp,ExceptionRecord,ReturnValue);
  return;
}


// ==== FUN_004407a6 @ 004407a6 size=308

uint * __cdecl FUN_004407a6(uint *param_1)

{
  char cVar1;
  size_t _Size;
  int iVar2;
  uint *puVar3;
  bool bVar4;
  LPWSTR local_c;
  
  local_c = (LPWSTR)0x0;
  if (DAT_004506ac == 0) {
    cVar1 = (char)*param_1;
    puVar3 = param_1;
    while (cVar1 != '\0') {
      cVar1 = (char)*puVar3;
      if (('@' < cVar1) && (cVar1 < '[')) {
        *(char *)puVar3 = cVar1 + ' ';
      }
      puVar3 = (uint *)((int)puVar3 + 1);
      cVar1 = *(char *)puVar3;
    }
  }
  else {
    InterlockedIncrement((LONG *)&DAT_00450ba8);
    bVar4 = DAT_00450ba4 == 0;
    if (!bVar4) {
      InterlockedDecrement((LONG *)&DAT_00450ba8);
      FUN_0043c647(0x13);
    }
    if (DAT_004506ac == 0) {
      if (bVar4) {
        InterlockedDecrement((LONG *)&DAT_00450ba8);
      }
      else {
        FUN_0043c6a8(0x13);
      }
      cVar1 = (char)*param_1;
      puVar3 = param_1;
      while (cVar1 != '\0') {
        cVar1 = (char)*puVar3;
        if (('@' < cVar1) && (cVar1 < '[')) {
          *(char *)puVar3 = cVar1 + ' ';
        }
        puVar3 = (uint *)((int)puVar3 + 1);
        cVar1 = *(char *)puVar3;
      }
    }
    else {
      _Size = FUN_0043c6bd(DAT_004506ac,0x100,(char *)param_1,-1,(LPWSTR)0x0,0,0,1);
      if (((_Size != 0) && (local_c = (LPWSTR)_malloc(_Size), local_c != (LPWSTR)0x0)) &&
         (iVar2 = FUN_0043c6bd(DAT_004506ac,0x100,(char *)param_1,-1,local_c,_Size,0,1), iVar2 != 0)
         ) {
        FUN_0043eb90(param_1,(uint *)local_c);
      }
      if (bVar4) {
        InterlockedDecrement((LONG *)&DAT_00450ba8);
      }
      else {
        FUN_0043c6a8(0x13);
      }
      FUN_004395fb(local_c);
    }
  }
  return param_1;
}


// ==== Unwind@004408e0 @ 004408e0 size=20

void Unwind_004408e0(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + -0x10),s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x2e);
  return;
}


// ==== Unwind@00440900 @ 00440900 size=23

void Unwind_00440900(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x39f);
  return;
}


// ==== Unwind@00440917 @ 00440917 size=23

void Unwind_00440917(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3a7);
  return;
}


// ==== Unwind@0044092e @ 0044092e size=23

void Unwind_0044092e(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3ad);
  return;
}


// ==== Unwind@00440945 @ 00440945 size=23

void Unwind_00440945(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b1);
  return;
}


// ==== Unwind@0044095c @ 0044095c size=23

void Unwind_0044095c(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b5);
  return;
}


// ==== Unwind@00440973 @ 00440973 size=23

void Unwind_00440973(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b9);
  return;
}


// ==== Unwind@0044098a @ 0044098a size=23

void Unwind_0044098a(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3bd);
  return;
}


// ==== Unwind@004409a1 @ 004409a1 size=23

void Unwind_004409a1(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3c1);
  return;
}


// ==== Unwind@004409b8 @ 004409b8 size=23

void Unwind_004409b8(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3c5);
  return;
}


// ==== Unwind@004409cf @ 004409cf size=23

void Unwind_004409cf(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3c9);
  return;
}


// ==== Unwind@004409e6 @ 004409e6 size=23

void Unwind_004409e6(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3cd);
  return;
}


// ==== Unwind@004409fd @ 004409fd size=23

void Unwind_004409fd(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3d1);
  return;
}


// ==== Unwind@00440a14 @ 00440a14 size=23

void Unwind_00440a14(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3d7);
  return;
}


// ==== Unwind@00440a2b @ 00440a2b size=23

void Unwind_00440a2b(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3db);
  return;
}


// ==== Unwind@00440a42 @ 00440a42 size=23

void Unwind_00440a42(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3df);
  return;
}


// ==== Unwind@00440a59 @ 00440a59 size=23

void Unwind_00440a59(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3e3);
  return;
}


// ==== Unwind@00440a70 @ 00440a70 size=23

void Unwind_00440a70(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,999);
  return;
}


// ==== Unwind@00440a87 @ 00440a87 size=23

void Unwind_00440a87(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3eb);
  return;
}


// ==== Unwind@00440a9e @ 00440a9e size=23

void Unwind_00440a9e(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3ef);
  return;
}


// ==== Unwind@00440ab5 @ 00440ab5 size=23

void Unwind_00440ab5(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3f3);
  return;
}


// ==== Unwind@00440acc @ 00440acc size=23

void Unwind_00440acc(void)

{
  int unaff_EBP;
  
  FUN_004038a0(*(int *)(unaff_EBP + 4),s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3f7);
  return;
}


