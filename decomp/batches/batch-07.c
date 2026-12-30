// ==== FUN_0041a1c0 @ 0041a1c0 size=70

void FUN_0041a1c0(int *param_1,int param_2)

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


// ==== FUN_0041a210 @ 0041a210 size=552

void __fastcall FUN_0041a210(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0xd;
  iVar5 = *(int *)(*DAT_004495c0 + 0xc80);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar5;
  param_1[0x8a] = iVar5;
  uVar4 = FUN_004215e0(DAT_004495cc);
  param_1[0x87] = uVar4;
  iVar5 = FUN_004214c0(DAT_004495cc,uVar4,-1);
  param_1[0x86] = iVar5;
  param_1[0x89] = 0;
  param_1[0x88] = -5 - ((int)(param_1[0x8a] + (param_1[0x8a] >> 0x1f & 3U)) >> 2);
  *(int *)(iVar2 + 0x250) = param_1[0x94];
  piVar1 = param_1 + 0x8d;
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x7ec),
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
  FUN_0041a1c0(piVar1,iVar5);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x2a] = param_1[0x2a] + *(int *)(*DAT_004495c0 + 3000);
  iVar5 = *(int *)(*DAT_004495c0 + 3000);
  *(undefined4 *)(iVar2 + 0x230) = 0;
  *(int *)(iVar2 + 0xa8) = *(int *)(iVar2 + 0xa8) + iVar5;
  *(int *)(iVar2 + 0x234) = *piVar1;
  *(undefined4 *)(iVar2 + 0x238) = 0;
  *(undefined4 *)(iVar2 + 0x23c) = 0;
  *(undefined4 *)(iVar2 + 0x240) = 0;
  *(undefined4 *)(iVar2 + 0x244) = 0;
  *(undefined4 *)(iVar2 + 0x248) = 0;
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xaf0);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xaf2);
  iVar3 = *(int *)(iVar5 + 0x14);
  FUN_0041a1c0(param_1 + 0x93,iVar3);
  FUN_0041a1c0((int *)(iVar2 + 0x24c),iVar3);
  *(int *)(iVar5 + 0x14) = *(int *)(iVar5 + 0x14) + *(int *)(*DAT_004495c0 + 3000);
  (**(code **)(*param_1 + 0x50))(0,4);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041a440 @ 0041a440 size=389

undefined4 __fastcall FUN_0041a440(int *param_1)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  
  FUN_0041a090(param_1,0);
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
    iVar4 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    piVar2[0x86] = iVar4;
    piVar2[0x89] = 0;
  }
  else {
    if (iVar3 == 1) {
      if (5 < piVar2[0x88]) {
        return 1;
      }
      param_1[0x88] = -5 - iVar4 / 2;
      iVar4 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
      param_1[0x86] = iVar4;
      (**(code **)(*param_1 + 0x50))(0,4);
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
    iVar4 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    piVar2[0x86] = iVar4;
  }
  (**(code **)(*piVar2 + 0x50))(0,4);
  uVar1 = *(ushort *)(param_1 + 0x95);
  uVar5 = uVar1;
LAB_0041a5b0:
  FUN_004210a0(param_1,(uint)(6 < uVar1),uVar5);
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041a5d0 @ 0041a5d0 size=687

void __fastcall FUN_0041a5d0(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0xe;
  iVar4 = *(int *)(*DAT_004495c0 + 0xc84);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x87] = 3;
  iVar4 = FUN_004214c0(DAT_004495cc,3,-1);
  param_1[0x86] = iVar4;
  param_1[0x89] = 0;
  piVar1 = param_1 + 0x8d;
  iVar4 = param_1[0x94] * -3;
  param_1[0x88] = (int)(iVar4 + (iVar4 >> 0x1f & 3U)) >> 2;
  *(int *)(iVar2 + 0x250) = param_1[0x94];
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x7f0),
                       (int)*(short *)(*DAT_004495c0 + 0x7f2));
  *piVar1 = iVar4;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x7f4),
                       (int)*(short *)(*DAT_004495c0 + 0x7f6));
  param_1[0x91] = iVar4;
  param_1[0x92] = 0;
  local_4 = param_1[0x2b];
  if (param_1[0x2b] <= *(int *)(iVar2 + 0xac)) {
    local_4 = *(int *)(iVar2 + 0xac);
  }
  FUN_0041a1c0(piVar1,local_4);
  FUN_0041a1c0(param_1 + 0x91,local_4);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  param_1[0x2b] = param_1[0x2b] + *(int *)(*DAT_004495c0 + 0xbbc);
  *(undefined4 *)(iVar2 + 0x230) = 0;
  iVar4 = *piVar1;
  *(undefined4 *)(iVar2 + 0x238) = 0;
  *(int *)(iVar2 + 0x234) = iVar4;
  *(undefined4 *)(iVar2 + 0x23c) = 0;
  *(undefined4 *)(iVar2 + 0x240) = 0;
  piVar1 = (int *)(iVar2 + 0x244);
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x7f8),
                       (int)*(short *)(*DAT_004495c0 + 0x7fa));
  *piVar1 = iVar4;
  *(undefined4 *)(iVar2 + 0x248) = 0;
  FUN_0041a1c0(piVar1,local_4);
  *piVar1 = *piVar1 / *(int *)(iVar2 + 0x250);
  *(int *)(iVar2 + 0xac) = *(int *)(iVar2 + 0xac) + *(int *)(*DAT_004495c0 + 0xbbc);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xaf4);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xaf6);
  iVar3 = *(int *)(iVar4 + 0x18);
  FUN_0041a1c0(param_1 + 0x93,iVar3);
  FUN_0041a1c0((int *)(iVar2 + 0x24c),iVar3);
  *(int *)(iVar4 + 0x18) = *(int *)(iVar4 + 0x18) + *(int *)(*DAT_004495c0 + 0xbbc);
  (**(code **)(*param_1 + 0x50))(0,4);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041a880 @ 0041a880 size=297

