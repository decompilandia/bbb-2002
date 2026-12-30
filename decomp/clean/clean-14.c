```c
// ==== Menu_GetValue0 @ 00419e30 size=55
// Adds param_1 to menu value 0, clamped to [0, 1000000].
void __thiscall Menu_GetValue0(void *this, int param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x1fc) + param_1;
  *(int *)((int)this + 0x1fc) = iVar1;
  if (iVar1 < 0) {
    *(int *)((int)this + 0x1fc) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(int *)((int)this + 0x1fc) = 1000000;
  }
  return;
}

// ==== Menu_GetValue1 @ 00419e70 size=55
// Adds param_1 to menu value 1, clamped to [0, 1000000].
void __thiscall Menu_GetValue1(void *this, int param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x200) + param_1;
  *(int *)((int)this + 0x200) = iVar1;
  if (iVar1 < 0) {
    *(int *)((int)this + 0x200) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(int *)((int)this + 0x200) = 1000000;
  }
  return;
}

// ==== Menu_GetValue2 @ 00419eb0 size=55
// Adds param_1 to menu value 2, clamped to [0, 1000000].
void __thiscall Menu_GetValue2(void *this, int param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x204) + param_1;
  *(int *)((int)this + 0x204) = iVar1;
  if (iVar1 < 0) {
    *(int *)((int)this + 0x204) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(int *)((int)this + 0x204) = 1000000;
  }
  return;
}

// ==== Menu_GetValue3 @ 00419ef0 size=55
// Adds param_1 to menu value 3, clamped to [0, 1000000].
void __thiscall Menu_GetValue3(void *this, int param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x208) + param_1;
  *(int *)((int)this + 0x208) = iVar1;
  if (iVar1 < 0) {
    *(int *)((int)this + 0x208) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(int *)((int)this + 0x208) = 1000000;
  }
  return;
}

// ==== Menu_GetValue4 @ 00419f30 size=55
// Adds param_1 to menu value 4, clamped to [0, 1000000].
void __thiscall Menu_GetValue4(void *this, int param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x20c) + param_1;
  *(int *)((int)this + 0x20c) = iVar1;
  if (iVar1 < 0) {
    *(int *)((int)this + 0x20c) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(int *)((int)this + 0x20c) = 1000000;
  }
  return;
}

// ==== Menu_Animate @ 00419f70 size=287
// Animates a menu entry by param_1, clamping to [param_3, param_4].
int __thiscall Menu_Animate(void *this, int param_1, int param_2, int param_3, int param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = *(int *)((int)this + param_2 * 4 + 0x128);
  iVar3 = param_1 + iVar1;
  *(int *)((int)this + param_2 * 4 + 0x128) = iVar3;
  if ((iVar3 < param_3) || (param_4 < iVar3)) {
    *(int *)((int)this + param_2 * 4 + 0x128) = param_3;
    param_3 = param_4;
  }
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + param_2 * 4);
  *(int *)(iVar3 + 0x128 + (uint)*(ushort *)((int)this + 10) * 4) =
      *(int *)((int)this + param_2 * 4 + 0x128);
  iVar2 = *(int *)((int)this + param_2 * 4 + 0x128);
  if (iVar1 < 800000) {
    if (799999 < iVar2) {
      *(int *)((int)this + 500) = 0;
      *(int *)(iVar3 + 500) = 0;
      FUN_004011c0(DAT_004495bc, *(ushort *)((int)this + 10), (ushort)param_2);
    }
  }
  else if (iVar2 < 800000) {
    *(int *)((int)this + param_2 * 4 + 0x15c) =
        *(int *)((int)this + param_2 * 4 + 0x15c) + *(int *)(*DAT_004495c0 + 0x4bc);
    *(int *)((int)this + 500) = 0;
    *(int *)(iVar3 + 500) = 0;
    FUN_0041fdd0(1, *(short *)((int)this + 10));
    FUN_0041fdd0(1, (ushort)param_2);
    return *(int *)((int)this + param_2 * 4 + 0x128) - iVar1;
  }
  if ((199999 < iVar1) && (*(int *)((int)this + param_2 * 4 + 0x128) < 200000)) {
    *(int *)((int)this + param_2 * 4 + 0x15c) =
        *(int *)((int)this + param_2 * 4 + 0x15c) + *(int *)(*DAT_004495c0 + 0x4bc);
  }
  return *(int *)((int)this + param_2 * 4 + 0x128) - iVar1;
}

// ==== Menu_Finalize @ 0041a090 size=294
// Finalizes menu animation and propagates values.
void __thiscall Menu_Finalize(void *this, int param_1)
{
  void *this_00;
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  uVar1 = (uint)*(ushort *)((int)this + 0x254);
  this_00 = *(void **)(*(int *)(DAT_0044958c + 0x40) + uVar1 * 4);
  if (param_1 == 0) {
    iVar3 = *(int *)((int)this + uVar1 * 4 + 0x128);
    if (iVar3 < 200000) {
      iVar2 = *(int *)((int)this + 0x234);
      iVar4 = 199999;
      iVar3 = 0;
      goto LAB_0041a108;
    }
    if (iVar3 < 800000) {
      iVar2 = *(int *)((int)this + 0x234);
      iVar4 = 799999;
      iVar3 = 200000;
      goto LAB_0041a108;
    }
    iVar3 = 800000;
  }
  else {
    iVar3 = 0;
  }
  iVar4 = 1000000;
  iVar2 = *(int *)((int)this + 0x234);
LAB_0041a108:
  iVar3 = Menu_Animate(this, iVar2, uVar1, iVar3, iVar4);
  iVar3 = *(int *)((int)this + 0x230) + iVar3;
  *(int *)((int)this + 0x230) = iVar3;
  *(int *)((int)this_00 + 0x230) = iVar3;
  Menu_GetValue0(this, *(int *)((int)this + 0x238));
  Menu_GetValue1(this, *(int *)((int)this + 0x23c));
  Menu_GetValue2(this, *(int *)((int)this + 0x240));
  Menu_GetValue3(this, *(int *)((int)this + 0x244));
  Menu_GetValue4(this, *(int *)((int)this + 0x248));
  Menu_GetValue0(this_00, *(int *)((int)this_00 + 0x238));
  Menu_GetValue1(this_00, *(int *)((int)this_00 + 0x23c));
  Menu_GetValue2(this_00, *(int *)((int)this_00 + 0x240));
  Menu_GetValue3(this_00, *(int *)((int)this_00 + 0x244));
  Menu_GetValue4(this_00, *(int *)((int)this_00 + 0x248));
  return;
}

// ==== ScaleCombatValueClamped @ 0041a1c0 size=70
// Scales *param_1 by 1000000/param_2 and clamps to [-1000, 1000].
void ScaleCombatValueClamped(int *param_1, int param_2)
{
  int iVar1;

  iVar1 = (*param_1 * 1000000) / param_2;
  *param_1 = iVar1;
  if (iVar1 < 0) {
    if (-1000 < iVar1) {
      *param_1 = -1000;
      return;
    }
  }
  else if (iVar1 < 1000) {
    *param_1 = 1000;
  }
  return;
}

// ==== InitMeleeAttackState13 @ 0041a210 size=552
// Initializes melee attack state 13.
void __fastcall InitMeleeAttackState13(int *param_1)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;

  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(ushort *)((int)param_1 + 0xe) = 0xd;
  iVar5 = *(int *)(*DAT_004495c0 + 0xc80);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar5;
  param_1[0x8a] = iVar5;
  uVar4 = FUN_004215e0(DAT_004495cc);
  param_1[0x87] = uVar4;
  iVar5 = FUN_004214c0(DAT_004495cc, uVar4, -1);
  param_1[0x86] = iVar5;
  param_1[0x89] = 0;
  param_1[0x88] = -5 - ((int)(param_1[0x8a] + (param_1[0x8a] >> 0x1f & 3U)) >> 2);
  *(int *)(iVar2 + 0x250) = param_1[0x94];
  piVar1 = param_1 + 0x8d;
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  iVar5 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x7ec),
                       (int)*(short *)(*DAT_004495c0 + 0x7ee));
  *piVar1 = iVar5;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  param_1[0x92] = 0;
  iVar5 = param_1[0x2a];
  if (param_1[0x2a] <= *(int *)(iVar2 + 0xa8)) {
    iVar5 = *(int *)(iVar2 + 0xa8);
  }
  ScaleCombatValueClamped(piVar1, iVar5);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x2a] = param_1[0x2a] + *(int *)(*DAT_004495c0 + 3000);
  iVar5 = *(int *)(*DAT_004495c0 + 3000);
  *(int *)(iVar2 + 0x230) = 0;
  *(int *)(iVar2 + 0xa8) = *(int *)(iVar2 + 0xa8) + iVar5;
  *(int *)(iVar2 + 0x234) = *piVar1;
  *(int *)(iVar2 + 0x238) = 0;
  *(int *)(iVar2 + 0x23c) = 0;
  *(int *)(iVar2 + 0x240) = 0;
  *(int *)(iVar2 + 0x244) = 0;
  *(int *)(iVar2 + 0x248) = 0;
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xaf0);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xaf2);
  iVar3 = *(int *)(iVar5 + 0x14);
  ScaleCombatValueClamped(param_1 + 0x93, iVar3);
  ScaleCombatValueClamped((int *)(iVar2 + 0x24c), iVar3);
  *(int *)(iVar5 + 0x14) = *(int *)(iVar5 + 0x14) + *(int *)(*DAT_004495c0 + 3000);
  (**(code **)(*param_1 + 0x50))(0, 4);
  FUN_004210a0(param_1, (uint)(6 < *(ushort *)((int)param_1 + 10)), (short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}

// ==== UpdateMeleeAttackState13 @ 0041a440 size=389
// Updates melee attack state 13.
undefined4 __fastcall UpdateMeleeAttackState13(int *param_1)
{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;

  Menu_Finalize(param_1, 0);
  iVar4 = param_1[0x8a];
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar4 + -1;
  piVar2[0x8a] = iVar4 + -1;
  iVar4 = param_1[0x8a];
  if (iVar4 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar2 + 0x12) = *(byte *)((int)piVar2 + 0x12) | 1;
    return 0;
  }
  iVar3 = param_1[0x8b];
  if (iVar3 == 0) {
    if (5 < param_1[0x88]) {
      return 1;
    }
    piVar2[0x88] = -5 - iVar4 / 3;
    piVar2[0x87] = param_1[0x87];
    iVar4 = FUN_004214c0(DAT_004495cc, param_1[0x87], -1);
    piVar2[0x86] = iVar4;
    piVar2[0x89] = 0;
  }
  else {
    if (iVar3 == 1) {
      if (5 < piVar2[0x88]) {
        return 1;
      }
      param_1[0x88] = -5 - iVar4 / 2;
      iVar4 = FUN_004214c0(DAT_004495cc, param_1[0x87], -1);
      param_1[0x86] = iVar4;
      (**(code **)(*param_1 + 0x50))(0, 4);
      uVar1 = *(ushort *)((int)param_1 + 10);
      uVar5 = *(ushort *)(param_1 + 0x95);
      goto LAB_0041a5b0;
    }
    if (iVar3 != 2) {
      return 1;
    }
    if (5 < param_1[0x88]) {
      return 1;
    }
    piVar2[0x88] = -5 - iVar4;
    iVar4 = FUN_004214c0(DAT_004495cc, param_1[0x87], -1);
    piVar2[0x86] = iVar4;
  }
  (**(code **)(*piVar2 + 0x50))(0, 4);
  uVar1 = *(ushort *)(param_1 + 0x95);
  uVar5 = uVar1;
LAB_0041a5b0:
  FUN_004210a0(param_1, (uint)(6 < uVar1), uVar5);
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}

// ==== InitAttackState14 @ 0041a5d0 size=687
// Initializes attack state 14.
void __fastcall InitAttackState14(int *param_1)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_4;

  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(ushort *)((int)param_1 + 0xe) = 0xe;
  iVar4 = *(int *)(*DAT_004495c0 + 0xc84);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x87] = 3;
  iVar4 = FUN_004214c0(DAT_004495cc, 3, -1);
  param_1[0x86] = iVar4;
  param_1[0x89] = 0;
  piVar1 = param_1 + 0x8d;
  iVar4 = param_1[0x94] * -3;
  param_1[0x88] = (int)(iVar4 + (iVar4 >> 0x1f & 3U)) >> 2;
  *(int *)(iVar2 + 0x250) = param_1[0x94];
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  iVar4 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x7f0),
                       (int)*(short *)(*DAT_004495c0 + 0x7f2));
  *piVar1 = iVar4;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  iVar4 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x7f4),
                       (int)*(short *)(*DAT_004495c0 + 0x7f6));
  param_1[0x91] = iVar4;
  param_1[0x92] = 0;
  local_4 = param_1[0x2b];
  if (param_1[0x2b] <= *(int *)(iVar2 + 0xac)) {
    local_4 = *(int *)(iVar2 + 0xac);
  }
  ScaleCombatValueClamped(piVar1, local_4);
  ScaleCombatValueClamped(param_1 + 0x91, local_4);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  param_1[0x2b] = param_1[0x2b] + *(int *)(*DAT_004495c0 + 0xbbc);
  *(int *)(iVar2 + 0x230) = 0;
  iVar4 = *piVar1;
  *(int *)(iVar2 + 0x238) = 0;
  *(int *)(iVar2 + 0x234) = iVar4;
  *(int *)(iVar2 + 0x23c) = 0;
  *(int *)(iVar2 + 0x240) = 0;
  piVar1 = (int *)(iVar2 + 0x244);
  iVar4 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x7f8),
                       (int)*(short *)(*DAT_004495c0 + 0x7fa));
  *piVar1 = iVar4;
  *(int *)(iVar2 + 0x248) = 0;
  ScaleCombatValueClamped(piVar1, local_4);
  *piVar1 = *piVar1 / *(int *)(iVar2 + 0x250);
  *(int *)(iVar2 + 0xac) = *(int *)(iVar2 + 0xac) + *(int *)(*DAT_004495c0 + 0xbbc);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xaf4);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xaf6);
  iVar3 = *(int *)(iVar4 + 0x18);
  ScaleCombatValueClamped(param_1 + 0x93, iVar3);
  ScaleCombatValueClamped((int *)(iVar2 + 0x24c), iVar3);
  *(int *)(iVar4 + 0x18) = *(int *)(iVar4 + 0x18) + *(int *)(*DAT_004495c0 + 0xbbc);
  (**(code **)(*param_1 + 0x50))(0, 4);
  FUN_004210a0(param_1, (uint)(6 < *(ushort *)((int)param_1 + 10)), (short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}

// ==== UpdateAttackState14 @ 0041a880 size=297
// Updates attack state 14.
undefined4 __fastcall UpdateAttackState14(int *param_1)
{
  int *piVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;

  Menu_Finalize(param_1, 0);
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  iVar2 = param_1[0x8a];
  param_1[0x8a] = iVar2 + -1;
  piVar1[0x8a] = iVar2 + -1;
  if (param_1[0x8a] < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    return 0;
  }
  if (param_1[0x8b] == 0) {
    if (param_1[0x94] >> 1 < param_1[0x8a]) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0, 4);
    uVar4 = *(ushort *)(param_1 + 0x95);
    uVar3 = (uint)(6 < *(ushort *)((int)param_1 + 10));
    goto LAB_0041a994;
  }
  if (param_1[0x8b] != 1) {
    return 1;
  }
  if (param_1[0x88] != 0) {
    return 1;
  }
  (**(code **)(*param_1 + 0x50))(0, 5);
  (**(code **)(*piVar1 + 0x50))(0, 5);
  uVar4 = *(ushort *)((int)param_1 + 10);
  if (uVar4 < 7) {
    if (*(ushort *)(param_1 + 0x95) < 7) {
      uVar4 = 0;
      uVar3 = 4;
      goto LAB_0041a994;
    }
    if (6 < uVar4) {
      goto LAB_0041a932;
    }
  }
  else {
LAB_0041a932:
    if (6 < *(ushort *)(param_1 + 0x95)) {
      uVar4 = 0;
      uVar3 = 5;
      goto LAB_0041a994;
    }
  }
  FUN_004210a0(param_1, 3 - (uint)(uVar4 < 7), (short)param_1[0x95]);
  uVar4 = *(ushort *)(param_1 + 0x95);
  uVar3 = 3 - (uVar4 < 7);
LAB_0041a9