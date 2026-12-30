// ==== FUN_0041d850 @ 0041d850 size=556

void __fastcall FUN_0041d850(void *param_1)

{
  short sVar1;
  int *piVar2;
  undefined2 extraout_var;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
  *(undefined2 *)((int)param_1 + 0x5c) = *(undefined2 *)((int)param_1 + 0x54);
  *(undefined2 *)((int)param_1 + 0x58) = *(undefined2 *)((int)param_1 + 0x54);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfd | 5;
  *(undefined4 *)((int)param_1 + 0x40) = 0;
  *(undefined4 *)((int)param_1 + 0x44) = 0;
  *(byte *)((int)param_1 + 0x48) = *(byte *)((int)param_1 + 0x48) & 0xf0;
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  *(undefined1 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)((int)param_1 + 0x4c) = 0;
  *(undefined2 *)((int)param_1 + 0x4e) = 0;
  *(undefined2 *)((int)param_1 + 0x50) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined2 *)((int)param_1 + 0x62) = 0;
  *(undefined2 *)((int)param_1 + 0x60) = 0;
  *(undefined2 *)((int)param_1 + 100) = 0;
  *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
  *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x25;
  *(undefined4 *)((int)param_1 + 0x230) = 0;
  *(undefined4 *)((int)param_1 + 0x234) = 0;
  *(undefined4 *)((int)param_1 + 0x23c) = 0;
  *(undefined4 *)((int)param_1 + 0x240) = 0;
  *(undefined4 *)((int)param_1 + 0x248) = 0;
  *(undefined4 *)((int)param_1 + 0x24c) = 0;
  *(undefined4 *)((int)param_1 + 0x250) = 0;
  switch((short)piVar2[2]) {
  case 0x14:
  case 0x24:
  case 0x25:
  case 0x26:
    *(undefined4 *)((int)param_1 + 0x238) = *(undefined4 *)(*DAT_004495c0 + 0x890);
    uVar5 = *(undefined4 *)(*DAT_004495c0 + 0x89c);
    break;
  default:
    goto switchD_0041d925_caseD_15;
  case 0x21:
    *(undefined4 *)((int)param_1 + 0x238) = *(undefined4 *)(*DAT_004495c0 + 0x894);
    uVar5 = *(undefined4 *)(*DAT_004495c0 + 0x8a0);
    break;
  case 0x28:
  case 0x29:
  case 0x3d:
  case 0x3e:
    *(undefined4 *)((int)param_1 + 0x238) = *(undefined4 *)(*DAT_004495c0 + 0x898);
    uVar5 = *(undefined4 *)(*DAT_004495c0 + 0x8a4);
  }
  *(undefined4 *)((int)param_1 + 0x244) = uVar5;
switchD_0041d925_caseD_15:
  uVar3 = FUN_004215e0(DAT_004495cc);
  piVar2[0x13] = uVar3;
  iVar4 = FUN_004214c0(DAT_004495cc,uVar3,-1);
  piVar2[0x12] = iVar4;
  piVar2[0x15] = 1;
  piVar2[0x14] = -*(int *)(*DAT_004495c0 + 0xcdc);
  *(undefined2 *)(piVar2 + 0x11) = *(undefined2 *)((int)param_1 + 10);
  (**(code **)(*piVar2 + 0x2c))(1);
  if ((((*(short *)((int)param_1 + 0x54) <= (short)piVar2[0x10]) &&
       (sVar1 = (short)piVar2[2], sVar1 != 0x3e)) && (sVar1 != 0x25)) && (sVar1 != 0x26)) {
    if ((((short)piVar2[0x10] <= *(short *)((int)param_1 + 0x54)) && (sVar1 != 0x3d)) &&
       ((sVar1 != 0x28 && (sVar1 != 0x29)))) {
      iVar4 = *piVar2;
      uVar3 = FUN_004378e0(DAT_004495ac,100);
      (**(code **)(iVar4 + 0x58))(1,(-(uint)(uVar3 < 0x32) & 0xfffffffc) + 10);
      FUN_004210a0(param_1,0x1a,0);
      return;
    }
    (**(code **)(*piVar2 + 0x58))(1,10);
    FUN_004210a0(param_1,0x1a,0);
    return;
  }
  (**(code **)(*piVar2 + 0x58))(1,6);
  FUN_004210a0(param_1,0x1a,0);
  return;
}


// ==== FUN_0041dac0 @ 0041dac0 size=117

undefined4 __fastcall FUN_0041dac0(void *param_1)

{
  int iVar1;
  int iVar2;
  
  FUN_00419e30(param_1,*(int *)((int)param_1 + 0x238));
  FUN_00419ef0(param_1,*(int *)((int)param_1 + 0x244));
  if (*(int *)((int)param_1 + 0x1fc) == 1000000) {
    return 0;
  }
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  if (*(int *)(iVar1 + 0x50) == 0) {
    iVar2 = FUN_004214c0(DAT_004495cc,*(int *)(iVar1 + 0x4c),-1);
    *(int *)(iVar1 + 0x48) = iVar2;
    *(int *)(iVar1 + 0x50) = -*(int *)(*DAT_004495c0 + 0xcdc);
  }
  return 1;
}


// ==== FUN_0041db40 @ 0041db40 size=327

void __fastcall FUN_0041db40(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  *(undefined2 *)((int)param_1 + 0xe) = 0x22;
  piVar1 = param_1 + 0x91;
  iVar3 = *(int *)(*DAT_004495c0 + 0xcb4);
  param_1[0x94] = iVar3;
  param_1[0x8a] = iVar3;
  param_1[0x8b] = 0;
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8a8),
                       (int)*(short *)(*DAT_004495c0 + 0x8aa));
  *piVar1 = iVar3;
  piVar2 = param_1 + 0x92;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8ac),
                       (int)*(short *)(*DAT_004495c0 + 0x8ae));
  *piVar2 = iVar3;
  iVar3 = param_1[0x41];
  FUN_0041a1c0(piVar1,iVar3);
  FUN_0041a1c0(piVar2,iVar3);
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  param_1[0x41] = param_1[0x41] + *(int *)(*DAT_004495c0 + 0xbec);
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb24);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar3 + 0x70));
  *(int *)(iVar3 + 0x70) = *(int *)(iVar3 + 0x70) + *(int *)(*DAT_004495c0 + 0xbec);
  (**(code **)(*param_1 + 0x50))(0,0x10);
  FUN_004210a0(param_1,0x21,0);
  return;
}


// ==== FUN_0041dc90 @ 0041dc90 size=312

undefined4 __fastcall FUN_0041dc90(void *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int local_8;
  int local_4;
  
  FUN_00419ef0(param_1,*(int *)((int)param_1 + 0x244));
  FUN_00419f30(param_1,*(int *)((int)param_1 + 0x248));
  iVar4 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar4;
  if (iVar4 < 1) {
    return 0;
  }
  iVar3 = *(int *)((int)param_1 + 0x22c);
  if (((-1 < iVar3) && (iVar3 < 4)) && (iVar4 < ((4 - iVar3) * *(int *)((int)param_1 + 0x250)) / 5))
  {
    uVar1 = FUN_004378e0(DAT_004495ac,8);
    iVar4 = 0;
    do {
      local_8 = (int)*(short *)((int)param_1 + 0x54);
      local_4 = (int)*(short *)((int)param_1 + 0x56);
      uVar2 = iVar4 + uVar1 & 0x80000007;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffff8) + 1;
      }
      FUN_00426a80(&local_8,&local_4,uVar2);
      iVar3 = (**(code **)(*DAT_00449598 + 4))(0,local_8,local_4);
      if ((iVar3 != 0) && (iVar3 = (**(code **)*DAT_00449598)(0,local_8,local_4), iVar3 == 0)) {
        *(undefined2 *)((int)param_1 + 0x5c) = (undefined2)local_8;
        *(undefined2 *)((int)param_1 + 0x5e) = (undefined2)local_4;
        FUN_00425540(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
        break;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    *(int *)((int)param_1 + 0x22c) = *(int *)((int)param_1 + 0x22c) + 1;
  }
  return 1;
}


// ==== FUN_0041ddd0 @ 0041ddd0 size=595

void __fastcall FUN_0041ddd0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  
  *(undefined2 *)((int)param_1 + 0xe) = 0x27;
  piVar3 = param_1 + 0x8e;
  iVar4 = *(int *)(*DAT_004495c0 + 0xcb8);
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x8b] = 0;
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8b0),
                       (int)*(short *)(*DAT_004495c0 + 0x8b2));
  *piVar3 = iVar4;
  piVar1 = param_1 + 0x8f;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8b4),
                       (int)*(short *)(*DAT_004495c0 + 0x8b6));
  *piVar1 = iVar4;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8b8),
                       (int)*(short *)(*DAT_004495c0 + 0x8ba));
  param_1[0x90] = iVar4;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8bc),
                       (int)*(short *)(*DAT_004495c0 + 0x8be));
  param_1[0x91] = iVar4;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8c0),
                       (int)*(short *)(*DAT_004495c0 + 0x8c2));
  param_1[0x92] = iVar4;
  iVar4 = param_1[0x44];
  FUN_0041a1c0(piVar3,iVar4);
  FUN_0041a1c0(piVar1,iVar4);
  FUN_0041a1c0(param_1 + 0x90,iVar4);
  FUN_0041a1c0(param_1 + 0x91,iVar4);
  piVar2 = param_1 + 0x92;
  FUN_0041a1c0(piVar2,iVar4);
  *piVar3 = *piVar3 / param_1[0x94];
  *piVar1 = *piVar1 / param_1[0x94];
  param_1[0x90] = param_1[0x90] / param_1[0x94];
  param_1[0x91] = param_1[0x91] / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  param_1[0x44] = param_1[0x44] + *(int *)(*DAT_004495c0 + 0xbf0);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb28);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar4 + 0x7c));
  *(int *)(iVar4 + 0x7c) = *(int *)(iVar4 + 0x7c) + *(int *)(*DAT_004495c0 + 0xbf0);
  piVar3 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(undefined2 *)(piVar3 + 0x11) = *(undefined2 *)((int)param_1 + 10);
  (**(code **)(*piVar3 + 0x30))(1);
  (**(code **)(*param_1 + 0x58))(0,10);
  (**(code **)(*param_1 + 0x50))(0,0x11);
  if (*(short *)((int)param_1 + 10) == (short)DAT_004491dc) {
    iVar4 = FUN_004035b0(DAT_004495b0,0x1d,100);
    param_1[0x98] = iVar4;
  }
  return;
}


