// ==== FUN_00437860 @ 00437860 size=22

void * __fastcall FUN_00437860(void *param_1)

{
  *(undefined4 *)((int)param_1 + 0x1020) = 0;
  FUN_00437880(param_1);
  return param_1;
}


// ==== FUN_00437880 @ 00437880 size=87

void __fastcall FUN_00437880(void *param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  
  FUN_00437750(param_1,8,1);
  *(undefined4 *)((int)param_1 + 0x1424) = 0;
  *(undefined4 *)((int)param_1 + 0x1428) = 0;
  puVar3 = (uint *)((int)param_1 + 0x1024);
  for (iVar2 = 0x100; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  uVar1 = *(uint *)((int)param_1 + 0x1424);
  *(uint *)((int)param_1 + 0x1424) = uVar1 + 1;
  FUN_00436df0((int)param_1,(int)param_1 + 0x800,(uint *)((int)param_1 + 0xc00),
               (uint *)((int)param_1 + 0x1024),uVar1,0x400);
  return;
}


// ==== FUN_004378e0 @ 004378e0 size=114

uint __thiscall FUN_004378e0(void *this,uint param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  
  iVar2 = 0x100;
  if (*(int *)((int)this + 0x1428) == 0x100) {
    puVar3 = (uint *)((int)this + 0x1024);
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    uVar1 = *(uint *)((int)this + 0x1424);
    *(uint *)((int)this + 0x1424) = uVar1 + 1;
    FUN_00436df0((int)this,(int)this + 0x800,(uint *)((int)this + 0xc00),
                 (uint *)((int)this + 0x1024),uVar1,0x400);
    *(undefined4 *)((int)this + 0x1428) = 0;
  }
  uVar1 = *(uint *)((int)this + *(int *)((int)this + 0x1428) * 4 + 0x1024);
  *(int *)((int)this + 0x1428) = *(int *)((int)this + 0x1428) + 1;
  return uVar1 % param_1;
}


// ==== FUN_00437960 @ 00437960 size=34

int __thiscall FUN_00437960(void *this,int param_1,int param_2)

{
  uint uVar1;
  
  if (param_1 == param_2) {
    return param_1;
  }
  uVar1 = FUN_004378e0(this,(param_2 - param_1) + 1);
  return uVar1 + param_1;
}


// ==== FUN_00437990 @ 00437990 size=44

undefined4 * __fastcall FUN_00437990(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x54; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x54;
  for (iVar1 = 0x54; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xa8;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return param_1;
}


// ==== FUN_004379c0 @ 004379c0 size=37

undefined4 __fastcall FUN_004379c0(undefined4 *param_1)

{
  FUN_004379f0(param_1);
  FUN_00437c40(param_1,0,1);
  FUN_00437c40(param_1,1,1);
  return 1;
}


// ==== FUN_004379f0 @ 004379f0 size=42

void __fastcall FUN_004379f0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x54; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x54;
  for (iVar1 = 0x54; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xa8;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}


// ==== FUN_00437a20 @ 00437a20 size=503

undefined4 __thiscall FUN_00437a20(void *this,int param_1,byte param_2)

{
  uint uVar1;
  int iVar2;
  
  switch(param_1) {
  case 0x100:
  case 0x101:
  case 0x104:
  case 0x105:
    if (*(int *)((int)this + 0x14c) != 0) {
      *(byte *)((int)this + *(int *)((int)this + 0x140) * 5) = param_2;
      *(undefined1 *)(*(int *)((int)this + 0x140) * 5 + 2 + (int)this) =
           *(undefined1 *)((int)this + 0x2b0);
      *(undefined1 *)(*(int *)((int)this + 0x140) * 5 + 3 + (int)this) =
           *(undefined1 *)((int)this + 0x2b1);
      *(undefined1 *)(*(int *)((int)this + 0x140) * 5 + 4 + (int)this) =
           *(undefined1 *)((int)this + 0x2b2);
      if ((param_1 == 0x100) || (param_1 == 0x104)) {
        *(bool *)(*(int *)((int)this + 0x140) * 5 + 1 + (int)this) =
             *(char *)(param_2 + 0x2a0 + (int)this) != '\0';
        *(undefined1 *)(param_2 + 0x2a0 + (int)this) = 1;
      }
      else {
        *(undefined1 *)(*(int *)((int)this + 0x140) * 5 + 1 + (int)this) = 2;
        *(undefined1 *)(param_2 + 0x2a0 + (int)this) = 0;
      }
      uVar1 = *(int *)((int)this + 0x140) + 1U & 0x8000003f;
      if ((int)uVar1 < 0) {
        uVar1 = (uVar1 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)((int)this + 0x140) = uVar1;
      iVar2 = *(int *)((int)this + 0x148) + 1;
      *(int *)((int)this + 0x148) = iVar2;
      if (0x40 < iVar2) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_WinAPI_winkeyboa_004471f4,0x56,41000,0);
        *(undefined4 *)((int)this + 0x148) = 0x40;
        return 1;
      }
    }
    break;
  case 0x102:
  case 0x106:
    if (*(int *)((int)this + 0x29c) != 0) {
      *(byte *)(*(int *)((int)this + 0x290) * 5 + 0x150 + (int)this) = param_2;
      *(undefined1 *)(*(int *)((int)this + 0x290) * 5 + 0x152 + (int)this) =
           *(undefined1 *)((int)this + 0x2b0);
      *(undefined1 *)(*(int *)((int)this + 0x290) * 5 + 0x153 + (int)this) =
           *(undefined1 *)((int)this + 0x2b1);
      *(undefined1 *)((int)this + (*(int *)((int)this + 0x290) + 0x44) * 5) =
           *(undefined1 *)((int)this + 0x2b2);
      *(undefined1 *)(*(int *)((int)this + 0x290) * 5 + 0x151 + (int)this) = 0;
      uVar1 = *(int *)((int)this + 0x290) + 1U & 0x8000003f;
      if ((int)uVar1 < 0) {
        uVar1 = (uVar1 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)((int)this + 0x290) = uVar1;
      iVar2 = *(int *)((int)this + 0x298) + 1;
      *(int *)((int)this + 0x298) = iVar2;
      if (0x40 < iVar2) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_WinAPI_winkeyboa_004471f4,0x6e,0xa029,0);
        *(undefined4 *)((int)this + 0x298) = 0x40;
      }
    }
  }
  return 1;
}


