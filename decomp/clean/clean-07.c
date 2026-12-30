```c
// ==== UtilityTransform @ 0040e490 size=111

void __fastcall UtilityTransform(int param_1)
{
  int iVar1;
  int local_10;
  int local_c;
  int local_8;
  int local_4;

  iVar1 = FUN_00436cd0(*(void **)(param_1 + 0x10), &local_10);
  if (iVar1 != 0) {
    local_4 = local_4 + *(int *)(param_1 + 0x39c);
    local_c = local_c + *(int *)(param_1 + 0x39c);
    iVar1 = (**(code **)(*DAT_00448fb4 + 0x34))
                      (local_10, local_c, local_8 - local_10, local_4 - local_c);
    if (iVar1 != 0) {
      FUN_00436b50(*(void **)(param_1 + 0x10), 0, 0xffff, *(uint *)(param_1 + 0x37c));
    }
  }
  return;
}

// ==== UtilityScale @ 0040e500 size=50

void __fastcall UtilityScale(int param_1)
{
  int iVar1;
  int local_10[4];

  iVar1 = FUN_00436cd0(*(void **)(param_1 + 0x14), local_10);
  if (iVar1 != 0) {
    FUN_00436b50(*(void **)(param_1 + 0x14), 0, 0xffff, *(uint *)(param_1 + 0x37c));
  }
  return;
}

// ==== UtilityOffset @ 0040e540 size=86

void __fastcall UtilityOffset(int param_1)
{
  int iVar1;

  iVar1 = (**(code **)(*DAT_00448fb4 + 0x34))
                    (*(undefined4 *)(param_1 + 0x18), *(undefined4 *)(param_1 + 0x1c),
                     (int)*(short *)(*DAT_004495c0 + 0x3e4), (int)*(short *)(*DAT_004495c0 + 0x3e6));
  if (iVar1 != 0) {
    FUN_0042f020(DAT_0044b9fc, *(int *)(param_1 + 0x20), *(int *)(param_1 + 0x18),
                 *(int *)(param_1 + 0x1c) - *(int *)(param_1 + 0x39c), 0x21);
  }
  return;
}

// ==== UtilityCompare @ 0040e5a0 size=77

void __fastcall UtilityCompare(int param_1)
{
  FUN_0042f020(DAT_0044b9fc, *(int *)(param_1 + 0x20),
               *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30 +
               *(int *)(param_1 + 0x18),
               *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18 +
               *(int *)(param_1 + 0x1c), 0x21);
  return;
}

// ==== UtilitySelect @ 0040e5f0 size=124

int UtilitySelect(int param_1)
{
  int iVar1;
  uint local_4;

  if (param_1 < 500) {
    iVar1 = param_1 * 0xff;
    param_1._0_1_ = 0xff;
    local_4 = (uint)(byte)(((char)(iVar1 / 500) + (char)(iVar1 >> 0x1f)) -
                          (char)((longlong)iVar1 * 0x10624dd3 >> 0x3f));
  }
  else {
    local_4 = 0xff;
    iVar1 = (1000 - param_1) * 0xff;
    param_1._0_1_ =
         ((char)(iVar1 / 500) + (char)(iVar1 >> 0x1f)) -
         (char)((longlong)iVar1 * 0x10624dd3 >> 0x3f);
  }
  return ((uint)((byte)param_1 & 0xf8) << 5 | local_4 & 0xfc) << 3;
}

// ==== UtilityBlockCopy @ 0040e670 size=298

void __fastcall UtilityBlockCopy(int *param_1)
{
  int iVar1;

  if ((undefined4 *)param_1[4] != (undefined4 *)0x0) {
    FUN_004366f0((undefined4 *)param_1[4]);
    FUN_00429a40(&DAT_00449350, param_1[4], s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe1e);
    param_1[4] = 0;
  }
  if ((undefined4 *)param_1[5] != (undefined4 *)0x0) {
    FUN_004366f0((undefined4 *)param_1[5]);
    FUN_00429a40(&DAT_00449350, param_1[5], s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe24);
    param_1[5] = 0;
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe2b);
    *param_1 = 0;
  }
  FUN_00406d30();
  if (param_1[3] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[3], s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe33);
    param_1[3] = 0;
  }
  if (param_1[2] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[2], s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe3a);
    param_1[2] = 0;
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[1], s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c, 0xe41);
    param_1[1] = 0;
  }
  iVar1 = 0x25;
  do {
    FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x28);
  iVar1 = 0x47;
  do {
    FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x52);
  iVar1 = 0x52;
  do {
    FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x59);
  return;
}

// ==== InitMemoryAllocator @ 0040e7b0 size=16

void InitMemoryAllocator(void)
{
  FUN_00429400(&DAT_00449350, 0x800000);
  return;
}

// ==== InitGlobalState @ 0040e830 size=10

void InitGlobalState(void)
{
  ClearGlobalState(&DAT_00449250);
  return;
}

// ==== AppMain @ 0040e860 size=54

undefined4 AppMain(HINSTANCE hInstance)
{
  uint uVar1;

  uVar1 = InitApplication(&DAT_00449250, hInstance, s_Big_Brother_Brasil_00444398,
                          s_Big_Brother_Brasil_00444398);
  if (uVar1 != 0) {
    FUN_0040f270();
  }
  FUN_0040fa10();
  return 0;
}

// ==== ClearGlobalState @ 0040e8a0 size=21

undefined4 __fastcall ClearGlobalState(undefined4 param_1)
{
  int iVar1;
  unsigned int *puVar2;

  puVar2 = &DAT_00448fb8;
  for (iVar1 = 0xa6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return param_1;
}

// ==== InitApplication @ 0040e8c0 size=322

uint __thiscall InitApplication(void *this, HINSTANCE hInstance, char *param_2, char *param_3)
{
  char cVar1;
  DWORD DVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;

  DAT_004491b8 = hInstance;
  uVar3 = 0xffffffff;
  do {
    pcVar6 = param_2;
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar6 = param_2 + 1;
    cVar1 = *param_2;
    param_2 = pcVar6;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  pcVar6 = pcVar6 + -uVar3;
  pcVar7 = (char *)this;
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar3 = 0xffffffff;
  do {
    pcVar6 = param_3;
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar6 = param_3 + 1;
    cVar1 = *param_3;
    param_3 = pcVar6;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  pcVar6 = pcVar6 + -uVar3;
  pcVar7 = (char *)((int)this + 0x80);
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  DVar2 = GetModuleFileNameA((HMODULE)0x0, (LPSTR)&DAT_00448fb8, 0x100);
  if (DVar2 == 0) {
    DVar2 = GetLastError();
    uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_APP_BBB_main_cpp_004443b8, 0x62, 4, DVar2);
    return uVar3;
  }
  uVar3 = 0xffffffff;
  pcVar6 = (char *)&DAT_00448fb8;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  for (iVar5 = ~uVar3 - 2; (0 < iVar5 && (*(char *)((int)&DAT_00448fb8 + iVar5) != '\\'));
       iVar5 = iVar5 + -1) {
  }
  *(undefined1 *)((int)&DAT_00448fb8 + iVar5) = 0;
  FUN_004381e5(&DAT_004490b8, (byte *)s__s_BBB_DAT_004443ac);
  iVar5 = FUN_00423fe0();
  if (iVar5 == 0) {
    return 0;
  }
  iVar5 = RegisterWindowClass();
  if (iVar5 == 0) {
    return 0;
  }
  iVar5 = FUN_0040ead0((LPCSTR)this);
  if (iVar5 == 0) {
    return 0;
  }
  SetFocus(DAT_004491bc);
  ShowWindow(DAT_004491bc, 1);
  UpdateWindow(DAT_004491bc);
  ShowCursor(0);
  iVar5 = FUN_0040eb30();
  return (uint)(iVar5 != 0);
}

// ==== RegisterWindowClass @ 0040ea10 size=181

undefined4 RegisterWindowClass(void)
{
  ATOM AVar1;
  DWORD DVar2;
  undefined4 uVar3;
  int iVar4;
  WNDCLASSEXA *pWVar5;
  WNDCLASSEXA local_30;

  pWVar5 = &local_30;
  for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
    pWVar5->cbSize = 0;
    pWVar5 = (WNDCLASSEXA *)&pWVar5->style;
  }
  local_30.cbSize = 0x30;
  local_30.style = 3;
  local_30.lpfnWndProc = FUN_0040fe50;
  local_30.hInstance = DAT_004491b8;
  local_30.hIcon = LoadIconA(DAT_004491b8, (LPCSTR)0x96);
  local_30.hIconSm = LoadIconA(DAT_004491b8, (LPCSTR)0x97);
  local_30.hCursor = LoadCursorA((HINSTANCE)0x0, (LPCSTR)0x7f00);
  local_30.hbrBackground = (HBRUSH)GetStockObject(5);
  AVar1 = RegisterClassExA(&local_30);
  if (AVar1 == 0) {
    DVar2 = GetLastError();
    uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_APP_BBB_main_cpp_004443b8, 0x9a, 1, DVar2);
    return uVar3;
  }
  return 1;
}
```