// ==== FUN_0041e030 @ 0041e030 size=122

undefined4 __fastcall FUN_0041e030(int *param_1)

{
  int iVar1;
  
  FUN_00419e30(param_1,param_1[0x8e]);
  FUN_00419e70(param_1,param_1[0x8f]);
  FUN_00419eb0(param_1,param_1[0x90]);
  FUN_00419ef0(param_1,param_1[0x91]);
  FUN_00419f30(param_1,param_1[0x92]);
  iVar1 = param_1[0x8a];
  param_1[0x8a] = iVar1 + -1;
  if (iVar1 + -1 < 1) {
    (**(code **)(*param_1 + 0x5c))(0,2);
    (**(code **)(*param_1 + 0x84))();
    return 0;
  }
  return 1;
}


// ==== FUN_0041e0b0 @ 0041e0b0 size=429

void __fastcall FUN_0041e0b0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  *(undefined2 *)((int)param_1 + 0xe) = 0x20;
  iVar3 = *(int *)(*DAT_004495c0 + 0xcbc);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar3;
  param_1[0x8a] = iVar3;
  param_1[0x87] = 10;
  iVar3 = FUN_004214c0(DAT_004495cc,10,-1);
  param_1[0x86] = iVar3;
  param_1[0x89] = 1;
  param_1[0x88] = -param_1[0x94];
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  piVar1 = param_1 + 0x91;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8c4),
                       (int)*(short *)(*DAT_004495c0 + 0x8c6));
  *piVar1 = iVar3;
  piVar2 = param_1 + 0x92;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8c8),
                       (int)*(short *)(*DAT_004495c0 + 0x8ca));
  *piVar2 = iVar3;
  iVar3 = param_1[0x3c];
  FUN_0041a1c0(piVar1,iVar3);
  FUN_0041a1c0(piVar2,iVar3);
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  param_1[0x3c] = param_1[0x3c] + *(int *)(*DAT_004495c0 + 0xbf4);
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb2c);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar3 + 0x5c));
  *(int *)(iVar3 + 0x5c) = *(int *)(iVar3 + 0x5c) + *(int *)(*DAT_004495c0 + 0xbf4);
  *(undefined2 *)
   (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4) + 0x44) =
       *(undefined2 *)((int)param_1 + 10);
  (**(code **)(*param_1 + 0x58))(0,0);
  (**(code **)(*param_1 + 0x50))(0,0x12);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  FUN_004210a0(param_1,0x1e,0);
  return;
}


// ==== FUN_0041e260 @ 0041e260 size=254

undefined4 __fastcall FUN_0041e260(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  FUN_00419ef0(param_1,param_1[0x91]);
  FUN_00419f30(param_1,param_1[0x92]);
  iVar3 = param_1[0x8a] + -1;
  param_1[0x8a] = iVar3;
  if (iVar3 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    (**(code **)(*param_1 + 0x5c))(0,10);
    (**(code **)(*param_1 + 0x84))();
    piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + 0x54);
    *(undefined2 *)(piVar1 + 0x11) = *(undefined2 *)((int)param_1 + 10);
    piVar1[0x16] = 0;
    (**(code **)(*piVar1 + 0x2c))(1);
    (**(code **)(*piVar1 + 0x2c))(2);
    (**(code **)(*piVar1 + 0x2c))(3);
    (**(code **)(*piVar1 + 0x2c))(4);
    return 0;
  }
  iVar2 = param_1[0x8b];
  if (((-1 < iVar2) && (iVar2 < 3)) &&
     (iVar2 = (3 - iVar2) * param_1[0x94], iVar3 < (int)(iVar2 + (iVar2 >> 0x1f & 3U)) >> 2)) {
    iVar2 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    iVar3 = param_1[0x8b];
    param_1[0x86] = iVar2;
    param_1[0x8b] = iVar3 + 1;
    if (iVar3 + 1 == 2) {
      FUN_004210a0(param_1,0x1e,0);
    }
  }
  return 1;
}


// ==== FUN_0041e360 @ 0041e360 size=414

void __fastcall FUN_0041e360(void *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int iVar4;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
  *(undefined2 *)((int)param_1 + 0x5c) = *(undefined2 *)((int)param_1 + 0x54);
  *(undefined2 *)((int)param_1 + 0x58) = *(undefined2 *)((int)param_1 + 0x54);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfd | 5;
  *(undefined4 *)((int)param_1 + 0x40) = 0;
  *(undefined4 *)((int)param_1 + 0x44) = 0;
  *(byte *)((int)param_1 + 0x48) = *(byte *)((int)param_1 + 0x48) & 0xf0;
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  *(undefined1 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)((int)param_1 + 0x4c) = 0;
  *(undefined2 *)((int)param_1 + 0x4e) = 0;
  *(undefined2 *)((int)param_1 + 0x50) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined2 *)((int)param_1 + 0x62) = 0;
  *(undefined2 *)((int)param_1 + 0x60) = 0;
  *(undefined2 *)((int)param_1 + 100) = 0;
  *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
  *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  piVar1 = (int *)((int)param_1 + 0x240);
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x29;
  uVar3 = *(undefined4 *)(*DAT_004495c0 + 0xcc0);
  *(undefined4 *)((int)param_1 + 0x22c) = 0;
  *(undefined4 *)((int)param_1 + 0x250) = uVar3;
  *(undefined4 *)((int)param_1 + 0x228) = uVar3;
  *(undefined4 *)((int)param_1 + 0x230) = 0;
  *(undefined4 *)((int)param_1 + 0x234) = 0;
  *(undefined4 *)((int)param_1 + 0x23c) = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8cc),
                       (int)*(short *)(*DAT_004495c0 + 0x8ce));
  *piVar1 = iVar4;
  *(undefined4 *)((int)param_1 + 0x248) = 0;
  *(undefined4 *)((int)param_1 + 0x238) = 0;
  *(undefined4 *)((int)param_1 + 0x244) = 0;
  FUN_0041a1c0(piVar1,*(int *)((int)param_1 + 0xec));
  *piVar1 = *piVar1 / *(int *)((int)param_1 + 0x250);
  *(int *)((int)param_1 + 0xec) = *(int *)((int)param_1 + 0xec) + *(int *)(*DAT_004495c0 + 0xbf8);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  *(int *)((int)param_1 + 0x24c) = *(int *)(*DAT_004495c0 + 0xb30);
  FUN_0041a1c0((int *)((int)param_1 + 0x24c),*(int *)(iVar4 + 0x58));
  *(int *)(iVar4 + 0x58) = *(int *)(iVar4 + 0x58) + *(int *)(*DAT_004495c0 + 0xbf8);
  *(undefined2 *)(iVar2 + 0x44) = *(undefined2 *)((int)param_1 + 10);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  FUN_004210a0(param_1,0x22,0);
  return;
}


// ==== FUN_0041e500 @ 0041e500 size=53

undefined4 __fastcall FUN_0041e500(void *param_1)

{
  int iVar1;
  
  FUN_00419eb0(param_1,*(int *)((int)param_1 + 0x240));
  iVar1 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar1;
  if (iVar1 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    return 0;
  }
  return 1;
}


// ==== FUN_0041e540 @ 0041e540 size=537

void __fastcall FUN_0041e540(int param_1)