// ==== FUN_00437c40 @ 00437c40 size=37

void __thiscall FUN_00437c40(void *this,int param_1,undefined4 param_2)

{
  void *pvVar1;
  
  pvVar1 = this;
  if (param_1 != 0) {
    pvVar1 = (void *)((int)this + 0x150);
  }
  FUN_00437c70(this,param_1);
  *(undefined4 *)((int)pvVar1 + 0x14c) = param_2;
  return;
}


// ==== FUN_00437c70 @ 00437c70 size=50

void __thiscall FUN_00437c70(void *this,int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (param_1 != 0) {
    this = (void *)((int)this + 0x150);
  }
  puVar2 = (undefined4 *)this;
  for (iVar1 = 0x50; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined4 *)((int)this + 0x140) = 0;
  *(undefined4 *)((int)this + 0x144) = 0;
  *(undefined4 *)((int)this + 0x148) = 0;
  return;
}


// ==== FUN_00437cb0 @ 00437cb0 size=123

undefined4 __thiscall FUN_00437cb0(void *this,int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  
  if (param_1 != 0) {
    this = (void *)((int)this + 0x150);
  }
  if ((*(int *)((int)this + 0x14c) != 0) && (0 < *(int *)((int)this + 0x148))) {
    puVar1 = (undefined4 *)((int)this + *(int *)((int)this + 0x144) * 5);
    *param_2 = *puVar1;
    *(undefined1 *)(param_2 + 1) = *(undefined1 *)(puVar1 + 1);
    uVar2 = *(int *)((int)this + 0x144) + 1U & 0x8000003f;
    if ((int)uVar2 < 0) {
      uVar2 = (uVar2 - 1 | 0xffffffc0) + 1;
    }
    *(uint *)((int)this + 0x144) = uVar2;
    *(int *)((int)this + 0x148) = *(int *)((int)this + 0x148) + -1;
    return 1;
  }
  *param_2 = 0;
  *(undefined1 *)(param_2 + 1) = 0;
  return 0;
}