undefined4 __fastcall FUN_0041a880(int *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  
  FUN_0041a090(param_1,0);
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
    (**(code **)(*param_1 + 0x50))(0,4);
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
  (**(code **)(*param_1 + 0x50))(0,5);
  (**(code **)(*piVar1 + 0x50))(0,5);
  uVar4 = *(ushort *)((int)param_1 + 10);
  if (uVar4 < 7) {
    if (*(ushort *)(param_1 + 0x95) < 7) {
      uVar4 = 0;
      uVar3 = 4;
      goto LAB_0041a994;
    }
    if (6 < uVar4) goto LAB_0041a932;
  }
  else {
LAB_0041a932:
    if (6 < *(ushort *)(param_1 + 0x95)) {
      uVar4 = 0;
      uVar3 = 5;
      goto LAB_0041a994;
    }
  }
  FUN_004210a0(param_1,3 - (uint)(uVar4 < 7),(short)param_1[0x95]);
  uVar4 = *(ushort *)(param_1 + 0x95);
  uVar3 = 3 - (uVar4 < 7);
LAB_0041a994:
  FUN_004210a0(param_1,uVar3,uVar4);
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041a9b0 @ 0041a9b0 size=814

void __fastcall FUN_0041a9b0(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
  *(undefined2 *)(param_1 + 0xe) = 0xf;
  uVar3 = *(undefined4 *)(*DAT_004495c0 + 0xc90);
  *(undefined4 *)(param_1 + 0x22c) = 0;
  *(undefined4 *)(param_1 + 0x250) = uVar3;
  *(undefined4 *)(param_1 + 0x228) = uVar3;
  *(undefined4 *)(param_1 + 0x21c) = 4;
  iVar4 = FUN_004214c0(DAT_004495cc,4,-1);
  *(int *)(param_1 + 0x218) = iVar4;
  *(undefined4 *)(param_1 + 0x224) = 0;
  *(int *)(param_1 + 0x220) =
       -((int)(*(int *)(param_1 + 0x250) + (*(int *)(param_1 + 0x250) >> 0x1f & 3U)) >> 2);
  *(undefined4 *)(iVar6 + 0x250) = *(undefined4 *)(param_1 + 0x250);
  piVar1 = (int *)(param_1 + 0x234);
  *(undefined4 *)(iVar6 + 0x228) = *(undefined4 *)(param_1 + 0x250);
  *(undefined4 *)(param_1 + 0x230) = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x804),
                       (int)*(short *)(*DAT_004495c0 + 0x806));
  *piVar1 = iVar4;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x810),
                       (int)*(short *)(*DAT_004495c0 + 0x812));
  *(int *)(param_1 + 0x238) = iVar4;
  *(undefined4 *)(param_1 + 0x23c) = 0;
  *(undefined4 *)(param_1 + 0x240) = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x808),
                       (int)*(short *)(*DAT_004495c0 + 0x80a));
  *(int *)(param_1 + 0x244) = iVar4;
  *(undefined4 *)(param_1 + 0x248) = 0;
  iVar4 = *(int *)(iVar6 + 0xb8);
  if (*(int *)(iVar6 + 0xb8) < *(int *)(param_1 + 0xb8)) {
    iVar4 = *(int *)(param_1 + 0xb8);
  }
  FUN_0041a1c0(piVar1,iVar4);
  FUN_0041a1c0((int *)(param_1 + 0x238),iVar4);
  FUN_0041a1c0((int *)(param_1 + 0x244),iVar4);
  *piVar1 = *piVar1 / *(int *)(param_1 + 0x250);
  *(int *)(param_1 + 0x238) = *(int *)(param_1 + 0x238) / *(int *)(param_1 + 0x250);
  *(int *)(param_1 + 0x244) = *(int *)(param_1 + 0x244) / *(int *)(param_1 + 0x250);
  *(int *)(param_1 + 0xb8) = *(int *)(param_1 + 0xb8) + *(int *)(*DAT_004495c0 + 0xbc8);
  *(undefined4 *)(iVar6 + 0x230) = 0;
  piVar2 = (int *)(iVar6 + 0x238);
  *(int *)(iVar6 + 0x234) = *piVar1;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x814),
                       (int)*(short *)(*DAT_004495c0 + 0x816));
  *piVar2 = iVar5;
  *(undefined4 *)(iVar6 + 0x23c) = 0;
  *(undefined4 *)(iVar6 + 0x240) = 0;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x80c),
                       (int)*(short *)(*DAT_004495c0 + 0x80e));
  *(int *)(iVar6 + 0x244) = iVar5;
  *(undefined4 *)(iVar6 + 0x248) = 0;
  FUN_0041a1c0(piVar2,iVar4);
  piVar1 = (int *)(iVar6 + 0x244);
  FUN_0041a1c0(piVar1,iVar4);
  *piVar2 = *piVar2 / *(int *)(iVar6 + 0x250);
  *piVar1 = *piVar1 / *(int *)(iVar6 + 0x250);
  *(int *)(iVar6 + 0xb8) = *(int *)(iVar6 + 0xb8) + *(int *)(*DAT_004495c0 + 0xbc8);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  *(int *)(param_1 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb00);
  *(int *)(iVar6 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb02);
  iVar5 = *(int *)(iVar4 + 0x24);
  FUN_0041a1c0((int *)(param_1 + 0x24c),iVar5);
  FUN_0041a1c0((int *)(iVar6 + 0x24c),iVar5);
  *(int *)(iVar4 + 0x24) = *(int *)(iVar4 + 0x24) + *(int *)(*DAT_004495c0 + 0xbc8);
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xfe;
  *(byte *)(iVar6 + 0x12) = *(byte *)(iVar6 + 0x12) & 0xfe;
  if ((*(short *)(param_1 + 10) == (short)DAT_004491dc) ||
     (*(short *)(param_1 + 0x254) == (short)DAT_004491dc)) {
    iVar4 = 100;
    iVar6 = FUN_00437960(DAT_004495ac,0x27,0x32);
    FUN_004035b0(DAT_004495b0,iVar6,iVar4);
  }
  return;
}


// ==== FUN_0041ace0 @ 0041ace0 size=141

undefined4 __fastcall FUN_0041ace0(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  FUN_0041a090(param_1,0);
  iVar1 = param_1[0x8a];
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar1 + -1;
  piVar2[0x8a] = iVar1 + -1;
  if (param_1[0x8a] < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar2 + 0x12) = *(byte *)((int)piVar2 + 0x12) | 1;
    return 0;
  }
  if ((param_1[0x8b] == 0) && (param_1[0x88] < 6)) {
    (**(code **)(*param_1 + 0x50))(0,6);
    (**(code **)(*piVar2 + 0x50))(0,6);
    param_1[0x8b] = param_1[0x8b] + 1;
  }
  return 1;
}


// ==== FUN_0041ad70 @ 0041ad70 size=983

void __fastcall FUN_0041ad70(int *param_1)

{
  int *piVar1;
  int *piVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x10;
  iVar7 = *(int *)(*DAT_004495c0 + 0xcb0);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar7;
  param_1[0x8a] = iVar7;
  param_1[0x87] = 6;
  iVar6 = FUN_004214c0(DAT_004495cc,6,-1);
  iVar7 = param_1[0x94];
  param_1[0x86] = iVar6;
  param_1[0x89] = 0;
  param_1[0x88] = -iVar7;
  *(int *)(iVar5 + 0x250) = param_1[0x94];
  *(int *)(iVar5 + 0x228) = param_1[0x94];
  iVar6 = FUN_0041b2d0(param_1,CONCAT22((short)((uint)-iVar7 >> 0x10),(short)param_1[0x95]));
  param_1[0x8c] = 0;
  iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x87c),
                       (int)*(short *)(*DAT_004495c0 + 0x87e));
  param_1[0x8d] = iVar7;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x880),
                       (int)*(short *)(*DAT_004495c0 + 0x882));
  param_1[0x91] = iVar7;
  piVar1 = param_1 + 0x92;
  iVar7 = *DAT_004495c0;
  if (iVar6 == 0) {
    iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(iVar7 + 0x88c),(int)*(short *)(iVar7 + 0x88e))
    ;
    *piVar1 = iVar7;
    sVar3 = *(short *)(*DAT_004495c0 + 0x88a);
    sVar4 = *(short *)(*DAT_004495c0 + 0x888);
  }
  else {
    iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(iVar7 + 0x888),(int)*(short *)(iVar7 + 0x88a))
    ;
    *piVar1 = iVar7;
    sVar3 = *(short *)(*DAT_004495c0 + 0x88e);
    sVar4 = *(short *)(*DAT_004495c0 + 0x88c);
  }
  iVar7 = FUN_00437960(DAT_004495ac,(int)sVar4,(int)sVar3);
  *(int *)(iVar5 + 0x248) = iVar7;
  iVar7 = *(int *)(iVar5 + 0xd8);
  if (*(int *)(iVar5 + 0xd8) < param_1[0x36]) {
    iVar7 = param_1[0x36];
  }
  iVar8 = iVar7;
  if (799999 < param_1[*(ushort *)(param_1 + 0x95) + 0x4a]) {
    iVar8 = 1000;
  }
  FUN_0041a1c0(param_1 + 0x8d,iVar8);
  FUN_0041a1c0(param_1 + 0x91,iVar7);
  FUN_0041a1c0(piVar1,iVar7);
  param_1[0x8d] = param_1[0x8d] / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x36] = param_1[0x36] + *(int *)(*DAT_004495c0 + 0xbe8);
  param_1[0x35] = param_1[0x35] + *(int *)(*DAT_004495c0 + 0xbe4);
  *(undefined4 *)(iVar5 + 0x230) = 0;
  iVar8 = param_1[0x8d];
  *(undefined4 *)(iVar5 + 0x238) = 0;
  *(int *)(iVar5 + 0x234) = iVar8;
  *(undefined4 *)(iVar5 + 0x23c) = 0;
  *(undefined4 *)(iVar5 + 0x240) = 0;
  piVar1 = (int *)(iVar5 + 0x244);
  iVar8 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x884),
                       (int)*(short *)(*DAT_004495c0 + 0x886));
  *piVar1 = iVar8;
  FUN_0041a1c0(piVar1,iVar7);
  piVar2 = (int *)(iVar5 + 0x248);
  FUN_0041a1c0(piVar2,iVar7);
  *piVar1 = *piVar1 / *(int *)(iVar5 + 0x250);
  *piVar2 = *piVar2 / *(int *)(iVar5 + 0x250);
  *(int *)(iVar5 + 0xd8) = *(int *)(iVar5 + 0xd8) + *(int *)(*DAT_004495c0 + 0xbe8);
  iVar7 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  piVar1 = param_1 + 0x93;
  if (iVar6 == 0) {
    *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb22);
    sVar3 = *(short *)(*DAT_004495c0 + 0xb20);
  }
  else {
    *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb20);
    sVar3 = *(short *)(*DAT_004495c0 + 0xb22);
  }
  *(int *)(iVar5 + 0x24c) = (int)sVar3;
  iVar6 = *(int *)(iVar7 + 0x44);
  FUN_0041a1c0(piVar1,iVar6);
  FUN_0041a1c0((int *)(iVar5 + 0x24c),iVar6);
  *(int *)(iVar7 + 0x44) = *(int *)(iVar7 + 0x44) + *(int *)(*DAT_004495c0 + 0xbe8);
  (**(code **)(*param_1 + 0x50))(0,0xc);
  FUN_004210a0(param_1,7 - (uint)(*(ushort *)((int)param_1 + 10) < 7),(short)param_1[0x95]);
  if (param_1[*(ushort *)(param_1 + 0x95) + 100] == 0) {
    *(undefined1 *)(*(ushort *)(param_1 + 0x95) + 0x1c4 + (int)param_1) = 0;
  }
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar5 + 0x12) = *(byte *)(iVar5 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041b150 @ 0041b150 size=377

undefined4 __fastcall FUN_0041b150(int *param_1)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  
  FUN_0041a090(param_1,1);
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  iVar5 = param_1[0x8a];
  param_1[0x8a] = iVar5 + -1;
  piVar2[0x8a] = iVar5 + -1;
  iVar5 = param_1[0x8a];
  if (iVar5 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar2 + 0x12) = *(byte *)((int)piVar2 + 0x12) | 1;
    return 0;
  }
  iVar3 = param_1[0x8b];
  if (iVar3 == 0) {
    iVar5 = param_1[1];
    uVar6 = (**(code **)(*param_1 + 0x40))(0);
    if (uVar6 != *(byte *)(iVar5 + 0x4fa)) {
      return 1;
    }
    (**(code **)(*piVar2 + 0x50))(0,0xc);
    piVar2[0x87] = 6;
    iVar5 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    piVar2[0x86] = iVar5;
    iVar5 = param_1[0x94];
    piVar2[0x89] = 0;
    piVar2[0x88] = -(iVar5 / 2);
    uVar1 = *(ushort *)(param_1 + 0x95);
    uVar7 = uVar1;
  }
  else {
    if (iVar3 != 1) {
      if (iVar3 != 2) {
        return 1;
      }
      if (4 < iVar5) {
        return 1;
      }
      iVar5 = *param_1;
      uVar4 = (**(code **)(*piVar2 + 0x48))(0);
      (**(code **)(iVar5 + 0x5c))(0,uVar4);
      iVar5 = *piVar2;
      uVar4 = (**(code **)(*param_1 + 0x48))(0);
      (**(code **)(iVar5 + 0x5c))(0,uVar4);
      goto LAB_0041b2ba;
    }
    if (param_1[0x94] >> 1 <= iVar5) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0,0xc);
    iVar5 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    uVar1 = *(ushort *)((int)param_1 + 10);
    param_1[0x86] = iVar5;
    uVar7 = *(ushort *)(param_1 + 0x95);
  }
  FUN_004210a0(param_1,7 - (uint)(uVar1 < 7),uVar7);
