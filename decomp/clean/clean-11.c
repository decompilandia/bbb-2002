```c
// ==== Unknown_00412420 @ 00412420 size=348
void __thiscall Unknown_00412420(void *this, uint32_t param_1)
{
  int iVar1;

  switch (param_1) {
  case 0:
    *(uint32_t *)((int)this + 0xa00) = 1;
    FUN_004035b0(DAT_004495b0, 0x13, 100);
    return;
  case 1:
    DAT_004491dc._0_2_ = 1;
    DAT_0044921c = 1;
  case 0x12:
    *(uint32_t *)((int)this + 0xa00) = 0xff;
    DAT_004491e4 = 5;
    FUN_004035b0(DAT_004495b0, 0x13, 100);
  default:
    return;
  case 2:
    FUN_004381e5(&DAT_0044bb40, (byte *)s__s_MANUAL_004444d0);
    ShowWindow(DAT_004491bc, 6);
    ShellExecuteA(DAT_004491bc, &DAT_004444c0, s_BBB_HTM_004444c8, (LPCSTR)0x0, &DAT_0044bb40, 3);
    FUN_004035b0(DAT_004495b0, 0x13, 100);
    return;
  case 3:
    *(uint32_t *)((int)this + 0xa00) = 2;
    FUN_00416b60(DAT_004495a8);
    FUN_004035b0(DAT_004495b0, 0x13, 100);
    return;
  case 4:
    *(uint32_t *)((int)this + 0xa00) = 4;
    FUN_004035b0(DAT_004495b0, 0x13, 100);
    return;
  case 5:
  case 0x13:
    *(uint32_t *)((int)this + 0xa00) = 0;
    FUN_004035b0(DAT_004495b0, 0x13, 100);
    return;
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    DAT_004491dc._0_2_ = (short)param_1 + -5;
    iVar1 = *DAT_004495c0;
    FUN_00412290(this, (int)*(short *)(iVar1 + 0x40), (int)*(short *)(iVar1 + 0x42),
                 (int)*(short *)(iVar1 + 0x44), (int)*(short *)(iVar1 + 0x46));
    FUN_004035b0(DAT_004495b0, 0x17, 100);
    return;
  }
}

// ==== Unknown_00412950 @ 00412950 size=253
void __thiscall Unknown_00412950(void *this, int param_1)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;

  if (5 < param_1) {
    if (param_1 < 0x12) {
      DAT_004491dc._2_2_ = (short)param_1 + -5;
      iVar5 = *DAT_004495c0;
      FUN_00412290(this, (int)*(short *)(iVar5 + 0x40), (int)*(short *)(iVar5 + 0x42),
                   (int)*(short *)(iVar5 + 0x44), (int)*(short *)(iVar5 + 0x46));
      FUN_0042adf0(DAT_00449590, 0x15, 3, 0);
      uVar1 = FUN_0042abc0(DAT_00449590, 0x15, 0x12);
      uVar2 = FUN_0042abc0(DAT_00449590, 0x15, 0x11);
      uVar3 = FUN_0042abc0(DAT_00449590, 0x15, 0x10);
      uVar4 = FUN_0042abc0(DAT_00449590, 0x15, 0xf);
      FUN_00412290(this, uVar4, uVar3, uVar2, uVar1);
      FUN_004035b0(DAT_004495b0, 0x17, 100);
    } else if (param_1 == 0x15) {
      iVar5 = 6;
      do {
        FUN_0042adf0(DAT_00449590, iVar5, 4, 1);
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x12);
      FUN_0042adf0(DAT_00449590, 0x15, 4, 1);
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0, 0x13, 100);
      return;
    }
  }
  return;
}

// ==== Unknown_00412a50 @ 00412a50 size=344
void __thiscall Unknown_00412a50(void *this, int param_1)
{
  int iVar1;
  longlong lVar2;

  if (5 < param_1) {
    if (param_1 < 0x12) {
      *(int *)((int)this + param_1 * 4 + 0x11c) = *(int *)((int)this + param_1 * 4 + 0x11c) + 1;
      *(uint32_t *)((int)this + 0x170) = 1;
      *(int *)((int)this + 0x164) = *(int *)((int)this + 0x164) + -1;
      lVar2 = FUN_0042b660(DAT_0044ba00);
      *(int *)((int)this + 0x120) = (int)lVar2;
      *(uint32_t *)((int)this + 0x128) = 10000000;
      *(int *)((int)this + 0x16c) = param_1 + -5;
      *(int *)((int)this + 0x124) = (int)((ulonglong)lVar2 >> 0x20);
      *(uint32_t *)((int)this + 300) = 0;
      *(uint32_t *)((int)this + 0x174) = 1;
      iVar1 = 6;
      do {
        FUN_0042adf0(DAT_00449590, iVar1, 3, 3);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x12);
      iVar1 = *DAT_004495c0;
      FUN_00412290(this, (int)*(short *)(iVar1 + 0x118), (int)*(short *)(iVar1 + 0x11a),
                   (int)*(short *)(iVar1 + 0x11c), (int)*(short *)(iVar1 + 0x11e));
      iVar1 = *DAT_004495c0;
      FUN_00412290(this, (int)*(short *)(iVar1 + 0xf8), (int)*(short *)(iVar1 + 0xfa),
                   (int)*(short *)(iVar1 + 0x1a0), (int)*(short *)(iVar1 + 0x1a2));
      FUN_004035b0(DAT_004495b0, 0x17, 100);
    } else if (param_1 == 0x16) {
      iVar1 = 6;
      do {
        FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x12);
      FUN_0042adf0(DAT_00449590, 0x16, 4, 1);
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0, 0x13, 100);
      return;
    }
  }
  return;
}

// ==== Unknown_00412bb0 @ 00412bb0 size=220
void __thiscall Unknown_00412bb0(void *this, int param_1)
{
  int iVar1;

  if (param_1 != 0x17) {
    return;
  }
  FUN_0042adf0(DAT_00449590, 0x17, 4, 1);
  if (*(int *)((int)this + 0x188) == 2) {
    if ((&DAT_004491cc)[DAT_004491dc & 0xffff] != '\0') {
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0, 0x13, 100);
      return;
    }
    *(uint32_t *)((int)this + 0x9fc) = 0xff;
    *(uint32_t *)((int)this + 0xa00) = 3;
    DAT_004491e4 = 4;
  } else {
    DAT_004491e4 = 4;
    *(uint32_t *)((int)this + 0x9fc) = 0xff;
    *(uint32_t *)((int)this + 0xa00) = 3;
    if (*(uint *)((int)this + *(int *)((int)this + 0x18c) * 4 + 0x19c) == (DAT_004491dc & 0xffff)) {
      iVar1 = 0x25;
      goto LAB_00412c2d;
    }
  }
  iVar1 = 0x26;
LAB_00412c2d:
  FUN_004035b0(DAT_004495b0, iVar1, 100);
  FUN_004035b0(DAT_004495b0, 0x13, 100);
  return;
}

// ==== Unknown_00412c90 @ 00412c90 size=239
void __fastcall Unknown_00412c90(int param_1)
{
  int iVar1;

  if (*(int *)(param_1 + 0x9fc) == 0) {
    iVar1 = 0;
    do {
      FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
  } else if (*(int *)(param_1 + 0x9fc) == 1) {
    iVar1 = 6;
    do {
      FUN_0042adf0(DAT_00449590, iVar1, 4, 1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
  }
  if (*(int *)(param_1 + 0xa00) == 0) {
    iVar1 = 0;
    do {
      FUN_0042adf0(DAT_00449590, iVar1, 4, 0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
    iVar1 = FUN_00421720(DAT_004495c8);
    if (iVar1 != 0) {
      FUN_0042adf0(DAT_00449590, 1, 3, 0);
      return;
    }
    FUN_0042adf0(DAT_00449590, 1, 3, 3);
  } else if (*(int *)(param_1 + 0xa00) == 1) {
    iVar1 = 6;
    do {
      FUN_0042adf0(DAT_00449590, iVar1, 4, 0);
      FUN_0042adf0(DAT_00449590, iVar1, 3, 0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
    FUN_0042af80(DAT_00449590, (DAT_004491dc & 0xffff) + 5);
    return;
  }
  return;
}

// ==== Unknown_00412d80 @ 00412d80 size=3074
void __fastcall Unknown_00412d80(void *param_1)
{
  /* body unchanged (truncated in source provided); renamed entry point only */
}
```