// ==== FUN_00437d30 @ 00437d30 size=55

undefined4 * __fastcall FUN_00437d30(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0xc0; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xc0;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xcc] = 0;
  param_1[0xce] = 0;
  param_1[0xcd] = 0;
  param_1[0xcf] = 0;
  return param_1;
}


// ==== FUN_00437d70 @ 00437d70 size=137

undefined4 __thiscall FUN_00437d70(void *this,undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  tagPOINT tStack_8;
  
  FUN_00437e00((undefined4 *)this);
  iVar1 = GetSystemMetrics(0x13);
  if (iVar1 == 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_WinAPI_winmouse__0044722c,0x22,40000,0);
    return uVar2;
  }
  *(undefined4 *)((int)this + 0x330) = param_1;
  GetClipCursor((LPRECT)((int)this + 800));
  GetCursorPos(&tStack_8);
  ScreenToClient(*(HWND *)((int)this + 0x330),&tStack_8);
  *(LONG *)((int)this + 0x300) = tStack_8.x;
  *(LONG *)((int)this + 0x304) = tStack_8.y;
  return 1;
}


// ==== FUN_00437e00 @ 00437e00 size=53

void __fastcall FUN_00437e00(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0xc0; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xc0;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xcc] = 0;
  param_1[0xce] = 0;
  param_1[0xcd] = 0;
  param_1[0xcf] = 0;
  return;
}


// ==== FUN_00437e40 @ 00437e40 size=83

void __thiscall FUN_00437e40(void *this,int param_1,int param_2)

{
  BOOL BVar1;
  tagPOINT local_8;
  
  local_8.x = param_1;
  local_8.y = param_2;
  ClientToScreen(*(HWND *)((int)this + 0x330),&local_8);
  BVar1 = SetCursorPos(local_8.x,local_8.y);
  if (BVar1 != 0) {
    *(int *)((int)this + 0x300) = param_1;
    *(int *)((int)this + 0x304) = param_2;
  }
  return;
}


// ==== FUN_00437ea0 @ 00437ea0 size=272

undefined4 __thiscall FUN_00437ea0(void *this,undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  
  if (*(int *)((int)this + 0x33c) < 1) {
    uVar7 = *(uint *)((int)this + 0x308);
    iVar3 = *(int *)((int)this + 0x30c);
    iVar5 = *(int *)((int)this + 0x310);
    uVar2 = 0;
  }
  else {
    iVar1 = *(int *)((int)this + 0x338);
    uVar7 = *(uint *)((int)this + iVar1 * 0xc + 8);
    *(uint *)((int)this + 0x300) = (uint)*(ushort *)((int)this + iVar1 * 0xc + 8);
    *(uint *)((int)this + 0x304) = uVar7 >> 0x10;
    uVar7 = *(uint *)((int)this + 0x308);
    iVar3 = *(int *)((int)this + 0x30c);
    iVar5 = *(int *)((int)this + 0x310);
    *(uint *)((int)this + 0x308) = *(uint *)((int)this + iVar1 * 0xc + 4) & 1;
    *(uint *)((int)this + 0x30c) = *(uint *)((int)this + iVar1 * 0xc + 4) >> 4 & 1;
    uVar4 = iVar1 + 1U & 0x8000003f;
    *(uint *)((int)this + 0x310) = *(uint *)((int)this + iVar1 * 0xc + 4) >> 1 & 1;
    if ((int)uVar4 < 0) {
      uVar4 = (uVar4 - 1 | 0xffffffc0) + 1;
    }
    *(uint *)((int)this + 0x338) = uVar4;
    *(int *)((int)this + 0x33c) = *(int *)((int)this + 0x33c) + -1;
    uVar2 = 1;
  }
  *(undefined4 *)((int)this + 0x314) =
       *(undefined4 *)(&DAT_0044721c + (*(int *)((int)this + 0x308) + uVar7 * 2) * 4);
  *(undefined4 *)((int)this + 0x318) =
       *(undefined4 *)(&DAT_0044721c + (*(int *)((int)this + 0x30c) + iVar3 * 2) * 4);
  *(undefined4 *)((int)this + 0x31c) =
       *(undefined4 *)(&DAT_0044721c + (*(int *)((int)this + 0x310) + iVar5 * 2) * 4);
  if (param_1 != (undefined4 *)0x0) {
    puVar6 = (undefined4 *)((int)this + 0x300);
    for (iVar3 = 0xc; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_1 = *puVar6;
      puVar6 = puVar6 + 1;
      param_1 = param_1 + 1;
    }
  }
  return uVar2;
}