LAB_0041b2ba:
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041b2d0 @ 0041b2d0 size=81

undefined4 __thiscall FUN_0041b2d0(void *this,uint param_1)

{
  int *piVar1;
  int iVar2;
  
  if ((*(int *)((int)this + 500) != 0) &&
     (799999 < *(int *)((int)this + (param_1 & 0xffff) * 4 + 0x128))) {
    return 1;
  }
  piVar1 = (int *)((int)this + (param_1 & 0xffff) * 4 + 400);
  iVar2 = *piVar1;
  if (0 < iVar2) {
    *piVar1 = iVar2 + -1;
    return 1;
  }
  return 0;
}


// ==== FUN_0041b330 @ 0041b330 size=541

void __fastcall FUN_0041b330(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x11;
  iVar4 = *(int *)(*DAT_004495c0 + 0xc94);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x87] = 5;
  iVar4 = FUN_004214c0(DAT_004495cc,5,-1);
  param_1[0x86] = iVar4;
  param_1[0x88] = -(param_1[0x94] / 2);
  param_1[0x89] = 0;
  *(int *)(iVar2 + 0x250) = param_1[0x94];
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  piVar1 = param_1 + 0x8d;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x818),
                       (int)*(short *)(*DAT_004495c0 + 0x81a));
  *piVar1 = iVar4;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  param_1[0x92] = 0;
  iVar4 = param_1[0x2f];
  if (param_1[0x2f] <= *(int *)(iVar2 + 0xbc)) {
    iVar4 = *(int *)(iVar2 + 0xbc);
  }
  FUN_0041a1c0(piVar1,iVar4);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x2f] = param_1[0x2f] + *(int *)(*DAT_004495c0 + 0xbcc);
  *(int *)(iVar2 + 0xbc) = *(int *)(iVar2 + 0xbc) + *(int *)(*DAT_004495c0 + 0xbcc);
  *(undefined4 *)(iVar2 + 0x230) = 0;
  iVar4 = *piVar1;
  *(undefined4 *)(iVar2 + 0x238) = 0;
  *(int *)(iVar2 + 0x234) = iVar4;
  *(undefined4 *)(iVar2 + 0x23c) = 0;
  *(undefined4 *)(iVar2 + 0x240) = 0;
  *(undefined4 *)(iVar2 + 0x244) = 0;
  *(undefined4 *)(iVar2 + 0x248) = 0;
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb04);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb06);
  iVar3 = *(int *)(iVar4 + 0x28);
  FUN_0041a1c0(param_1 + 0x93,iVar3);
  FUN_0041a1c0((int *)(iVar2 + 0x24c),iVar3);
  *(int *)(iVar4 + 0x28) = *(int *)(iVar4 + 0x28) + *(int *)(*DAT_004495c0 + 0xbcc);
  (**(code **)(*param_1 + 0x50))(0,7);
  FUN_004210a0(param_1,0xd - (uint)(*(ushort *)((int)param_1 + 10) < 7),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041b550 @ 0041b550 size=303

undefined4 __fastcall FUN_0041b550(int *param_1)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  
  FUN_0041a090(param_1,0);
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
    if ((int)(param_1[0x94] * 3 + (param_1[0x94] * 3 >> 0x1f & 3U)) >> 2 <= iVar4) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0,7);
    uVar5 = *(ushort *)(param_1 + 0x95);
    uVar1 = *(ushort *)((int)param_1 + 10);
  }
  else {
    if (iVar3 == 1) {
      if (param_1[0x88] != 5) {
        return 1;
      }
      piVar2[0x88] = -iVar4;
      piVar2[0x87] = 5;
      iVar4 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
      piVar2[0x86] = iVar4;
      piVar2[0x89] = 0;
    }
    else {
      if (iVar3 != 2) {
        return 1;
      }
      if ((int)(param_1[0x94] + (param_1[0x94] >> 0x1f & 3U)) >> 2 <= iVar4) {
        return 1;
      }
    }
    (**(code **)(*piVar2 + 0x50))(0,7);
    uVar1 = *(ushort *)(param_1 + 0x95);
    uVar5 = uVar1;
  }
  FUN_004210a0(param_1,0xd - (uint)(uVar1 < 7),uVar5);
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041b680 @ 0041b680 size=608

void __fastcall FUN_0041b680(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x12;
  iVar4 = *(int *)(*DAT_004495c0 + 0xca4);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  *(int *)(iVar2 + 0x250) = iVar4;
  *(int *)(iVar2 + 0x228) = param_1[0x94];
  FUN_0041ba50(param_1,*(ushort *)(param_1 + 0x95));
  param_1[0x8c] = 0;
  piVar1 = param_1 + 0x8d;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x848),
                       (int)*(short *)(*DAT_004495c0 + 0x84a));
  *piVar1 = iVar4;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x84c),
                       (int)*(short *)(*DAT_004495c0 + 0x84e));
  param_1[0x92] = iVar4;
  local_4 = param_1[0x33];
  if (param_1[0x33] <= *(int *)(iVar2 + 0xcc)) {
    local_4 = *(int *)(iVar2 + 0xcc);
  }
  FUN_0041a1c0(piVar1,local_4);
  FUN_0041a1c0(param_1 + 0x92,local_4);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x92] = param_1[0x92] / param_1[0x94];
  param_1[0x33] = param_1[0x33] + *(int *)(*DAT_004495c0 + 0xbdc);
  *(undefined4 *)(iVar2 + 0x230) = 0;
  iVar4 = *piVar1;
  *(undefined4 *)(iVar2 + 0x238) = 0;
  *(int *)(iVar2 + 0x234) = iVar4;
  *(undefined4 *)(iVar2 + 0x23c) = 0;
  *(undefined4 *)(iVar2 + 0x240) = 0;
  *(undefined4 *)(iVar2 + 0x244) = 0;
  piVar1 = (int *)(iVar2 + 0x248);
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x850),
                       (int)*(short *)(*DAT_004495c0 + 0x852));
  *piVar1 = iVar4;
  FUN_0041a1c0(piVar1,local_4);
  *piVar1 = *piVar1 / *(int *)(iVar2 + 0x250);
  *(int *)(iVar2 + 0xcc) = *(int *)(iVar2 + 0xcc) + *(int *)(*DAT_004495c0 + 0xbdc);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb14);
  *(int *)(iVar2 + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb16);
  iVar3 = *(int *)(iVar4 + 0x38);
  FUN_0041a1c0(param_1 + 0x93,iVar3);
  FUN_0041a1c0((int *)(iVar2 + 0x24c),iVar3);
  *(int *)(iVar4 + 0x38) = *(int *)(iVar4 + 0x38) + *(int *)(*DAT_004495c0 + 0xbdc);
  (**(code **)(*param_1 + 0x50))(0,10);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041b8e0 @ 0041b8e0 size=334