{
  int *piVar1;
  int *piVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined4 uVar4;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)(param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)(param_1 + 10)));
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(param_1 + 0x54);
  *(undefined2 *)(param_1 + 0x58) = *(undefined2 *)(param_1 + 0x54);
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xfd | 5;
  *(undefined4 *)(param_1 + 0x40) = 0;
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(byte *)(param_1 + 0x48) = *(byte *)(param_1 + 0x48) & 0xf0;
  *(undefined1 *)(param_1 + 0x49) = 0;
  *(undefined1 *)(param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x4e) = 0;
  *(undefined2 *)(param_1 + 0x50) = 0;
  *(undefined1 *)(param_1 + 0x52) = 0;
  *(undefined2 *)(param_1 + 0x62) = 0;
  *(undefined2 *)(param_1 + 0x60) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x5e) = *(undefined2 *)(param_1 + 0x56);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(param_1 + 0x56);
  piVar1 = (int *)(param_1 + 0x240);
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
  *(undefined2 *)(param_1 + 0xe) = 0x2b;
  uVar4 = *(undefined4 *)(*DAT_004495c0 + 0xcc4);
  *(undefined4 *)(param_1 + 0x22c) = 0;
  *(undefined4 *)(param_1 + 0x250) = uVar4;
  *(undefined4 *)(param_1 + 0x228) = uVar4;
  *(undefined4 *)(param_1 + 0x230) = 0;
  *(undefined4 *)(param_1 + 0x234) = 0;
  *(undefined4 *)(param_1 + 0x23c) = 0;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8d0),
                       (int)*(short *)(*DAT_004495c0 + 0x8d2));
  *piVar1 = iVar3;
  iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8d4),
                       (int)*(short *)(*DAT_004495c0 + 0x8d6));
  *(int *)(param_1 + 0x248) = iVar3;
  *(undefined4 *)(param_1 + 0x238) = 0;
  *(undefined4 *)(param_1 + 0x244) = 0;
  iVar3 = *(int *)(param_1 + 0xe0);
  FUN_0041a1c0(piVar1,iVar3);
  FUN_0041a1c0((int *)(param_1 + 0x248),iVar3);
  *piVar1 = *piVar1 / *(int *)(param_1 + 0x250);
  *(int *)(param_1 + 0x248) = *(int *)(param_1 + 0x248) / *(int *)(param_1 + 0x250);
  *(int *)(param_1 + 0xe0) = *(int *)(param_1 + 0xe0) + *(int *)(*DAT_004495c0 + 0xbfc);
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  *(int *)(param_1 + 0x24c) = *(int *)(*DAT_004495c0 + 0xb34);
  FUN_0041a1c0((int *)(param_1 + 0x24c),*(int *)(iVar3 + 0x4c));
  *(int *)(iVar3 + 0x4c) = *(int *)(iVar3 + 0x4c) + *(int *)(*DAT_004495c0 + 0xbfc);
  *(undefined2 *)(piVar2 + 0x11) = *(undefined2 *)(param_1 + 10);
  (**(code **)(*piVar2 + 0x2c))(0);
  (**(code **)(*piVar2 + 0x50))(0,0);
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xfe;
  if (*(short *)(param_1 + 10) == (short)DAT_004491dc) {
    uVar4 = FUN_004035b0(DAT_004495b0,0x1f,100);
    *(undefined4 *)(param_1 + 0x260) = uVar4;
  }
  return;
}


// ==== FUN_0041e760 @ 0041e760 size=67

undefined4 __fastcall FUN_0041e760(void *param_1)

{
  int iVar1;
  
  FUN_00419eb0(param_1,*(int *)((int)param_1 + 0x240));
  FUN_00419f30(param_1,*(int *)((int)param_1 + 0x248));
  iVar1 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar1;
  if (iVar1 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    return 0;
  }
  return 1;
}


// ==== FUN_0041e7b0 @ 0041e7b0 size=530

void __fastcall FUN_0041e7b0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  
  *(undefined2 *)((int)param_1 + 0xe) = 0x2d;
  iVar5 = *(int *)(*DAT_004495c0 + 0xcc8);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar5;
  param_1[0x8a] = iVar5;
  uVar4 = FUN_004215e0(DAT_004495cc);
  param_1[0x87] = uVar4;
  iVar5 = FUN_004214c0(DAT_004495cc,uVar4,-1);
  param_1[0x86] = iVar5;
  param_1[0x89] = 1;
  param_1[0x88] = -(param_1[0x94] / 2);
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  param_1[0x8e] = 0;
  param_1[0x8f] = 0;
  piVar1 = param_1 + 0x90;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8d8),
                       (int)*(short *)(*DAT_004495c0 + 0x8da));
  *piVar1 = iVar5;
  piVar2 = param_1 + 0x91;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8dc),
                       (int)*(short *)(*DAT_004495c0 + 0x8de));
  *piVar2 = iVar5;
  piVar3 = param_1 + 0x92;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8e0),
                       (int)*(short *)(*DAT_004495c0 + 0x8e2));
  *piVar3 = iVar5;
  iVar5 = param_1[0x3a];
  FUN_0041a1c0(piVar1,iVar5);
  FUN_0041a1c0(piVar2,iVar5);
  FUN_0041a1c0(piVar3,iVar5);
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  *piVar3 = *piVar3 / param_1[0x94];
  param_1[0x3a] = param_1[0x3a] + *(int *)(*DAT_004495c0 + 0xc00);
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb38);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar5 + 0x54));
  *(int *)(iVar5 + 0x54) = *(int *)(iVar5 + 0x54) + *(int *)(*DAT_004495c0 + 0xc00);
  *(undefined2 *)
   (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4) + 0x44) =
       *(undefined2 *)((int)param_1 + 10);
  (**(code **)(*param_1 + 0x58))(0,2);
  (**(code **)(*param_1 + 0x50))(0,0x12);
  if (*(short *)((int)param_1 + 10) == (short)DAT_004491dc) {
    iVar5 = FUN_004035b0(DAT_004495b0,0x20,100);
    param_1[0x98] = iVar5;
  }
  return;
}


// ==== FUN_0041e9d0 @ 0041e9d0 size=167

undefined4 __fastcall FUN_0041e9d0(int *param_1)

{
  int iVar1;
  
  FUN_00419eb0(param_1,param_1[0x90]);
  FUN_00419ef0(param_1,param_1[0x91]);
  FUN_00419f30(param_1,param_1[0x92]);
  iVar1 = param_1[0x8a];
  param_1[0x8a] = iVar1 + -1;
  if (iVar1 + -1 < 1) {
    (**(code **)(*param_1 + 0x5c))(0,8);
    (**(code **)(*param_1 + 0x84))();
    return 0;
  }
  if ((param_1[0x8b] == 0) && (param_1[0x88] == 0)) {
    iVar1 = FUN_004214c0(DAT_004495cc,param_1[0x87],-1);
    param_1[0x86] = iVar1;
    param_1[0x88] = -param_1[0x8a];
    param_1[0x8b] = param_1[0x8b] + 1;
  }
  return 1;
}


// ==== FUN_0041ea80 @ 0041ea80 size=563

void __fastcall FUN_0041ea80(void *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  uint uVar4;
  int iVar5;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
  *(byte *)((int)param_1 + 0x48) = *(byte *)((int)param_1 + 0x48) & 0xf0;
  *(undefined2 *)((int)param_1 + 0x5c) = *(undefined2 *)((int)param_1 + 0x54);
  *(undefined2 *)((int)param_1 + 0x58) = *(undefined2 *)((int)param_1 + 0x54);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfd | 5;
  *(undefined4 *)((int)param_1 + 0x40) = 0;
  *(undefined4 *)((int)param_1 + 0x44) = 0;
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  *(undefined1 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)((int)param_1 + 0x4c) = 0;
  *(undefined2 *)((int)param_1 + 0x4e) = 0;
  *(undefined2 *)((int)param_1 + 0x50) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined2 *)((int)param_1 + 0x62) = 0;
  *(undefined2 *)((int)param_1 + 0x60) = 0;
  *(undefined2 *)((int)param_1 + 100) = 0;
  *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
  *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  *(undefined2 *)((int)param_1 + 0xe) = 0x2f;
  uVar3 = *(undefined4 *)(*DAT_004495c0 + 0xccc);
  *(undefined4 *)((int)param_1 + 0x22c) = 0;
  *(undefined4 *)((int)param_1 + 0x250) = uVar3;
  *(undefined4 *)((int)param_1 + 0x228) = uVar3;
  uVar4 = FUN_004215e0(DAT_004495cc);
  piVar2[0x13] = uVar4;
  iVar5 = FUN_004214c0(DAT_004495cc,uVar4,-1);
  piVar2[0x12] = iVar5;
  piVar2[0x15] = 0;
  piVar1 = (int *)((int)param_1 + 0x238);
  piVar2[0x14] = -(*(int *)((int)param_1 + 0x250) / 2);
  *(undefined4 *)((int)param_1 + 0x230) = 0;
  *(undefined4 *)((int)param_1 + 0x234) = 0;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8e4),
                       (int)*(short *)(*DAT_004495c0 + 0x8e6));
  *piVar1 = iVar5;
  *(undefined4 *)((int)param_1 + 0x23c) = 0;
  *(undefined4 *)((int)param_1 + 0x240) = 0;
  iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8e8),
                       (int)*(short *)(*DAT_004495c0 + 0x8ea));
  *(int *)((int)param_1 + 0x244) = iVar5;
  *(undefined4 *)((int)param_1 + 0x248) = 0;
  iVar5 = *(int *)((int)param_1 + 0x10c);
  FUN_0041a1c0(piVar1,iVar5);
  FUN_0041a1c0((int *)((int)param_1 + 0x244),iVar5);
  *piVar1 = *piVar1 / *(int *)((int)param_1 + 0x250);
  *(int *)((int)param_1 + 0x244) = *(int *)((int)param_1 + 0x244) / *(int *)((int)param_1 + 0x250);
  *(int *)((int)param_1 + 0x10c) = *(int *)((int)param_1 + 0x10c) + *(int *)(*DAT_004495c0 + 0xc04);
  iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  *(int *)((int)param_1 + 0x24c) = *(int *)(*DAT_004495c0 + 0xb3c);
  FUN_0041a1c0((int *)((int)param_1 + 0x24c),*(int *)(iVar5 + 0x78));
  *(int *)(iVar5 + 0x78) = *(int *)(iVar5 + 0x78) + *(int *)(*DAT_004495c0 + 0xc04);
  *(undefined2 *)(piVar2 + 0x11) = *(undefined2 *)((int)param_1 + 10);
  (**(code **)(*piVar2 + 0x2c))(1);
  (**(code **)(*piVar2 + 0x58))(1,10);
  FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),0);
  return;
}