// ==== FUN_00437fb0 @ 00437fb0 size=221

undefined4 __thiscall
FUN_00437fb0(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  
  iVar2 = *(int *)((int)this + 0x334);
  iVar4 = 0x3f;
  if (iVar2 != 0) {
    iVar4 = iVar2 + -1;
  }
  if ((0 < *(int *)((int)this + 0x33c)) &&
     (puVar1 = (undefined4 *)((int)this + iVar4 * 0xc), *(int *)((int)this + iVar4 * 0xc) == 0x200))
  {
    *puVar1 = param_1;
    puVar1[1] = param_2;
    puVar1[2] = param_3;
    return 1;
  }
  uVar5 = iVar2 + 1U & 0x8000003f;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xffffffc0) + 1;
  }
  if (uVar5 == *(uint *)((int)this + 0x338)) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_WinAPI_winmouse__0044722c,0x97,0x9c41,0);
    return uVar3;
  }
  *(undefined4 *)((int)this + iVar2 * 0xc) = param_1;
  *(undefined4 *)((int)this + *(int *)((int)this + 0x334) * 0xc + 4) = param_2;
  *(undefined4 *)((int)this + *(int *)((int)this + 0x334) * 0xc + 8) = param_3;
  uVar5 = *(int *)((int)this + 0x334) + 1U & 0x8000003f;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xffffffc0) + 1;
  }
  *(uint *)((int)this + 0x334) = uVar5;
  *(int *)((int)this + 0x33c) = *(int *)((int)this + 0x33c) + 1;
  return 1;
}


// ==== DirectDrawCreateEx @ 00438090 size=6

void DirectDrawCreateEx(void)

{
                    /* WARNING: Could not recover jumptable at 0x00438090. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DirectDrawCreateEx();
  return;
}


// ==== Ordinal_1 @ 00438096 size=6

void Ordinal_1(void)

{
                    /* WARNING: Could not recover jumptable at 0x00438096. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  Ordinal_1();
  return;
}


// ==== FUN_0043809c @ 0043809c size=119

HANDLE __cdecl FUN_0043809c(int param_1,SIZE_T param_2,int param_3)

{
  int *lpThreadId;
  HANDLE hThread;
  DWORD DVar1;
  
  DVar1 = 0;
  lpThreadId = FUN_004397b1(1,0x74);
  if (lpThreadId != (int *)0x0) {
    FUN_00439697((int)lpThreadId);
    lpThreadId[0x12] = param_1;
    lpThreadId[0x13] = param_3;
    hThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0,param_2,FUN_00438113,lpThreadId,4,
                           (LPDWORD)lpThreadId);
    lpThreadId[1] = (int)hThread;
    if ((hThread != (HANDLE)0x0) && (DVar1 = ResumeThread(hThread), DVar1 != 0xffffffff)) {
      return hThread;
    }
    DVar1 = GetLastError();
  }
  FUN_004395fb(lpThreadId);
  if (DVar1 != 0) {
    FUN_00439576(DVar1);
  }
  return (HANDLE)0xffffffff;
}


// ==== FUN_00438113 @ 00438113 size=116

undefined4 FUN_00438113(LPVOID param_1)

{
  BOOL BVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004426c8;
  puStack_10 = &LAB_00439ae0;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BVar1 = TlsSetValue(DAT_004473f0,param_1);
  if (BVar1 == 0) {
    __amsg_exit(0x10);
  }
  if (PTR_FUN_0044726c != (undefined *)0x0) {
    (*(code *)PTR_FUN_0044726c)();
  }
  local_8 = 0;
  (**(code **)((int)param_1 + 0x48))(*(undefined4 *)((int)param_1 + 0x4c));
  FUN_004381a6();
  ExceptionList = local_14;
  return 0;
}


// ==== FUN_004381a6 @ 004381a6 size=61

void FUN_004381a6(void)

{
  DWORD *pDVar1;
  
  if (PTR_FUN_00447270 != (undefined *)0x0) {
    (*(code *)PTR_FUN_00447270)();
  }
  pDVar1 = FUN_004396aa();
  if (pDVar1 == (DWORD *)0x0) {
    __amsg_exit(0x10);
  }
  if ((HANDLE)pDVar1[1] != (HANDLE)0xffffffff) {
    CloseHandle((HANDLE)pDVar1[1]);
  }
  FUN_00439711(pDVar1);
                    /* WARNING: Subroutine does not return */
  ExitThread(0);
}