undefined4 __fastcall FUN_0041b8e0(int *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  FUN_0041a090(param_1,0);
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  iVar3 = param_1[0x8a];
  param_1[0x8a] = iVar3 + -1;
  piVar1[0x8a] = iVar3 + -1;
  iVar3 = param_1[0x8a];
  if (iVar3 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    return 0;
  }
  switch(param_1[0x8b]) {
  case 0:
    uVar2 = (**(code **)(*param_1 + 0x40))(0);
    if ((uVar2 & 0x20) == 0) {
      return 1;
    }
    param_1[0x86] = param_1[0x78];
    param_1[0x88] = -param_1[0x8a];
    param_1[0x89] = 0;
    FUN_004210a0(param_1,0x11 - (uint)(*(ushort *)((int)param_1 + 10) < 7),(short)param_1[0x95]);
    goto LAB_0041ba20;
  case 1:
    if ((int)(param_1[0x94] * 3 + (param_1[0x94] * 3 >> 0x1f & 3U)) >> 2 <= iVar3) {
      return 1;
    }
    iVar3 = param_1[0x79];
    break;
  case 2:
    if (param_1[0x94] >> 1 <= iVar3) {
      return 1;
    }
    iVar3 = param_1[0x7a];
    break;
  case 3:
    if (param_1[0x94] >> 2 <= iVar3) {
      return 1;
    }
    iVar3 = param_1[0x7b];
    break;
  case 4:
    if (4 < iVar3) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0,0xb);
    goto LAB_0041ba20;
  default:
    goto switchD_0041b945_default;
  }
  param_1[0x86] = iVar3;
  (**(code **)(*piVar1 + 0x50))(0,0xd);
  FUN_004210a0(param_1,0x11 - (uint)(*(ushort *)((int)param_1 + 10) < 7),(short)param_1[0x95]);
LAB_0041ba20:
  param_1[0x8b] = param_1[0x8b] + 1;
switchD_0041b945_default:
  return 1;
}


// ==== FUN_0041ba50 @ 0041ba50 size=956

void __thiscall FUN_0041ba50(void *this,ushort param_1)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  short *psVar4;
  undefined4 *puVar5;
  ushort *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint local_c;
  
  iVar9 = 0;
  iVar2 = *(int *)((int)this + 0x1f0);
  if (0 < iVar2) {
    puVar6 = (ushort *)((int)this + 0x6a);
    do {
      if (*puVar6 == param_1) break;
      iVar9 = iVar9 + 1;
      puVar6 = puVar6 + 4;
    } while (iVar9 < iVar2);
  }
  if (iVar9 == iVar2) {
    iVar2 = FUN_004214c0(DAT_004495cc,0,0);
    *(int *)((int)this + 0x1e0) = iVar2;
    *(int *)((int)this + 0x1e4) = iVar2;
    *(int *)((int)this + 0x1e8) = iVar2;
    *(int *)((int)this + 0x1ec) = iVar2;
    return;
  }
  local_c = 1;
  do {
    if (((((&DAT_004491cc)[local_c] != '\0') && (local_c != *(ushort *)((int)this + 10))) &&
        (iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + local_c * 4),
        uVar3 = (int)*(short *)((int)this + 0x54) - (int)*(short *)(iVar2 + 0x54),
        uVar7 = (int)uVar3 >> 0x1f, (int)((uVar3 ^ uVar7) - uVar7) < 7)) &&
       (uVar3 = (int)*(short *)((int)this + 0x56) - (int)*(short *)(iVar2 + 0x56),
       uVar7 = (int)uVar3 >> 0x1f, (int)((uVar3 ^ uVar7) - uVar7) < 7)) {
      iVar10 = *(int *)(iVar2 + 0x1f0);
      iVar8 = 0;
      if (0 < iVar10) {
        psVar4 = (short *)(iVar2 + 0x6c);
        do {
          if ((psVar4[-2] == *(short *)((int)this + iVar9 * 8 + 0x68)) &&
             (psVar4[-1] == *(short *)((int)this + iVar9 * 8 + 0x6a))) {
            sVar1 = *(short *)((int)this + iVar9 * 8 + 0x6c);
            if (((*psVar4 == sVar1) && (psVar4[1] == *(short *)((int)this + iVar9 * 8 + 0x6e))) ||
               ((*psVar4 == *(short *)((int)this + iVar9 * 8 + 0x6e) && (psVar4[1] == sVar1))))
            break;
          }
          iVar8 = iVar8 + 1;
          psVar4 = psVar4 + 4;
        } while (iVar8 < iVar10);
      }
      if (iVar8 < iVar10) {
        if (iVar8 < iVar10 + -1) {
          puVar5 = (undefined4 *)(iVar2 + 0x68 + iVar8 * 8);
          do {
            iVar8 = iVar8 + 1;
            *puVar5 = puVar5[2];
            puVar5[1] = puVar5[3];
            puVar5 = puVar5 + 2;
          } while (iVar8 < *(int *)(iVar2 + 0x1f0) + -1);
        }
        *(int *)(iVar2 + 0x1f0) = *(int *)(iVar2 + 0x1f0) + -1;
      }
    }
    local_c = local_c + 1;
  } while ((int)local_c < 0xd);
  puVar5 = (undefined4 *)((int)this + iVar9 * 8 + 0x68);
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)param_1 * 4);
  switch(*(undefined2 *)puVar5) {
  case 1:
  case 3:
    uVar3 = (uint)*(ushort *)((int)this + iVar9 * 8 + 0x6c);
    if ((0 < *(int *)(iVar2 + 400 + uVar3 * 4)) ||
       ((*(int *)(iVar2 + 500) != 0 && (799999 < *(int *)(iVar2 + 0x128 + uVar3 * 4))))) {
      *(undefined1 *)(uVar3 + 0x1c4 + iVar2) = 1;
    }
    uVar3 = (uint)*(ushort *)((int)this + iVar9 * 8 + 0x6e);
    if (*(int *)(iVar2 + 400 + uVar3 * 4) < 1) {
      if (*(int *)(iVar2 + 500) != 0) {
        iVar10 = *(int *)(iVar2 + 0x128 + uVar3 * 4);
joined_r0x0041bc64:
        if (799999 < iVar10) goto LAB_0041bc66;
      }
    }
    else {
LAB_0041bc66:
      *(undefined1 *)(uVar3 + 0x1c4 + iVar2) = 1;
    }
    break;
  case 2:
  case 4:
    uVar3 = (uint)*(ushort *)((int)this + iVar9 * 8 + 0x6c);
    if (0 < *(int *)(iVar2 + 400 + uVar3 * 4)) goto LAB_0041bc66;
    if (*(int *)(iVar2 + 500) != 0) {
      iVar10 = *(int *)(iVar2 + 0x128 + uVar3 * 4);
      goto joined_r0x0041bc64;
    }
  }
  switch(*(undefined2 *)puVar5) {
  case 1:
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6c) - 1);
    *(int *)((int)this + 0x1e0) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,0,6);
    *(int *)((int)this + 0x1e4) = iVar2;
    *(int *)((int)this + 0x1e8) = iVar2;
    iVar2 = *(ushort *)((int)this + iVar9 * 8 + 0x6e) - 1;
    iVar10 = 1;
    goto LAB_0041bdbd;
  case 2:
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6c) - 1);
    *(int *)((int)this + 0x1e0) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,0,0xd);
    *(int *)((int)this + 0x1e4) = iVar2;
    *(int *)((int)this + 0x1e8) = iVar2;
    iVar2 = 0xe;
    break;
  case 3:
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6c) - 1);
    *(int *)((int)this + 0x1e0) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,2,*(ushort *)((int)this + 0x254) - 1);
    *(int *)((int)this + 0x1e4) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6e) - 1);
    *(int *)((int)this + 0x1e8) = iVar2;
    iVar2 = 1;
    break;
  case 4:
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6c) - 1);
    *(int *)((int)this + 0x1e0) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,2,*(ushort *)((int)this + 0x254) - 1);
    *(int *)((int)this + 0x1e4) = iVar2;
    iVar2 = FUN_004214c0(DAT_004495cc,1,*(ushort *)((int)this + iVar9 * 8 + 0x6e) - 1);
    *(int *)((int)this + 0x1e8) = iVar2;
    iVar2 = 2;
    break;
  default:
    goto switchD_0041bc7d_default;
  }
  iVar10 = 0;
LAB_0041bdbd:
  iVar2 = FUN_004214c0(DAT_004495cc,iVar10,iVar2);
  *(int *)((int)this + 0x1ec) = iVar2;