// ==== FUN_0041ecc0 @ 0041ecc0 size=153

undefined4 __fastcall FUN_0041ecc0(void *param_1)

{
  int iVar1;
  int iVar2;
  
  FUN_00419e30(param_1,*(int *)((int)param_1 + 0x238));
  FUN_00419ef0(param_1,*(int *)((int)param_1 + 0x244));
  iVar2 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar2;
  if (iVar2 < 1) {
    return 0;
  }
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  if ((*(int *)((int)param_1 + 0x22c) == 0) && (*(int *)(iVar2 + 0x50) == 0)) {
    iVar1 = FUN_004214c0(DAT_004495cc,*(int *)(iVar2 + 0x4c),-1);
    *(int *)(iVar2 + 0x48) = iVar1;
    *(int *)(iVar2 + 0x50) = -*(int *)((int)param_1 + 0x228);
    FUN_004210a0(param_1,(uint)(6 < *(ushort *)((int)param_1 + 10)),0);
    *(int *)((int)param_1 + 0x22c) = *(int *)((int)param_1 + 0x22c) + 1;
  }
  return 1;
}


// ==== FUN_0041ed60 @ 0041ed60 size=489

void __fastcall FUN_0041ed60(int param_1)

{
  int *piVar1;
  undefined2 extraout_var;
  int iVar2;
  undefined4 uVar3;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)(param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)(param_1 + 10)));
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(param_1 + 0x54);
  *(undefined2 *)(param_1 + 0x58) = *(undefined2 *)(param_1 + 0x54);
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xfd | 5;
  *(undefined4 *)(param_1 + 0x40) = 0;
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(byte *)(param_1 + 0x48) = *(byte *)(param_1 + 0x48) & 0xf0;
  *(undefined1 *)(param_1 + 0x49) = 0;
  *(undefined1 *)(param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x4e) = 0;
  *(undefined2 *)(param_1 + 0x50) = 0;
  *(undefined1 *)(param_1 + 0x52) = 0;
  *(undefined2 *)(param_1 + 0x62) = 0;
  *(undefined2 *)(param_1 + 0x60) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x5e) = *(undefined2 *)(param_1 + 0x56);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(param_1 + 0x56);
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
  piVar1[0x13] = 7;
  iVar2 = FUN_004214c0(DAT_004495cc,7,-1);
  piVar1[0x12] = iVar2;
  piVar1[0x15] = 1;
  piVar1[0x14] = -*(int *)(*DAT_004495c0 + 0xcdc);
  *(undefined2 *)(param_1 + 0xe) = 0x35;
  *(undefined4 *)(param_1 + 0x230) = 0;
  *(undefined4 *)(param_1 + 0x234) = 0;
  *(undefined4 *)(param_1 + 0x23c) = 0;
  *(undefined4 *)(param_1 + 0x240) = 0;
  *(undefined4 *)(param_1 + 0x24c) = 0;
  *(undefined4 *)(param_1 + 0x250) = 0;
  switch((short)piVar1[2]) {
  case 0x17:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x34:
  case 0x35:
    *(undefined4 *)(param_1 + 0x238) = *(undefined4 *)(*DAT_004495c0 + 0x8f8);
    *(undefined4 *)(param_1 + 0x244) = *(undefined4 *)(*DAT_004495c0 + 0x900);
    uVar3 = *(undefined4 *)(*DAT_004495c0 + 0x908);
    break;
  default:
    goto switchD_0041ee62_caseD_18;
  case 0x22:
  case 0x23:
    *(undefined4 *)(param_1 + 0x238) = *(undefined4 *)(*DAT_004495c0 + 0x8fc);
    *(undefined4 *)(param_1 + 0x244) = *(undefined4 *)(*DAT_004495c0 + 0x904);
    uVar3 = *(undefined4 *)(*DAT_004495c0 + 0x90c);
  }
  *(undefined4 *)(param_1 + 0x248) = uVar3;
switchD_0041ee62_caseD_18:
  *(undefined2 *)(piVar1 + 0x11) = *(undefined2 *)(param_1 + 10);
  (**(code **)(*piVar1 + 0x2c))(1);
  switch((short)piVar1[2]) {
  case 0x17:
  case 0x1e:
  case 0x1f:
  case 0x20:
    iVar2 = *piVar1;
    uVar3 = 2;
    break;
  default:
    goto switchD_0041eefe_caseD_18;
  case 0x1b:
  case 0x23:
  case 0x34:
  case 0x35:
    (**(code **)(*piVar1 + 0x58))(1,6);
    goto switchD_0041eefe_caseD_18;
  case 0x1c:
  case 0x1d:
  case 0x22:
    iVar2 = *piVar1;
    uVar3 = 10;
  }
  (**(code **)(iVar2 + 0x58))(1,uVar3);
switchD_0041eefe_caseD_18:
  if (*(short *)(param_1 + 10) == (short)DAT_004491dc) {
    uVar3 = FUN_004035b0(DAT_004495b0,0x1b,100);
    *(undefined4 *)(param_1 + 0x260) = uVar3;
  }
  return;
}


// ==== FUN_0041efb0 @ 0041efb0 size=133

undefined4 __fastcall FUN_0041efb0(void *param_1)

{
  int iVar1;
  int iVar2;
  
  FUN_00419e30(param_1,*(int *)((int)param_1 + 0x238));
  FUN_00419ef0(param_1,*(int *)((int)param_1 + 0x244));
  FUN_00419f30(param_1,*(int *)((int)param_1 + 0x248));
  if (*(int *)((int)param_1 + 0x1fc) == 1000000) {
    return 0;
  }
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)((int)param_1 + 0x254) * 4);
  if (*(int *)(iVar1 + 0x50) == 0) {
    iVar2 = FUN_004214c0(DAT_004495cc,*(int *)(iVar1 + 0x4c),-1);
    *(int *)(iVar1 + 0x48) = iVar2;
    *(int *)(iVar1 + 0x50) = -*(int *)(*DAT_004495c0 + 0xcdc);
  }
  return 1;
}


// ==== FUN_0041f040 @ 0041f040 size=818