// ==== FUN_004381e5 @ 004381e5 size=82

int __cdecl FUN_004381e5(undefined1 *param_1,byte *param_2)

{
  int iVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  iVar1 = FUN_00439cd0((int *)&local_24,param_2,(undefined4 *)&stack0x0000000c);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_00439bb8(0,(int *)&local_24);
  }
  else {
    *local_24 = 0;
  }
  return iVar1;
}


// ==== FUN_00438237 @ 00438237 size=45

void FUN_00438237(undefined *UNRECOVERED_JUMPTABLE)

{
                    /* WARNING: Load size is inaccurate */
  ExceptionList = *ExceptionList;
                    /* WARNING: Could not recover jumptable at 0x00438262. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


// ==== FUN_0043826b @ 0043826b size=7

void FUN_0043826b(undefined4 param_1,undefined *UNRECOVERED_JUMPTABLE)

{
  LOCK();
  UNLOCK();
                    /* WARNING: Could not recover jumptable at 0x00438270. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


// ==== FUN_00438272 @ 00438272 size=7

void FUN_00438272(undefined4 param_1,undefined *UNRECOVERED_JUMPTABLE)

{
  LOCK();
  UNLOCK();
                    /* WARNING: Could not recover jumptable at 0x00438277. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)UNRECOVERED_JUMPTABLE)();
  return;
}


// ==== FUN_00438279 @ 00438279 size=79

void FUN_00438279(PVOID param_1,PEXCEPTION_RECORD param_2)

{
  void *pvVar1;
  
  pvVar1 = ExceptionList;
  RtlUnwind(param_1,(PVOID)0x4382a1,param_2,(PVOID)0x0);
  param_2->ExceptionFlags = param_2->ExceptionFlags & 0xfffffffd;
  *(void **)pvVar1 = ExceptionList;
  ExceptionList = pvVar1;
  return;
}


// ==== FUN_004382c8 @ 004382c8 size=54

undefined4 __cdecl
FUN_004382c8(PEXCEPTION_RECORD param_1,PVOID param_2,DWORD param_3,undefined4 param_4)

{
  int *in_EAX;
  undefined4 uVar1;
  
  uVar1 = FUN_0043a4da(param_1,param_2,param_3,param_4,in_EAX,0,(PVOID)0x0,'\0');
  return uVar1;
}


// ==== FUN_004382fe @ 004382fe size=84

undefined4 __cdecl
FUN_004382fe(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  void *local_18;
  code *local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_10 = param_2;
  local_14 = FUN_00438352;
  local_8 = param_4 + 1;
  local_c = param_1;
  local_18 = ExceptionList;
  ExceptionList = &local_18;
  uVar1 = __CallSettingFrame_12(param_3,param_1,param_5);
  ExceptionList = local_18;
  return uVar1;
}


// ==== FUN_00438352 @ 00438352 size=37

void __cdecl FUN_00438352(PEXCEPTION_RECORD param_1,PVOID param_2,DWORD param_3)

{
  FUN_0043a4da(param_1,*(PVOID *)((int)param_2 + 0xc),param_3,0,*(int **)((int)param_2 + 8),
               *(int *)((int)param_2 + 0x10),param_2,'\0');
  return;
}