switchD_0041bc7d_default:
  if (iVar9 < *(int *)((int)this + 0x1f0) + -1) {
    do {
      iVar9 = iVar9 + 1;
      *puVar5 = puVar5[2];
      puVar5[1] = puVar5[3];
      puVar5 = puVar5 + 2;
    } while (iVar9 < *(int *)((int)this + 0x1f0) + -1);
  }
  *(int *)((int)this + 0x1f0) = *(int *)((int)this + 0x1f0) + -1;
  return;
}


// ==== FUN_0041be30 @ 0041be30 size=796

void __fastcall FUN_0041be30(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *this;
  bool bVar3;
  undefined3 extraout_var;
  int iVar5;
  uint uVar6;
  short sVar7;
  int local_8;
  int iVar4;
  
  this = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  bVar3 = FUN_0041c2d0(this,*(ushort *)((int)param_1 + 10));
  iVar4 = CONCAT31(extraout_var,bVar3);
  *(ushort *)((int)param_1 + 0xe) = 0x14 - (ushort)(iVar4 != 0);
  iVar5 = *(int *)(*DAT_004495c0 + 0xc98);
  param_1[0x94] = iVar5;
  param_1[0x8a] = iVar5;
  iVar5 = 0;
  param_1[0x8b] = 0;
  this[0x94] = param_1[0x94];
  this[0x8a] = param_1[0x94];
  param_1[0x8c] = 0;
  if (iVar4 != 0) {
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x81c),
                         (int)*(short *)(*DAT_004495c0 + 0x81e));
  }
  piVar1 = param_1 + 0x8d;
  *piVar1 = iVar5;
  iVar5 = 0;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  if (iVar4 != 0) {
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x820),
                         (int)*(short *)(*DAT_004495c0 + 0x822));
  }
  piVar2 = param_1 + 0x91;
  param_1[0x92] = 0;
  *piVar2 = iVar5;
  local_8 = param_1[0x30];
  if (param_1[0x30] <= this[0x30]) {
    local_8 = this[0x30];
  }
  if (iVar4 != 0) {
    FUN_0041a1c0(piVar1,local_8);
    FUN_0041a1c0(piVar2,local_8);
  }
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  param_1[0x30] = param_1[0x30] + *(int *)(*DAT_004495c0 + 0xbd0);
  this[0x8c] = 0;
  iVar5 = *piVar1;
  this[0x8e] = 0;
  this[0x8d] = iVar5;
  this[0x8f] = 0;
  this[0x90] = 0;
  if (iVar4 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x824),
                         (int)*(short *)(*DAT_004495c0 + 0x826));
  }
  piVar1 = this + 0x91;
  this[0x92] = 0;
  *piVar1 = iVar5;
  if (iVar4 != 0) {
    FUN_0041a1c0(piVar1,local_8);
  }
  *piVar1 = *piVar1 / this[0x94];
  this[0x30] = this[0x30] + *(int *)(*DAT_004495c0 + 0xbd0);
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  if (iVar4 == 0) {
    param_1[0x93] = 0;
    this[0x93] = 0;
    (**(code **)(*param_1 + 0x50))(0,7);
    sVar7 = (short)param_1[0x95];
    iVar5 = 0xd - (uint)(*(ushort *)((int)param_1 + 10) < 7);
  }
  else {
    uVar6 = FUN_0041c4f0(param_1,*(ushort *)(param_1 + 0x95),1);
    piVar1 = param_1 + 0x93;
    if ((short)uVar6 == 0) {
      *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb08);
      sVar7 = *(short *)(*DAT_004495c0 + 0xb08);
    }
    else {
      *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb0a);
      sVar7 = *(short *)(*DAT_004495c0 + 0xb0a);
    }
    this[0x93] = (int)sVar7;
    iVar4 = *(int *)(iVar5 + 0x2c);
    FUN_0041a1c0(piVar1,iVar4);
    FUN_0041a1c0(this + 0x93,iVar4);
    *(int *)(iVar5 + 0x2c) = *(int *)(iVar5 + 0x2c) + *(int *)(*DAT_004495c0 + 0xbd0);
    (**(code **)(*param_1 + 0x50))(0,8);
    (**(code **)(*this + 0x50))(0,8);
    sVar7 = (short)param_1[0x95];
    iVar5 = 0x12;
  }
  FUN_004210a0(param_1,iVar5,sVar7);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041c150 @ 0041c150 size=381

undefined4 __fastcall FUN_0041c150(int *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = FUN_0041c4f0(param_1,*(ushort *)(param_1 + 0x95),0);
  FUN_0041a090(param_1,(uint)((short)uVar2 == 0));
  iVar3 = param_1[0x8a];
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar3 + -1;
  piVar1[0x8a] = iVar3 + -1;
  iVar3 = param_1[0x8a];
  if (iVar3 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    if ((799999 < param_1[*(ushort *)(param_1 + 0x95) + 0x4a]) &&
       (*(short *)((int)param_1 + 0xe) == 0x13)) {
      iVar3 = FUN_004214c0(DAT_004495cc,0,3);
      param_1[0x86] = iVar3;
      param_1[0x88] = -0x14;
      param_1[0x89] = 1;
      iVar3 = FUN_004214c0(DAT_004495cc,0,3);
      piVar1[0x86] = iVar3;
      piVar1[0x88] = -0x14;
      piVar1[0x89] = 1;
    }
    return 0;
  }
  if (*(short *)((int)param_1 + 0xe) == 0x13) {
    if (param_1[0x8b] != 0) {
      return 1;
    }
    if (4 < iVar3) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0,9);
    (**(code **)(*piVar1 + 0x50))(0,9);
  }
  else {
    if (param_1[0x8b] != 0) {
      return 1;
    }
    if (param_1[0x94] >> 1 < iVar3) {
      return 1;
    }
    (**(code **)(*piVar1 + 0x50))(0,0xe);
    iVar3 = FUN_004214c0(DAT_004495cc,0,7);
    piVar1[0x86] = iVar3;
    piVar1[0x88] = -param_1[0x8a];
    piVar1[0x89] = 0;
    FUN_004210a0(param_1,0xb - (uint)(*(ushort *)(param_1 + 0x95) < 7),*(ushort *)(param_1 + 0x95));
  }
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041c2d0 @ 0041c2d0 size=529

bool __thiscall FUN_0041c2d0(void *this,ushort param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = (uint)param_1;
  if (799999 < *(int *)((int)this + uVar4 * 4 + 0x128)) {
    return true;
  }
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + uVar4 * 4);
  uVar3 = FUN_0041c4f0(this,param_1,0);
  iVar1 = *(int *)((int)this + 4);
  if ((short)uVar3 == 0) {
    iVar2 = *DAT_004495c0;
    iVar5 = (((int)((*(int *)((int)this + uVar4 * 4 + 0x128) / 1000) * *(int *)(iVar2 + 0x710) +
                   ((5 - (uint)*(byte *)(iVar1 + 0x54d)) * *(int *)(iVar2 + 0x70c) +
                    (*(byte *)(*(int *)(iVar5 + 4) + 0x54d) - 1) * *(int *)(iVar2 + 0x714) +
                   (*(byte *)(iVar1 + 0x54e) - 1) * *(int *)(iVar2 + 0x708)) * 0xfa) /
             (*(int *)(iVar2 + 0x708) + *(int *)(iVar2 + 0x710) + *(int *)(iVar2 + 0x714) +
             *(int *)(iVar2 + 0x70c))) * 0x1e) / 1000 + 0x14;
  }
  else {
    iVar2 = *DAT_004495c0;
    iVar5 = (((int)((*(int *)((int)this + uVar4 * 4 + 0x128) / 1000) * *(int *)(iVar2 + 0x724) +
                   ((5 - (uint)*(byte *)(iVar1 + 0x54c)) * *(int *)(iVar2 + 0x718) +
                    (5 - (uint)*(byte *)(iVar1 + 0x54d)) * *(int *)(iVar2 + 0x720) +
                    (*(byte *)(*(int *)(iVar5 + 4) + 0x54d) - 1) * *(int *)(iVar2 + 0x728) +
                   (*(byte *)(iVar1 + 0x54e) - 1) * *(int *)(iVar2 + 0x71c)) * 0xfa) /
             (*(int *)(iVar2 + 0x71c) + *(int *)(iVar2 + 0x724) + *(int *)(iVar2 + 0x728) +
              *(int *)(iVar2 + 0x718) + *(int *)(iVar2 + 0x720))) * 0x1e) / 1000;
  }
  uVar4 = FUN_004378e0(DAT_004495ac,100);
  return (int)uVar4 < iVar5;
}


// ==== FUN_0041c4f0 @ 0041c4f0 size=324