void __fastcall FUN_0041f040(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  *(ushort *)((int)param_1 + 0xe) = (-(ushort)(*(short *)((int)param_1 + 0xe) != 0x30) & 2) + 0x31;
  if ((short)piVar2[2] == 0x15) {
    iVar3 = 0;
    psVar4 = (short *)(piVar2[1] + 0x53e);
    do {
      if (((int)(short)param_1[0x15] == (int)psVar4[-1] + (int)(short)piVar2[0x10]) &&
         ((int)*(short *)((int)param_1 + 0x56) == (int)*(short *)((int)piVar2 + 0x42) + (int)*psVar4
         )) {
        (**(code **)(*piVar2 + 0x30))(iVar3 + 1);
        break;
      }
      iVar3 = iVar3 + 1;
      psVar4 = psVar4 + 2;
    } while (iVar3 < 4);
    param_1[0x94] = *(int *)(*DAT_004495c0 + 0xcd0);
    *(short *)((int)param_1 + 0x256) = (short)piVar2[0x11];
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8ec),
                         (int)*(short *)(*DAT_004495c0 + 0x8ee));
    param_1[0x8d] = iVar5;
    iVar5 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8f0),
                         (int)*(short *)(*DAT_004495c0 + 0x8f2));
    param_1[0x8f] = iVar5;
    param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb40);
    switch(iVar3) {
    case 0:
    case 3:
      (**(code **)(*param_1 + 0x5c))(0,10);
      break;
    case 1:
    case 2:
      (**(code **)(*param_1 + 0x5c))(0,6);
    }
    iVar3 = (**(code **)(*piVar2 + 0x34))(1);
    if ((((iVar3 == 0) && (iVar3 = (**(code **)(*piVar2 + 0x34))(2), iVar3 == 0)) &&
        (iVar3 = (**(code **)(*piVar2 + 0x34))(3), iVar3 == 0)) &&
       (iVar3 = (**(code **)(*piVar2 + 0x34))(4), iVar3 == 0)) {
      *(undefined2 *)(piVar2 + 0x11) = 0;
      piVar2[0x16] = 1;
    }
  }
  else if ((short)piVar2[2] == 0x33) {
    piVar2[0x16] = 1;
    param_1[0x94] = *(int *)(*DAT_004495c0 + 0xcd4);
    iVar3 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x8f4),
                         (int)*(short *)(*DAT_004495c0 + 0x8f6));
    param_1[0x8f] = iVar3;
    param_1[0x8d] = 0;
    *(undefined2 *)((int)param_1 + 0x256) = 0;
    if (*(short *)((int)param_1 + 0xe) == 0x31) {
      param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb44);
      (**(code **)(*param_1 + 0x5c))(0,6);
    }
    else {
      iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)DAT_004491da * 4);
      *(int *)(iVar3 + 400 + (uint)*(ushort *)((int)param_1 + 10) * 4) =
           *(int *)(iVar3 + 400 + (uint)*(ushort *)((int)param_1 + 10) * 4) + 1;
      param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb48);
      (**(code **)(*param_1 + 0x5c))(0,10);
    }
  }
  param_1[0x8b] = 0;
  param_1[0x8a] = param_1[0x94];
  param_1[0x8c] = 0;
  param_1[0x8e] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  param_1[0x92] = 0;
  iVar3 = param_1[0x3d];
  piVar2 = param_1 + 0x8f;
  FUN_0041a1c0(piVar2,iVar3);
  piVar1 = param_1 + 0x8d;
  FUN_0041a1c0(piVar1,iVar3);
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  param_1[0x3d] = param_1[0x3d] + *(int *)(*DAT_004495c0 + 0xc08);
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar3 + 0x60));
  *(int *)(iVar3 + 0x60) = *(int *)(iVar3 + 0x60) + *(int *)(*DAT_004495c0 + 0xc08);
  (**(code **)(*param_1 + 0x50))(0,0x13);
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  if (*(short *)((int)param_1 + 10) == (short)DAT_004491dc) {
    iVar3 = FUN_004035b0(DAT_004495b0,0x1c,100);
    param_1[0x98] = iVar3;
  }
  return;
}


// ==== FUN_0041f390 @ 0041f390 size=204

undefined4 __fastcall FUN_0041f390(int *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (*(ushort *)((int)param_1 + 0x256) != 0) {
    uVar2 = (uint)*(ushort *)((int)param_1 + 0x256);
    iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + uVar2 * 4);
    if (param_1[uVar2 + 0x4a] < 200000) {
      iVar5 = 199999;
      iVar4 = 0;
      iVar3 = param_1[0x8d];
    }
    else if (param_1[uVar2 + 0x4a] < 800000) {
      iVar3 = param_1[0x8d];
      iVar5 = 799999;
      iVar4 = 200000;
    }
    else {
      iVar3 = param_1[0x8d];
      iVar5 = 1000000;
      iVar4 = 800000;
    }
    iVar4 = FUN_00419f70(param_1,iVar3,uVar2,iVar4,iVar5);
    iVar3 = param_1[0x8c];
    param_1[0x8c] = iVar3 + iVar4;
    *(int *)(iVar1 + 0x230) = iVar3 + iVar4;
  }
  FUN_00419e70(param_1,param_1[0x8f]);
  iVar1 = param_1[0x8a];
  param_1[0x8a] = iVar1 + -1;
  if (iVar1 + -1 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    (**(code **)(*param_1 + 0x84))();
    return 0;
  }
  return 1;
}


// ==== FUN_0041f460 @ 0041f460 size=726

void __fastcall FUN_0041f460(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  undefined2 extraout_var;
  int iVar4;
  int iStack_c;
  int aiStack_8 [2];
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xf0;
  *(short *)(param_1 + 0x17) = (short)param_1[0x15];
  *(short *)(param_1 + 0x16) = (short)param_1[0x15];
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfd | 5;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  *(undefined1 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x13) = 0;
  *(undefined2 *)((int)param_1 + 0x4e) = 0;
  *(undefined2 *)(param_1 + 0x14) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined2 *)((int)param_1 + 0x62) = 0;
  *(undefined2 *)(param_1 + 0x18) = 0;
  *(undefined2 *)(param_1 + 0x19) = 0;
  *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
  *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
  aiStack_8[0] = (int)*(short *)(*(int *)(iVar4 + 4) + 0x53c) + (int)*(short *)(iVar4 + 0x40);
  iStack_c = (int)*(short *)(*(int *)(iVar4 + 4) + 0x53e) + (int)*(short *)(iVar4 + 0x42);
  FUN_0041f950(param_1,aiStack_8,&iStack_c);
  (**(code **)(*param_1 + 0x7c))(aiStack_8[0],iStack_c,0);
  *(undefined2 *)((int)param_1 + 0xe) = 0x37;
  piVar1 = param_1 + 0x90;
  iVar4 = *(int *)(*DAT_004495c0 + 0xcd8);
  param_1[0x8b] = 0;
  param_1[0x94] = iVar4;
  param_1[0x8a] = iVar4;
  param_1[0x8c] = 0;
  param_1[0x8d] = 0;
  param_1[0x8f] = 0;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x910),
                       (int)*(short *)(*DAT_004495c0 + 0x912));
  *piVar1 = iVar4;
  piVar2 = param_1 + 0x8e;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x914),
                       (int)*(short *)(*DAT_004495c0 + 0x916));
  *piVar2 = iVar4;
  piVar3 = param_1 + 0x91;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x918),
                       (int)*(short *)(*DAT_004495c0 + 0x91a));
  *piVar3 = iVar4;
  iVar4 = FUN_00437960(DAT_004495ac,(int)*(short *)(*DAT_004495c0 + 0x91c),
                       (int)*(short *)(*DAT_004495c0 + 0x91e));
  param_1[0x92] = iVar4;
  iVar4 = param_1[0x45];
  FUN_0041a1c0(piVar1,iVar4);
  FUN_0041a1c0(piVar2,iVar4);
  FUN_0041a1c0(piVar3,iVar4);
  FUN_0041a1c0(param_1 + 0x92,iVar4);
  *piVar1 = *piVar1 / param_1[0x94];
  *piVar2 = *piVar2 / param_1[0x94];
  *piVar3 = *piVar3 / param_1[0x94];
  param_1[0x92] = param_1[0x92] / param_1[0x94];
  param_1[0x45] = param_1[0x45] + *(int *)(*DAT_004495c0 + 0xc0c);
  iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
  param_1[0x93] = *(int *)(*DAT_004495c0 + 0xb4c);
  FUN_0041a1c0(param_1 + 0x93,*(int *)(iVar4 + 0x80));
  *(int *)(iVar4 + 0x80) = *(int *)(iVar4 + 0x80) + *(int *)(*DAT_004495c0 + 0xc0c);
  (**(code **)(*param_1 + 0x84))();
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfe;
  if (*(short *)((int)param_1 + 10) == (short)DAT_004491dc) {
    iVar4 = FUN_004035b0(DAT_004495b0,0x19,100);
    param_1[0x98] = iVar4;
  }
  return;
}


// ==== FUN_0041f740 @ 0041f740 size=362

undefined4 __fastcall FUN_0041f740(void *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int local_8;
  int local_4;
  
  FUN_00419eb0(param_1,*(int *)((int)param_1 + 0x240));
  FUN_00419e30(param_1,*(int *)((int)param_1 + 0x238));
  FUN_00419ef0(param_1,*(int *)((int)param_1 + 0x244));
  FUN_00419f30(param_1,*(int *)((int)param_1 + 0x248));
  iVar3 = *(int *)((int)param_1 + 0x228) + -1;
  *(int *)((int)param_1 + 0x228) = iVar3;
  if (iVar3 < 1) {
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) | 1;
    return 0;
  }
  if (iVar3 < ((9 - *(int *)((int)param_1 + 0x22c)) * *(int *)((int)param_1 + 0x250)) / 10) {
    uVar1 = FUN_004378e0(DAT_004495ac,8);
    iVar3 = 0;
    do {
      local_8 = (int)*(short *)((int)param_1 + 0x54);
      local_4 = (int)*(short *)((int)param_1 + 0x56);
      uVar4 = iVar3 + uVar1 & 0x80000007;
      if ((int)uVar4 < 0) {
        uVar4 = (uVar4 - 1 | 0xfffffff8) + 1;
      }
      FUN_00426a80(&local_8,&local_4,uVar4);
      iVar2 = (**(code **)(*DAT_00449598 + 4))(0,local_8,local_4);
      if (((iVar2 != 0) && (iVar2 = (**(code **)*DAT_00449598)(0,local_8,local_4), iVar2 == 0)) &&
         (iVar2 = (**(code **)(*DAT_00449598 + 0x38))(local_8,local_4), iVar2 != 0)) {
        *(undefined2 *)((int)param_1 + 0x5c) = (undefined2)local_8;
        *(undefined2 *)((int)param_1 + 0x5e) = (undefined2)local_4;
        FUN_00425540(DAT_004495b8,
                     CONCAT22((short)((uint)iVar2 >> 0x10),*(undefined2 *)((int)param_1 + 10)));
        break;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 8);
    *(int *)((int)param_1 + 0x22c) = *(int *)((int)param_1 + 0x22c) + 1;
  }
  return 1;
}