uint __thiscall FUN_0041c4f0(void *this,ushort param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int *local_4;
  
  uVar3 = (uint)param_1;
  uVar6 = 0;
  uVar5 = 1;
  piVar4 = (int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + uVar3 * 4) + 300);
  do {
    if ((((uVar5 != uVar3) && ((&DAT_004491cc)[uVar5] != '\0')) &&
        (uVar5 != *(ushort *)((int)this + 10))) &&
       ((799999 < *piVar4 && (uVar6 = uVar5, param_2 != 0)))) {
      iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uVar5 & 0xffff) * 4);
      *(undefined4 *)(iVar2 + 500) = 1;
      piVar1 = (int *)(iVar2 + 400 + (uint)*(ushort *)((int)this + 10) * 4);
      *piVar1 = *piVar1 + 1;
      FUN_0041fb20(this,1,(ushort)uVar5,param_1,*(ushort *)((int)this + 10));
    }
    uVar5 = uVar5 + 1;
    piVar4 = piVar4 + 1;
  } while ((int)uVar5 < 0xd);
  local_4 = (int *)((int)this + 300);
  uVar5 = 1;
  do {
    if (((uVar5 != *(ushort *)((int)this + 10)) &&
        (piVar4 = (int *)CONCAT31((int3)((uint)piVar4 >> 8),(&DAT_004491cc)[uVar5]),
        (&DAT_004491cc)[uVar5] != '\0')) &&
       ((uVar5 != uVar3 &&
        ((piVar4 = local_4, 799999 < *local_4 &&
         (piVar4 = (int *)param_2, uVar6 = uVar5, param_2 != 0)))))) {
      iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uVar5 & 0xffff) * 4);
      *(undefined4 *)(iVar2 + 500) = 1;
      *(int *)(iVar2 + 400 + uVar3 * 4) = *(int *)(iVar2 + 400 + uVar3 * 4) + 1;
      piVar4 = (int *)FUN_0041fb20(this,1,(ushort)uVar5,*(ushort *)((int)this + 10),param_1);
    }
    uVar5 = uVar5 + 1;
    local_4 = local_4 + 1;
  } while ((int)uVar5 < 0xd);
  return CONCAT22((short)((uint)piVar4 >> 0x10),(short)uVar6);
}


// ==== FUN_0041c640 @ 0041c640 size=912

void __fastcall FUN_0041c640(int *param_1)

{
  int *piVar1;
  int *piVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  iVar6 = FUN_0041cbd0((int)param_1);
  *(ushort *)((int)param_1 + 0xe) = 0x16 - (ushort)(iVar6 != 0);
  iVar7 = *(int *)(*DAT_004495c0 + 0xca8);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar7;
  param_1[0x8a] = iVar7;
  param_1[0x87] = 0;
  iVar7 = FUN_004214c0(DAT_004495cc,0,4);
  param_1[0x86] = iVar7;
  param_1[0x89] = 0;
  piVar1 = param_1 + 0x8d;
  param_1[0x88] = (param_1[0x94] * -2) / 3;
  *(int *)(iVar5 + 0x250) = param_1[0x94];
  *(int *)(iVar5 + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x854),
                       (int)*(short *)(*DAT_004495c0 + 0x856));
  *piVar1 = iVar7;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x858),
                       (int)*(short *)(*DAT_004495c0 + 0x85a));
  param_1[0x91] = iVar7;
  iVar7 = *DAT_004495c0;
  if (iVar6 == 0) {
    iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(iVar7 + 0x864),(int)*(short *)(iVar7 + 0x866))
    ;
    param_1[0x92] = iVar7;
    sVar3 = *(short *)(*DAT_004495c0 + 0x862);
    sVar4 = *(short *)(*DAT_004495c0 + 0x860);
  }
  else {
    iVar7 = FUN_00437960(DAT_004495ac,(int)*(short *)(iVar7 + 0x860),(int)*(short *)(iVar7 + 0x862))
    ;
    param_1[0x92] = iVar7;
    sVar3 = *(short *)(*DAT_004495c0 + 0x866);
    sVar4 = *(short *)(*DAT_004495c0 + 0x864);
  }
  iVar7 = FUN_00437960(DAT_004495ac,(int)sVar4,(int)sVar3);
  *(int *)(iVar5 + 0x248) = iVar7;
  iVar7 = *(int *)(iVar5 + 0xd0);
  if (*(int *)(iVar5 + 0xd0) < param_1[0x34]) {
    iVar7 = param_1[0x34];
  }
  FUN_0041a1c0(piVar1,iVar7);
  FUN_0041a1c0(param_1 + 0x91,iVar7);
  FUN_0041a1c0(param_1 + 0x92,iVar7);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  param_1[0x92] = param_1[0x92] / param_1[0x94];
  param_1[0x34] = param_1[0x34] + *(int *)(*DAT_004495c0 + 0xbe0);
  *(undefined4 *)(iVar5 + 0x230) = 0;
  *(int *)(iVar5 + 0x234) = *piVar1;
  *(undefined4 *)(iVar5 + 0x238) = 0;
  *(undefined4 *)(iVar5 + 0x23c) = 0;
  *(undefined4 *)(iVar5 + 0x240) = 0;
  piVar1 = (int *)(iVar5 + 0x244);
  iVar8 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x85c),
                       (int)*(short *)(*DAT_004495c0 + 0x85e));
  *piVar1 = iVar8;
  FUN_0041a1c0(piVar1,iVar7);
  piVar2 = (int *)(iVar5 + 0x248);
  FUN_0041a1c0(piVar2,iVar7);
  *piVar1 = *piVar1 / *(int *)(iVar5 + 0x250);
  *piVar2 = *piVar2 / *(int *)(iVar5 + 0x250);
  *(int *)(iVar5 + 0xd0) = *(int *)(iVar5 + 0xd0) + *(int *)(*DAT_004495c0 + 0xbe0);
  iVar7 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  piVar1 = param_1 + 0x93;
  if (iVar6 == 0) {
    *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb1a);
    sVar3 = *(short *)(*DAT_004495c0 + 0xb18);
  }
  else {
    *piVar1 = (int)*(short *)(*DAT_004495c0 + 0xb18);
    sVar3 = *(short *)(*DAT_004495c0 + 0xb1a);
  }
  *(int *)(iVar5 + 0x24c) = (int)sVar3;
  iVar6 = *(int *)(iVar7 + 0x3c);
  FUN_0041a1c0(piVar1,iVar6);
  FUN_0041a1c0((int *)(iVar5 + 0x24c),iVar6);
  *(int *)(iVar7 + 0x3c) = *(int *)(iVar7 + 0x3c) + *(int *)(*DAT_004495c0 + 0xbe0);
  (**(code **)(*param_1 + 0x50))(0,4);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)(iVar5 + 0x12) = *(byte *)(iVar5 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041c9d0 @ 0041c9d0 size=510

undefined4 __fastcall FUN_0041c9d0(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int unaff_EBX;
  
  FUN_0041a090(param_1,1);
  iVar4 = param_1[0x8a];
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar4 + -1;
  piVar1[0x8a] = iVar4 + -1;
  iVar4 = param_1[0x8a];
  if (iVar4 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    return 0;
  }
  iVar2 = param_1[0x8b];
  if (iVar2 == 0) {
    if ((param_1[0x94] << 1) / 3 <= iVar4) {
      return 1;
    }
    (**(code **)(*param_1 + 0x50))(0,4);
    FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  }
  else {
    if (iVar2 == 1) {
      if (param_1[0x94] >> 1 <= iVar4) {
        return 1;
      }
      if (*(short *)((int)param_1 + 0xe) != 0x15) {
        iVar4 = *piVar1;
        uVar3 = (**(code **)(*param_1 + 0x48))(0);
        (**(code **)(iVar4 + 0x5c))(0,uVar3);
        piVar1[0x87] = 0;
        iVar4 = FUN_004214c0(DAT_004495cc,0,5);
        piVar1[0x86] = iVar4;
        piVar1[0x88] = -(param_1[0x94] >> 1);
        FUN_004210a0(param_1,0xf - (uint)(*(ushort *)(param_1 + 0x95) < 7),
                     *(ushort *)(param_1 + 0x95));
        piVar1[0x89] = 1;
        param_1[0x8b] = param_1[0x8b] + 1;
        return 1;
      }
      (**(code **)(*piVar1 + 0x50))(0,0xe);
      piVar1[0x87] = 0;
      iVar4 = FUN_004214c0(DAT_004495cc,0,0x11);
      piVar1[0x86] = iVar4;
      piVar1[0x88] = -(param_1[0x94] >> 1);
      piVar1[0x89] = 0;
      param_1[0x8b] = param_1[0x8b] + 1;
      return 1;
    }
    if (iVar2 != 2) {
      return 1;
    }
    if (param_1[0x94] / 3 <= iVar4) {
      return 1;
    }
    if (*(short *)((int)param_1 + 0xe) == 0x15) {
      uVar3 = (**(code **)(*piVar1 + 0x48))(0);
      (**(code **)(unaff_EBX + 0x5c))(0,uVar3);
      param_1[0x8b] = param_1[0x8b] + 1;
      return 1;
    }
  }
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041cbd0 @ 0041cbd0 size=9

undefined4 __fastcall FUN_0041cbd0(int param_1)

{
  return *(undefined4 *)(param_1 + 500);
}


// ==== FUN_0041cbe0 @ 0041cbe0 size=862

void __fastcall FUN_0041cbe0(int *param_1)

{
  int *piVar1;
  void *this;
  bool bVar2;
  undefined3 extraout_var;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar3;
  
  this = *(void **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  bVar2 = FUN_0041d0b0(this,(uint)*(ushort *)((int)param_1 + 10));
  iVar3 = CONCAT31(extraout_var,bVar2);
  *(ushort *)((int)param_1 + 0xe) = 0x18 - (ushort)(iVar3 != 0);
  iVar4 = *(int *)(*DAT_004495c0 + 0xcac);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x87] = 0;
  iVar4 = FUN_004214c0(DAT_004495cc,0,8);
  param_1[0x86] = iVar4;
  param_1[0x88] = -(param_1[0x94] >> 1);
  param_1[0x89] = 0;
  *(int *)((int)this + 0x250) = param_1[0x94];
  *(int *)((int)this + 0x228) = param_1[0x94];
  param_1[0x8c] = 0;
  if (iVar3 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x868),
                         (int)*(short *)(*DAT_004495c0 + 0x86a));
  }
  param_1[0x8d] = iVar4;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  if (iVar3 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x86c),
                         (int)*(short *)(*DAT_004495c0 + 0x86e));
  }
  param_1[0x91] = iVar4;
  if (iVar3 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x874),
                         (int)*(short *)(*DAT_004495c0 + 0x876));
  }
  piVar1 = param_1 + 0x92;
  *piVar1 = iVar4;
  iVar4 = param_1[0x35];
  if (iVar3 != 0) {
    FUN_0041a1c0(param_1 + 0x8d,iVar4);
    FUN_0041a1c0(param_1 + 0x91,iVar4);
    FUN_0041a1c0(piVar1,iVar4);
  }
  param_1[0x8d] = param_1[0x8d] / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  *piVar1 = *piVar1 / param_1[0x94];
  iVar5 = 0;
  param_1[0x35] = param_1[0x35] + *(int *)(*DAT_004495c0 + 0xbe4);
  *(undefined4 *)((int)this + 0x230) = 0;
  iVar6 = param_1[0x8d];
  *(undefined4 *)((int)this + 0x238) = 0;
  *(int *)((int)this + 0x234) = iVar6;
  *(undefined4 *)((int)this + 0x23c) = 0;
  *(undefined4 *)((int)this + 0x240) = 0;
  if (iVar3 != 0) {
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x870),
                         (int)*(short *)(*DAT_004495c0 + 0x872));
  }
  *(int *)((int)this + 0x244) = iVar5;
  if (iVar3 == 0) {
    iVar6 = 0;
  }
  else {
    iVar6 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x878),
                         (int)*(short *)(*DAT_004495c0 + 0x87a));
  }
  piVar1 = (int *)((int)this + 0x248);
  *piVar1 = iVar6;
  if (iVar3 != 0) {
    FUN_0041a1c0((int *)((int)this + 0x244),iVar4);
    FUN_0041a1c0(piVar1,iVar4);
  }
  *(int *)((int)this + 0x244) = *(int *)((int)this + 0x244) / *(int *)((int)this + 0x250);
  *piVar1 = *piVar1 / *(int *)((int)this + 0x250);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  if (iVar3 == 0) {
    param_1[0x93] = 0;
    *(undefined4 *)((int)this + 0x24c) = 0;
  }
  else {
    param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb1c);
    *(int *)((int)this + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb1e);
    iVar3 = *(int *)(iVar4 + 0x40);
    FUN_0041a1c0(param_1 + 0x93,iVar3);
    FUN_0041a1c0((int *)((int)this + 0x24c),iVar3);
    *(int *)(iVar4 + 0x40) = *(int *)(iVar4 + 0x40) + *(int *)(*DAT_004495c0 + 0xbe4);
  }
  (**(code **)(*param_1 + 0x50))(0,4);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041cf40 @ 0041cf40 size=357

undefined4 __fastcall FUN_0041cf40(int *param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  ushort uVar5;
  
  FUN_0041a090(param_1,1);
  iVar4 = param_1[0x8a];
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar4 + -1;
  piVar1[0x8a] = iVar4 + -1;
  if (param_1[0x8a] < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    return 0;
  }
  if (param_1[0x8b] == 0) {
    if (param_1[0x88] != 0) {
      return 1;
    }
    if (*(short *)((int)param_1 + 0xe) == 0x17) {
      (**(code **)(*piVar1 + 0x50))(0,0xd);
      piVar1[0x87] = 0;
      iVar4 = FUN_004214c0(DAT_004495cc,0,1);
      piVar1[0x86] = iVar4;
      piVar1[0x88] = -param_1[0x8a];
      uVar5 = *(ushort *)(param_1 + 0x95);
      iVar4 = 9 - (uint)(uVar5 < 7);
    }
    else {
      (**(code **)(*piVar1 + 0x50))(0,0xe);
      piVar1[0x87] = 0;
      iVar4 = FUN_004214c0(DAT_004495cc,0,2);
      piVar1[0x86] = iVar4;
      piVar1[0x88] = -param_1[0x8a];
      uVar5 = *(ushort *)(param_1 + 0x95);
      iVar4 = 0xb - (uint)(uVar5 < 7);
    }
    FUN_004210a0(param_1,iVar4,uVar5);
  }
  else {
    if (param_1[0x8b] != 1) {
      return 1;
    }
    if (*(short *)((int)param_1 + 0xe) != 0x18) {
      return 1;
    }
    iVar4 = piVar1[1];
    uVar2 = (**(code **)(*piVar1 + 0x40))(0);
    if (uVar2 != *(byte *)(iVar4 + 0x4fa)) {
      return 1;
    }
    iVar4 = *piVar1;
    uVar3 = (**(code **)(*param_1 + 0x48))(0);
    (**(code **)(iVar4 + 0x5c))(0,uVar3);
  }
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041d0b0 @ 0041d0b0 size=96

bool __thiscall FUN_0041d0b0(void *this,uint param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ((*(byte *)(*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4) + 4)
                     + 0x549) - 2) + (uint)*(byte *)(*(int *)((int)this + 4) + 0x54a)) * 0x32;
  uVar2 = FUN_004378e0(DAT_004495ac,100);
  return (int)uVar2 < ((int)(iVar1 + (iVar1 >> 0x1f & 7U)) >> 3) + 0x19;
}


// ==== FUN_0041d110 @ 0041d110 size=656

void __fastcall FUN_0041d110(int *param_1)