// ==== FUN_0041f8b0 @ 0041f8b0 size=160

void __fastcall FUN_0041f8b0(int *param_1)

{
  undefined2 extraout_var;
  
  (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)param_1 + 10));
  FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
  *(short *)(param_1 + 0x17) = (short)param_1[0x15];
  *(short *)(param_1 + 0x16) = (short)param_1[0x15];
  *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfd | 5;
  param_1[0x10] = 0;
  *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xf0;
  param_1[0x11] = 0;
  *(undefined1 *)((int)param_1 + 0x49) = 0;
  *(undefined1 *)((int)param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x13) = 0;
  *(undefined2 *)((int)param_1 + 0x4e) = 0;
  *(undefined2 *)(param_1 + 0x14) = 0;
  *(undefined1 *)((int)param_1 + 0x52) = 0;
  *(undefined2 *)((int)param_1 + 0x62) = 0;
  *(undefined2 *)(param_1 + 0x18) = 0;
  *(undefined2 *)(param_1 + 0x19) = 0;
  *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
  *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  FUN_00419950((int)param_1);
  (**(code **)(*param_1 + 0x7c))((int)(short)param_1[0x17],(int)*(short *)((int)param_1 + 0x5e),0);
  (**(code **)(*param_1 + 0x84))();
  return;
}


// ==== FUN_0041f950 @ 0041f950 size=449

void __thiscall FUN_0041f950(void *this,undefined4 *param_1,undefined4 *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *unaff_retaddr;
  int iVar12;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  void *pvStack_1c;
  int iStack_18;
  int iStack_10;
  int iStack_c;
  int *piStack_4;
  
  iVar2 = (**(code **)(*DAT_00449598 + 0x38))(*param_1,*param_2);
  if (iVar2 == 0) {
    iStack_20 = 0xffff;
    iStack_24 = 1;
    iStack_28 = -1;
    bVar1 = false;
    piVar6 = DAT_00449598;
    do {
      iStack_18 = iStack_24 * 8;
      iVar9 = 1;
      iVar2 = 0;
      iVar12 = iStack_28;
      iStack_2c = iStack_28;
      if (0 < iStack_18) {
        do {
          iVar10 = *piStack_4 + iVar12;
          iVar11 = *unaff_retaddr + iStack_2c;
          if (((((iVar10 < piVar6[0x8005] + -1) && (0 < iVar10)) && (iVar11 < piVar6[0x8006] + -1))
              && ((0 < iVar11 &&
                  (iVar3 = (**(code **)(*piVar6 + 0x38))(iVar10,iVar11), piVar6 = DAT_00449598,
                  iVar3 != 0)))) &&
             (iVar3 = (**(code **)(*DAT_00449598 + 4))
                                (*(undefined1 *)(*(int *)((int)this + 4) + 0x4f8),iVar10,iVar11),
             piVar6 = DAT_00449598, this = pvStack_1c, iVar3 != 0)) {
            bVar1 = true;
            uVar4 = iVar11 - *(short *)((int)pvStack_1c + 0x56);
            uVar7 = (int)uVar4 >> 0x1f;
            uVar5 = iVar10 - *(short *)((int)pvStack_1c + 0x54);
            uVar8 = (int)uVar5 >> 0x1f;
            iVar3 = ((uVar4 ^ uVar7) - uVar7) + ((uVar5 ^ uVar8) - uVar8);
            if (iVar3 < iStack_20) {
              iStack_20 = iVar3;
              iStack_10 = iVar10;
              iStack_c = iVar11;
            }
          }
          if ((iStack_24 < iVar12 + iVar9) ||
             (iVar10 = iVar9, iVar11 = iVar2, iVar12 + iVar9 < iStack_28)) {
            iVar10 = 0;
            iVar11 = iVar9;
          }
          iVar9 = iVar10;
          if ((iStack_24 < iStack_2c + iVar11) || (iVar2 = iVar11, iStack_2c + iVar11 < iStack_28))
          {
            iVar2 = 0;
            iVar9 = -iVar11;
          }
          iStack_2c = iStack_2c + iVar2;
          iStack_18 = iStack_18 + -1;
          iVar12 = iVar12 + iVar9;
        } while (iStack_18 != 0);
      }
      iStack_24 = iStack_24 + 1;
      iStack_28 = iStack_28 + -1;
    } while (!bVar1);
    *piStack_4 = iStack_10;
    *unaff_retaddr = iStack_c;
  }
  return;
}


// ==== FUN_0041fb20 @ 0041fb20 size=657

void __thiscall FUN_0041fb20(void *this,ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  ushort *puVar4;
  uint uVar5;
  int iVar6;
  uint local_c;
  
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)param_2 * 4);
  uVar3 = (int)*(short *)((int)this + 0x54) - (int)*(short *)(iVar1 + 0x54);
  uVar5 = (int)uVar3 >> 0x1f;
  if (((int)((uVar3 ^ uVar5) - uVar5) < 7) &&
     (uVar3 = (int)*(short *)((int)this + 0x56) - (int)*(short *)(iVar1 + 0x56),
     uVar5 = (int)uVar3 >> 0x1f, (int)((uVar3 ^ uVar5) - uVar5) < 7)) {
    switch(param_1) {
    case 1:
    case 3:
      uVar3 = (uint)param_3;
      if ((0 < *(int *)(iVar1 + 400 + uVar3 * 4)) ||
         ((*(int *)(iVar1 + 500) != 0 && (799999 < *(int *)(iVar1 + 0x128 + uVar3 * 4))))) {
        *(undefined1 *)(uVar3 + 0x1c4 + iVar1) = 1;
      }
      uVar3 = (uint)param_4;
      if ((0 < *(int *)(iVar1 + 400 + uVar3 * 4)) ||
         ((*(int *)(iVar1 + 500) != 0 && (799999 < *(int *)(iVar1 + 0x128 + uVar3 * 4))))) {
        *(undefined1 *)(uVar3 + 0x1c4 + iVar1) = 1;
        return;
      }
      break;
    case 2:
    case 4:
      uVar3 = (uint)param_3;
      if ((0 < *(int *)(iVar1 + 400 + uVar3 * 4)) ||
         ((*(int *)(iVar1 + 500) != 0 && (799999 < *(int *)(iVar1 + 0x128 + uVar3 * 4))))) {
        *(undefined1 *)(uVar3 + 0x1c4 + iVar1) = 1;
        return;
      }
    }
  }
  else {
    local_c = 1;
    do {
      if ((((((&DAT_004491cc)[local_c] != '\0') && (local_c != param_2)) && (local_c != param_3)) &&
          ((local_c != param_4 &&
           (iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + local_c * 4),
           uVar3 = (int)*(short *)((int)this + 0x54) - (int)*(short *)(iVar1 + 0x54),
           uVar5 = (int)uVar3 >> 0x1f, (int)((uVar3 ^ uVar5) - uVar5) < 7)))) &&
         (uVar3 = (int)*(short *)((int)this + 0x56) - (int)*(short *)(iVar1 + 0x56),
         uVar5 = (int)uVar3 >> 0x1f, (int)((uVar3 ^ uVar5) - uVar5) < 7)) {
        iVar2 = *(int *)(iVar1 + 0x1f0);
        iVar6 = 0;
        if (0 < iVar2) {
          puVar4 = (ushort *)(iVar1 + 0x6c);
          do {
            if (((puVar4[-2] == param_1) && (puVar4[-1] == param_2)) &&
               (((*puVar4 == param_3 && (puVar4[1] == param_4)) ||
                ((*puVar4 == param_4 && (puVar4[1] == param_3)))))) break;
            iVar6 = iVar6 + 1;
            puVar4 = puVar4 + 4;
          } while (iVar6 < iVar2);
        }
        if (iVar2 <= iVar6) {
          if (iVar2 == 8) {
            FUN_00438c50((undefined4 *)(iVar1 + 0x68),(undefined4 *)(iVar1 + 0x70),0x38);
            *(int *)(iVar1 + 0x1f0) = *(int *)(iVar1 + 0x1f0) + -1;
          }
          *(ushort *)(iVar1 + 0x68 + *(int *)(iVar1 + 0x1f0) * 8) = param_1;
          *(ushort *)(iVar1 + 0x6a + *(int *)(iVar1 + 0x1f0) * 8) = param_2;
          *(ushort *)(iVar1 + 0x6c + *(int *)(iVar1 + 0x1f0) * 8) = param_3;
          *(ushort *)(iVar1 + 0x6e + *(int *)(iVar1 + 0x1f0) * 8) = param_4;
          *(int *)(iVar1 + 0x1f0) = *(int *)(iVar1 + 0x1f0) + 1;
        }
      }
      local_c = local_c + 1;
    } while ((int)local_c < 0xd);
  }
  return;
}


// ==== FUN_0041fdd0 @ 0041fdd0 size=185