{
  int *piVar1;
  ushort uVar2;
  void *this;
  int iVar3;
  int iVar4;
  int iVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  this = *(void **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  iVar4 = FUN_0041d540(this,CONCAT22((short)((uint)DAT_0044958c >> 0x10),
                                     *(undefined2 *)((int)param_1 + 10)),
                       *(short *)((int)param_1 + 0x256));
  *(ushort *)((int)param_1 + 0xe) = 0x1a - (ushort)(iVar4 != 0);
  iVar5 = *(int *)(*DAT_004495c0 + 0xca0);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar5;
  param_1[0x8a] = iVar5;
  *(int *)((int)this + 0x250) = iVar5;
  *(int *)((int)this + 0x228) = param_1[0x94];
  *(undefined1 *)(*(ushort *)(param_1 + 0x95) + 0x1d1 + (int)param_1) = 1;
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x256) * 4);
  *(int *)(iVar5 + 400 + (uint)*(ushort *)((int)param_1 + 10) * 4) =
       *(int *)(iVar5 + 400 + (uint)*(ushort *)((int)param_1 + 10) * 4) + 1;
  if (iVar4 == 0) {
    uVar8 = *(ushort *)(param_1 + 0x95);
    uVar2 = *(ushort *)((int)param_1 + 10);
    uVar7 = *(ushort *)((int)param_1 + 0x256);
    uVar6 = 4;
  }
  else {
    piVar1 = (int *)(iVar5 + 400 + (uint)*(ushort *)(param_1 + 0x95) * 4);
    *piVar1 = *piVar1 + 1;
    uVar8 = *(ushort *)(param_1 + 0x95);
    uVar2 = *(ushort *)((int)param_1 + 10);
    uVar7 = *(ushort *)((int)param_1 + 0x256);
    uVar6 = 3;
  }
  FUN_0041fb20(param_1,uVar6,uVar7,uVar2,uVar8);
  param_1[0x8c] = 0;
  if (iVar4 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x844),
                         (int)*(short *)(*DAT_004495c0 + 0x846));
  }
  piVar1 = param_1 + 0x8d;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  *piVar1 = iVar5;
  param_1[0x91] = 0;
  param_1[0x92] = 0;
  iVar5 = param_1[0x32];
  if (param_1[0x32] <= *(int *)((int)this + 200)) {
    iVar5 = *(int *)((int)this + 200);
  }
  if (iVar4 != 0) {
    FUN_0041a1c0(piVar1,iVar5);
  }
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x32] = param_1[0x32] + *(int *)(*DAT_004495c0 + 0xbd8);
  *(undefined4 *)((int)this + 0x230) = 0;
  iVar5 = *piVar1;
  *(undefined4 *)((int)this + 0x238) = 0;
  *(int *)((int)this + 0x234) = iVar5;
  *(undefined4 *)((int)this + 0x23c) = 0;
  *(undefined4 *)((int)this + 0x240) = 0;
  *(undefined4 *)((int)this + 0x244) = 0;
  *(undefined4 *)((int)this + 0x248) = 0;
  *(int *)((int)this + 200) = *(int *)((int)this + 200) + *(int *)(*DAT_004495c0 + 0xbd8);
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb10);
  iVar3 = *(int *)(iVar5 + 0x34);
  FUN_0041a1c0(param_1 + 0x93,iVar3);
  if (iVar4 == 0) {
    *(undefined4 *)((int)this + 0x24c) = 0;
  }
  else {
    *(int *)((int)this + 0x24c) = (int)*(short *)(*DAT_004495c0 + 0xb12);
    FUN_0041a1c0((int *)((int)this + 0x24c),iVar3);
  }
  *(int *)(iVar5 + 0x34) = *(int *)(iVar5 + 0x34) + *(int *)(*DAT_004495c0 + 0xbd8);
  (**(code **)(*param_1 + 0x50))(0,10);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041d3a0 @ 0041d3a0 size=414

undefined4 __fastcall FUN_0041d3a0(int *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  
  FUN_0041a090(param_1,0);
  iVar2 = param_1[0x8a];
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  param_1[0x8a] = iVar2 + -1;
  piVar1[0x8a] = iVar2 + -1;
  if (param_1[0x8a] < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    *(byte *)((int)piVar1 + 0x12) = *(byte *)((int)piVar1 + 0x12) | 1;
    return 0;
  }
  if (param_1[0x8b] == 0) {
    uVar3 = (**(code **)(*param_1 + 0x40))(0);
    if ((uVar3 & 0x20) == 0) {
      return 1;
    }
    param_1[0x87] = 2;
    iVar2 = FUN_004214c0(DAT_004495cc,2,*(ushort *)((int)param_1 + 0x256) - 1);
    param_1[0x86] = iVar2;
    param_1[0x88] = -(param_1[0x8a] >> 1);
    param_1[0x89] = 0;
    FUN_004210a0(param_1,0x11 - (uint)(*(ushort *)((int)param_1 + 10) < 7),(short)param_1[0x95]);
  }
  else {
    if (param_1[0x8b] != 1) {
      return 1;
    }
    if (param_1[0x88] != 0) {
      return 1;
    }
    if (*(short *)((int)param_1 + 0xe) == 0x19) {
      (**(code **)(*piVar1 + 0x50))(0,0xd);
      piVar1[0x87] = 0;
      iVar2 = FUN_004214c0(DAT_004495cc,0,1);
      piVar1[0x86] = iVar2;
      piVar1[0x88] = -param_1[0x8a];
      uVar4 = *(ushort *)(param_1 + 0x95);
      iVar2 = 9 - (uint)(uVar4 < 7);
    }
    else {
      (**(code **)(*piVar1 + 0x50))(0,0xe);
      piVar1[0x87] = 0;
      iVar2 = FUN_004214c0(DAT_004495cc,0,2);
      piVar1[0x86] = iVar2;
      piVar1[0x88] = -param_1[0x8a];
      uVar4 = *(ushort *)(param_1 + 0x95);
      iVar2 = 0xb - (uint)(uVar4 < 7);
    }
    FUN_004210a0(param_1,iVar2,uVar4);
    (**(code **)(*param_1 + 0x50))(0,0xb);
  }
  param_1[0x8b] = param_1[0x8b] + 1;
  return 1;
}


// ==== FUN_0041d540 @ 0041d540 size=144

undefined4 __thiscall FUN_0041d540(void *this,uint param_1,short param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  if ((*(char *)((param_1 & 0xffff) + 0x1d1 + (int)this) == '\0') &&
     (*(undefined1 *)((param_1 & 0xffff) + 0x1d1 + (int)this) = 1, *(short *)((int)this + 600) == 0)
     ) {
    iVar2 = *(int *)((int)this + 4);
    uVar1 = FUN_004378e0(DAT_004495ac,5);
    if ((uint)*(byte *)(iVar2 + 0x54c) <= uVar1 + 1) {
      iVar2 = FUN_00420100(this,0x44be90);
      iVar3 = 0;
      iVar2 = iVar2 >> 1;
      if (0 < iVar2) {
        psVar4 = &DAT_0044be90;
        do {
          if (*psVar4 == param_2) break;
          iVar3 = iVar3 + 1;
          psVar4 = psVar4 + 1;
        } while (iVar3 < iVar2);
      }
      if (iVar3 < iVar2) {
        *(short *)((int)this + 600) = param_2;
        return 1;
      }
    }
  }
  return 0;
}


// ==== FUN_0041d5d0 @ 0041d5d0 size=495

void __fastcall FUN_0041d5d0(int *param_1)

{
  int *piVar1;
  void *this;
  short sVar2;
  int iVar3;
  int iVar4;
  int local_8;
  int local_4;
  
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  sVar2 = (-(ushort)(*(short *)((int)param_1 + 0xe) != 0x1b) & 2) + 0x1c;
  *(short *)((int)param_1 + 0xe) = sVar2;
  iVar3 = *(int *)(*DAT_004495c0 + 0xc88);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar3;
  param_1[0x8a] = iVar3;
  param_1[0x87] = 0;
  iVar3 = FUN_004214c0(DAT_004495cc,0,(sVar2 != 0x1c) + 9);
  param_1[0x86] = iVar3;
  param_1[0x88] = -param_1[0x8a];
  param_1[0x89] = 0;
  param_1[0x8c] = 0;
  piVar1 = param_1 + 0x8d;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x7fc),
                       (int)*(short *)(*DAT_004495c0 + 0x7fe));
  *piVar1 = iVar3;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  param_1[0x92] = 0;
  iVar3 = param_1[0x2c];
  if (param_1[0x2c] <= *(int *)(iVar4 + 0xb0)) {
    iVar3 = *(int *)(iVar4 + 0xb0);
  }
  FUN_0041a1c0(piVar1,iVar3);
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x2c] = param_1[0x2c] + *(int *)(*DAT_004495c0 + 0xbc0);
  *(int *)(iVar4 + 0xb0) = *(int *)(iVar4 + 0xb0) + *(int *)(*DAT_004495c0 + 0xbc0);
  this = *(void **)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xaf8);
  local_8 = (int)*(short *)(*DAT_004495c0 + 0xafa);
  local_4 = *(int *)((int)this + 0x1c);
  FUN_0041a1c0(param_1 + 0x93,local_4);
  FUN_0041a1c0(&local_8,local_4);
  iVar4 = *(int *)((int)this + 0x1c) + *(int *)(*DAT_004495c0 + 0xbc0);
  *(int *)((int)this + 0x1c) = iVar4;
  FUN_00417160(this,local_8,CONCAT22((short)((uint)iVar4 >> 0x10),(short)param_1[0x95]));
  (**(code **)(*param_1 + 0x50))(0,4);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),(short)param_1[0x95]);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  return;
}


// ==== FUN_0041d7c0 @ 0041d7c0 size=137

undefined4 __fastcall FUN_0041d7c0(void *param_1)

{
  int iVar1;
  int iVar2;
  
  FUN_0041a090(param_1,0);
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  iVar2 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar2;
  *(int *)(iVar1 + 0x228) = iVar2;
  if (*(int *)((int)param_1 + 0x228) < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    return 0;
  }
  if ((*(int *)((int)param_1 + 0x22c) == 0) &&
     (*(int *)((int)param_1 + 0x228) <= *(int *)((int)param_1 + 0x250) >> 1)) {
    iVar1 = FUN_004214c0(DAT_004495cc,0,1);
    *(int *)((int)param_1 + 0x218) = iVar1;
    *(int *)((int)param_1 + 0x22c) = *(int *)((int)param_1 + 0x22c) + 1;
  }
  return 1;
}