void FUN_0041fdd0(short param_1,short param_2)

{
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  short *psVar7;
  int local_4;
  
  local_4 = 1;
  do {
    if ((&DAT_004491cc)[local_4] != '\0') {
      iVar4 = 0;
      iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + local_4 * 4);
      iVar2 = *(int *)(iVar1 + 0x1f0);
      if (0 < iVar2) {
        psVar7 = (short *)(iVar1 + 0x68);
        psVar5 = (short *)(iVar1 + 0x6a);
        do {
          if ((*psVar7 == param_1) && ((param_2 == 0 || (*psVar5 == param_2)))) {
            psVar3 = psVar7;
            iVar6 = iVar4;
            if (iVar4 < iVar2 + -1) {
              do {
                iVar6 = iVar6 + 1;
                *(undefined4 *)psVar3 = *(undefined4 *)(psVar3 + 4);
                *(undefined4 *)(psVar3 + 2) = *(undefined4 *)(psVar3 + 6);
                psVar3 = psVar3 + 4;
              } while (iVar6 < *(int *)(iVar1 + 0x1f0) + -1);
            }
            psVar5 = psVar5 + -4;
            iVar4 = iVar4 + -1;
            *(int *)(iVar1 + 0x1f0) = *(int *)(iVar1 + 0x1f0) + -1;
            psVar7 = psVar7 + -4;
          }
          iVar2 = *(int *)(iVar1 + 0x1f0);
          iVar4 = iVar4 + 1;
          psVar5 = psVar5 + 4;
          psVar7 = psVar7 + 4;
        } while (iVar4 < iVar2);
      }
    }
    local_4 = local_4 + 1;
  } while (local_4 < 0xd);
  return;
}


// ==== FUN_0041fe90 @ 0041fe90 size=581

void __thiscall FUN_0041fe90(void *this,undefined2 param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  
  switch(param_1) {
  case 8:
    FUN_0041fdd0(2,*(short *)((int)this + 10));
    if (*(ushort *)((int)this + 10) == DAT_004491da) {
      FUN_00419ef0(this,*(int *)(*DAT_004495c0 + 0x4dc));
    }
    *(undefined4 *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + 0xcc) + 0x58) = 0;
    return;
  case 10:
    FUN_0041fdd0(3,*(short *)((int)this + 10));
    FUN_0041fdd0(4,*(short *)((int)this + 10));
    if (*(ushort *)((int)this + 10) == DAT_004491dc._2_2_) {
      uVar1 = (uint)DAT_004491da;
      iVar3 = *(int *)((int)this + uVar1 * 4 + 0x128);
      if (iVar3 < 800000) {
        if (iVar3 < 200000) {
          FUN_00419f70(this,*(int *)(*DAT_004495c0 + 0x4e0),uVar1,0,199999);
        }
        else {
          FUN_00419f70(this,*(int *)(*DAT_004495c0 + 0x4e0),uVar1,200000,799999);
        }
        piVar2 = (int *)((int)this + (uint)DAT_004491da * 4 + 400);
        *piVar2 = *piVar2 + 1;
      }
      else {
        FUN_00419f70(this,*(int *)(*DAT_004495c0 + 0x4e0),uVar1,800000,1000000);
        *(undefined4 *)((int)this + 500) = 1;
        *(undefined1 *)(DAT_004491da + 0x1c4 + (int)this) = 1;
      }
      *(int *)((int)this + (uint)DAT_004491da * 4 + 0x15c) =
           *(int *)((int)this + (uint)DAT_004491da * 4 + 0x15c) + 1;
      FUN_00419ef0(this,*(int *)(*DAT_004495c0 + 0x4e4));
      return;
    }
    break;
  case 0xc:
    if (*(ushort *)((int)this + 10) == DAT_004491e0) {
      FUN_00419ef0(this,*(int *)(*DAT_004495c0 + 0x4e8));
      return;
    }
    break;
  case 0xe:
    iVar3 = *(int *)((int)this + (uint)DAT_004491e2 * 4 + 0x128);
    if (iVar3 < 800000) {
      if (iVar3 < 200000) {
        iVar3 = *(int *)(*DAT_004495c0 + 0x4f0);
        goto LAB_00420089;
      }
    }
    else {
      FUN_0041fdd0(1,*(short *)((int)this + 10));
      iVar3 = *(int *)(*DAT_004495c0 + 0x4ec);
LAB_00420089:
      FUN_00419ef0(this,iVar3);
    }
    if (((DAT_004491e2 == DAT_004491dc._2_2_) && (*(ushort *)((int)this + 10) == DAT_004491e0)) ||
       ((DAT_004491e2 == DAT_004491e0 && (*(ushort *)((int)this + 10) == DAT_004491dc._2_2_)))) {
      FUN_00419ef0(this,*(int *)(*DAT_004495c0 + 0x4f4));
    }
  }
  return;
}


// ==== FUN_00420100 @ 00420100 size=413

int __thiscall FUN_00420100(void *this,int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined2 *puVar8;
  int *local_18;
  int local_14;
  uint local_10;
  
  local_18 = (int *)((int)this + 0x160);
  local_14 = 0;
  local_10 = 1;
  do {
    if ((((local_10 != *(ushort *)((int)this + 10)) && ((&DAT_004491cc)[local_10] != '\0')) &&
        (local_10 != DAT_004491da)) && (local_10 != DAT_004491dc._2_2_)) {
      iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (-0x15c - (int)this) + (int)local_18);
      if (local_10 == *(ushort *)((int)this + 600)) {
        iVar5 = 0x7fffffff;
      }
      else {
        iVar6 = *DAT_004495c0;
        iVar1 = *(int *)(iVar6 + 0x4c0);
        iVar2 = *(int *)(iVar6 + 0x4c4);
        iVar3 = *(int *)(iVar6 + 0x4c8);
        iVar6 = *(int *)(iVar6 + 0x4cc);
        uVar4 = FUN_004378e0(DAT_004495ac,0x3e9);
        iVar5 = uVar4 * iVar6 + ((1000000 - *(int *)(iVar5 + 0x20c)) / 1000) * iVar2 +
                ((1000000 - local_18[-0xd]) / 1000) * iVar3 + iVar1 * *local_18;
      }
      iVar6 = local_14 + 1;
      if (0 < local_14) {
        puVar8 = (undefined2 *)(param_1 + local_14 * 2);
        piVar7 = (int *)(&DAT_0044bea4 + local_14 * 4);
        do {
          if (iVar5 <= *piVar7) break;
          local_14 = local_14 + -1;
          *puVar8 = puVar8[-1];
          piVar7[1] = *piVar7;
          puVar8 = puVar8 + -1;
          piVar7 = piVar7 + -1;
        } while (0 < local_14);
      }
      *(short *)(param_1 + local_14 * 2) = (short)local_10;
      *(int *)(&DAT_0044bea8 + local_14 * 4) = iVar5;
      local_14 = iVar6;
    }
    local_10 = local_10 + 1;
    local_18 = local_18 + 1;
    if (0xc < (int)local_10) {
      return local_14;
    }
  } while( true );
}


// ==== FUN_004202a0 @ 004202a0 size=2490

int __thiscall FUN_004202a0(void *this,ushort param_1,char *param_2)

{
  ushort uVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte *pbVar10;
  ushort *puVar11;
  bool bVar12;
  int local_10;
  int local_8;
  
  local_10 = 0;
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)param_1 * 4);
  switch((short)piVar2[2]) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    local_8 = 0xb;
    pbVar10 = (byte *)(param_2 + 1);
    do {
      iVar5 = local_8 * 3 + 0x10b;
      if (local_8 != 0xe) {
        iVar4 = *(int *)((int)this + (uint)param_1 * 4 + 0x128);
        if ((*(short *)(*DAT_004495c0 + 0x14 + iVar5 * 8) * 1000 <= iVar4) &&
           (iVar4 < *(short *)(*DAT_004495c0 + 0x16 + iVar5 * 8) * 1000)) {
          if (param_1 != (ushort)DAT_004491dc) goto LAB_004203a0;
          if (((local_8 != 0x16) && (local_8 != 0x12)) && (local_8 != 0x13)) {
            if (local_8 == 0x11) {
              if (799999 < iVar4) {
LAB_004203a0:
                uVar1 = *(ushort *)((int)this + 10);
                if (uVar1 < 7) {
                  if (param_1 < 7) goto LAB_004203bc;
                  if (6 < uVar1) goto LAB_004203b6;
                }
                else {
LAB_004203b6:
                  if (6 < param_1) {
LAB_004203bc:
                    if (((local_8 == 0x10) || (local_8 == 0x11)) || (local_8 == 0x12))
                    goto LAB_00420628;
                  }
                }
                if (((local_8 != 0x13) ||
                    ((((DAT_004491dc._2_2_ != 0 && (DAT_004491e0 == 0)) && (DAT_004491da != param_1)
                      ) && (*(char *)(uVar1 + 0x1d1 + (int)piVar2) == '\0')))) &&
                   (((local_8 != 0x16 && (local_8 != 0x12)) ||
                    (*(int *)((int)this + local_8 * 4 + 0x7c) < 0x3e9)))) {
                  if (local_8 == 0x14) {
                    iVar4 = 0;
                    if (0 < *(int *)((int)this + 0x1f0)) {
                      puVar11 = (ushort *)((int)this + 0x6a);
                      do {
                        if (*puVar11 == param_1) break;
                        iVar4 = iVar4 + 1;
                        puVar11 = puVar11 + 4;
                      } while (iVar4 < *(int *)((int)this + 0x1f0));
                    }
                    if (iVar4 != *(int *)((int)this + 0x1f0)) goto LAB_00420490;
                  }
                  else if (local_8 == 0xd) {
                    if ((*(short *)((int)piVar2 + 0xe) == 0x20) ||
                       (*(short *)((int)piVar2 + 0xe) == 0x22)) {
LAB_00420490:
                      pbVar10[-1] = (byte)local_8;
                      if ((*(int *)((int)this + 0x20c) <
                           *(short *)(*DAT_004495c0 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + iVar5 * 8 + 2) * 1000 <=
                          *(int *)((int)this + 0x20c))) {
                        bVar7 = 0;
                      }
                      else {
                        bVar7 = 1;
                      }
                      bVar7 = (*pbVar10 ^ bVar7) & 1 ^ *pbVar10;
                      *pbVar10 = bVar7;
                      if ((*(int *)((int)this + 0x208) <
                           *(short *)(*DAT_004495c0 + 4 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 6 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x208))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      bVar9 = cVar6 << 1;
                      *pbVar10 = bVar9 | bVar7 & 0xfd;
                      if ((*(int *)((int)this + 0x1fc) <
                           *(short *)(*DAT_004495c0 + 8 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 10 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x1fc))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      bVar8 = cVar6 << 2;
                      *pbVar10 = bVar8 | bVar9 | bVar7 & 0xf9;
                      if ((*(int *)((int)this + 0x200) <
                           *(short *)(*DAT_004495c0 + 0xc + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 0xe + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x200))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      *pbVar10 = cVar6 << 3 | bVar8 | bVar9 | bVar7 & 0xf1;
                      if ((*(int *)((int)this + 0x204) <
                           *(short *)(*DAT_004495c0 + 0x10 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 0x12 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x204))) {
                        cVar3 = '\0';
                      }
                      else {
                        cVar3 = '\x01';
                      }
                      local_10 = local_10 + 1;
                      *pbVar10 = cVar3 << 4 | cVar6 << 3 | bVar8 | bVar9 | bVar7 & 0xe1;
                      pbVar10 = pbVar10 + 2;
                    }
                  }
                  else if (local_8 != 0x12) goto LAB_00420490;
                }
              }
            }
            else if ((local_8 != 0xb) || (199999 < iVar4)) goto LAB_004203a0;
          }
        }
      }
LAB_00420628:
      local_8 = local_8 + 1;
      if (0x17 < local_8) {
        return local_10;
      }
    } while( true );
  default:
    goto switchD_004202e6_caseD_d;
  case 0x14:
  case 0x21:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x28:
  case 0x29:
  case 0x3d:
  case 0x3e:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\'';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x15:
    iVar5 = (**(code **)(*piVar2 + 0x34))(1);
    if ((((iVar5 == 0) && (iVar5 = (**(code **)(*piVar2 + 0x34))(2), iVar5 == 0)) &&
        (iVar5 = (**(code **)(*piVar2 + 0x34))(3), iVar5 == 0)) &&
       (iVar5 = (**(code **)(*piVar2 + 0x34))(4), iVar5 == 0)) {
      return 0;
    }
    bVar8 = param_2[1];
    *param_2 = '\x1e';
    bVar9 = bVar8 | 0xf;
    param_2[1] = bVar9;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xabc) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xabe) * 1000 <= *(int *)((int)this + 0x204))) {
LAB_00420bcf:
      bVar7 = 0;
      bVar9 = bVar9 & 0xef;
    }
    else {
      bVar7 = 0x10;
      bVar9 = bVar8 & 0xef | 0xf;
    }
    goto LAB_00420c3f;
  case 0x17:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x22:
  case 0x23:
  case 0x34:
  case 0x35:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '(';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x30:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + 0x54);
    iVar5 = (**(code **)(*piVar2 + 0x34))(1);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(2);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(3);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(4);
    if (iVar5 != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\x1d';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xaa8) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaaa) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar9 = cVar6 << 1;
    param_2[1] = bVar9 | bVar7 & 0xfd | 1;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaac) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaae) * 1000 <= *(int *)((int)this + 0x1fc))) {
      bVar8 = 0;
    }
    else {
      bVar8 = 1;
    }
    bVar8 = (bVar8 | 2) << 2;
    param_2[1] = bVar8 | bVar9 | bVar7 & 0xf9 | 1;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xab0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xab2) * 1000 <= *(int *)((int)this + 0x204))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    param_2[1] = cVar6 << 4 | bVar8 | bVar9 | bVar7 & 0xe9 | 1;
    return 1;
  case 0x31:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '$';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x32:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\x1b';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xab4) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xab6) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar7 = cVar6 << 1 | bVar7 & 0xfd | 1;
    param_2[1] = bVar7;
    if ((*(short *)(*DAT_004495c0 + 0xab8) * 1000 <= *(int *)((int)this + 0x1fc)) &&
       (*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaba) * 1000)) {
      bVar9 = 1;
      goto LAB_00420a6b;
    }
    goto LAB_00420a69;
  case 0x33:
    if (piVar2[0x16] != 0) {
      return 0;
    }
    bVar12 = *(ushort *)((int)this + 10) != DAT_004491da;
    bVar8 = param_2[1];
    bVar9 = bVar8 | 0xf;
    param_2[1] = bVar9;
    *param_2 = (bVar12 - 1U & 0xfd) + 0x21;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xabc) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xabe) * 1000 <= *(int *)((int)this + 0x204))) goto LAB_00420bcf;
    bVar7 = 0x10;
    bVar9 = bVar8 & 0xef | 0xf;
    goto LAB_00420c3f;
  case 0x36:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\"';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xa98) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xa9a) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar7 = cVar6 << 1 | bVar7 & 0xfd | 1;
    param_2[1] = bVar7;
    if ((*(short *)(*DAT_004495c0 + 0xa9c) * 1000 <= *(int *)((int)this + 0x1fc)) &&
       (*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xa9e) * 1000)) {
      bVar9 = 1;
      goto LAB_00420a6b;
    }
LAB_00420a69:
    bVar9 = 0;
LAB_00420a6b:
    param_2[1] = (bVar9 | 6) << 2 | bVar7 & 0xfb;
    return 1;
  case 0x37:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '%';
    param_2[1] = bVar7 | 3;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaa0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaa2) * 1000 <= *(int *)((int)this + 0x1fc))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    param_2[1] = cVar6 << 2 | bVar7 & 0xfb | 3;
    if ((*(int *)((int)this + 0x200) < *(short *)(*DAT_004495c0 + 0xaa4) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaa6) * 1000 <= *(int *)((int)this + 0x200))) {
      bVar9 = 0;
    }
    else {
      bVar9 = 1;
    }
    param_2[1] = (bVar9 | 2) << 3 | cVar6 << 2 | bVar7 & 0xf3 | 3;
    goto LAB_00420c44;
  case 0x38:
  case 0x3c:
    bVar9 = param_2[1];
    *param_2 = '&';
    param_2[1] = bVar9 | 3;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xac0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xac2) * 1000 <= *(int *)((int)this + 0x1fc))) {
      bVar7 = 0;
    }
    else {
      bVar7 = 1;
    }
    bVar7 = (bVar7 | 6) << 2;
    bVar9 = bVar9 & 0xfb | 3;
LAB_00420c3f:
    bVar7 = bVar7 | bVar9;
    break;
  case 0x39:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\x1c';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x3a:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\x19';
    bVar7 = param_2[1] | 0x1f;
  }
  param_2[1] = bVar7;
LAB_00420c44:
  local_10 = 1;
switchD_004202e6_caseD_d:
  return local_10;
}


// ==== FUN_00420ce0 @ 00420ce0 size=162

void __fastcall FUN_00420ce0(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1[0x88];
  if (iVar1 != 0) {
    if (iVar1 != 1) {
      if (iVar1 == 2) {
        (**(code **)(*param_1 + 0x54))(1,3);
        (**(code **)(*param_1 + 0x54))(2,3);
      }
      if (0 < param_1[0x88]) {
        param_1[0x88] = param_1[0x88] + -1;
        return;
      }
      (**(code **)(*param_1 + 0x2c))(1);
      (**(code **)(*param_1 + 0x2c))(2);
      (**(code **)(*param_1 + 0x54))(1,2);
      (**(code **)(*param_1 + 0x54))(2,2);
      param_1[0x88] = -param_1[0x88];
      return;
    }
    uVar2 = (**(code **)(*param_1 + 0x44))(1);
    if ((uVar2 & 0x20) != 0) {
      (**(code **)(*param_1 + 0x30))(1);
      (**(code **)(*param_1 + 0x30))(2);
      param_1[0x88] = 0;
    }
  }
  return;
}


