// ==== FUN_00409ac0 @ 00409ac0 size=558

void __fastcall FUN_00409ac0(int param_1)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 local_1c;
  
  iVar6 = *(int *)(DAT_0044958c + 0x40);
  iVar8 = *(int *)(iVar6 + (DAT_004491dc & 0xffff) * 4);
  iVar11 = *(int *)(iVar8 + 4);
  iVar7 = *(int *)(DAT_00448fb4 + 0x2b8);
  sVar2 = *(short *)(iVar8 + 0x38);
  sVar3 = *(short *)(iVar11 + 0x4e8);
  iVar14 = *(int *)(DAT_00448fb4 + 700);
  sVar4 = *(short *)(iVar8 + 0x54);
  iVar12 = ((int)*(short *)(iVar11 + 0x4ea) + (int)*(short *)(iVar8 + 0x3a)) - iVar14;
  uVar1 = *(ushort *)(param_1 + 0x22c);
  iVar8 = (uint)*(byte *)(iVar11 + 0x4ef) + iVar12;
  if ((uVar1 == 0) || (0xc < uVar1)) {
    iVar6 = *(int *)(iVar6 + (uint)uVar1 * 4);
    iVar11 = *(int *)(iVar6 + 4);
    iVar13 = ((int)*(short *)(iVar11 + 0x4e8) + (int)*(short *)(iVar6 + 0x38)) - iVar7;
    iVar14 = ((int)*(short *)(iVar11 + 0x4ea) + (int)*(short *)(iVar6 + 0x3a)) - iVar14;
    iVar10 = (uint)*(byte *)(iVar11 + 0x4ee) + iVar13;
    local_1c = (uint)*(byte *)(iVar11 + 0x4ef) + iVar14;
    sVar5 = *(short *)(iVar6 + 0x40);
  }
  else {
    iVar6 = *(int *)(iVar6 + (uint)uVar1 * 4);
    iVar11 = *(int *)(iVar6 + 4);
    iVar13 = ((int)*(short *)(iVar11 + 0x4e8) + (int)*(short *)(iVar6 + 0x38)) - iVar7;
    iVar14 = ((int)*(short *)(iVar11 + 0x4ea) + (int)*(short *)(iVar6 + 0x3a)) - iVar14;
    iVar10 = (uint)*(byte *)(iVar11 + 0x4ee) + iVar13;
    local_1c = (uint)*(byte *)(iVar11 + 0x4ef) + iVar14;
    sVar5 = *(short *)(iVar6 + 0x54);
  }
  iVar6 = *(int *)(param_1 + 0x40);
  iVar11 = *(int *)(param_1 + 0x20) + 0x18;
  if (*(int *)(param_1 + 0x30) + iVar11 < iVar6) {
    *(int *)(param_1 + 0x28) = iVar11;
  }
  else {
    iVar9 = iVar6 - *(int *)(param_1 + 0x30);
    *(int *)(param_1 + 0x28) = iVar9;
    iVar9 = *(int *)(param_1 + 0x30) / 2 + iVar9;
    if ((iVar13 <= iVar9) && (iVar9 <= iVar10)) {
      *(int *)(param_1 + 0x28) = (iVar11 - *(int *)(param_1 + 0x30)) + -0x30;
    }
  }
  iVar10 = *(int *)(param_1 + 0x34);
  iVar13 = *(int *)(param_1 + 0x24) - iVar10 / 2;
  if (iVar13 < 0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
  }
  else if (iVar10 + iVar13 < *(int *)(param_1 + 0x44)) {
    *(int *)(param_1 + 0x2c) = iVar13;
  }
  else {
    *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x44) - iVar10;
  }
  if ((((sVar5 < sVar4) && (*(int *)(param_1 + 0x2c) < iVar8)) &&
      ((iVar14 < iVar8 || (iVar12 < local_1c)))) &&
     (((int)sVar3 + (int)sVar2) - iVar7 <= *(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x30))) {
    *(int *)(param_1 + 0x28) = (iVar11 - *(int *)(param_1 + 0x30)) + -0x30;
  }
  if (*(int *)(param_1 + 0x28) < 0) {
    *(undefined4 *)(param_1 + 0x28) = 0;
  }
  else if (iVar6 < *(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x30)) {
    *(int *)(param_1 + 0x28) = iVar6 - *(int *)(param_1 + 0x30);
  }
  if (*(int *)(param_1 + 0x2c) < 0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    return;
  }
  if (*(int *)(param_1 + 0x44) < *(int *)(param_1 + 0x2c) + iVar10) {
    *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x44) - iVar10;
  }
  return;
}


// ==== FUN_00409cf0 @ 00409cf0 size=69

undefined4 __thiscall FUN_00409cf0(void *this,int *param_1)

{
  if (*(int *)((int)this + 0x230) != 0) {
    if ((*(int *)((int)this + 0x28) <= *param_1) &&
       (*param_1 <= *(int *)((int)this + 0x30) + *(int *)((int)this + 0x28))) {
      if ((*(int *)((int)this + 0x2c) <= param_1[1]) &&
         (param_1[1] <= *(int *)((int)this + 0x34) + *(int *)((int)this + 0x2c))) {
        return 1;
      }
    }
  }
  return 0;
}


// ==== FUN_00409d40 @ 00409d40 size=632

void __fastcall FUN_00409d40(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  char *pcVar8;
  byte bVar9;
  int local_4c;
  int local_48;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  int local_11;
  int local_d;
  
  if (*(int *)(param_1 + 0x230) != 0) {
    iVar4 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar5 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x330),iVar4 + *(int *)(param_1 + 0x28),
                 iVar5 + *(int *)(param_1 + 0x2c),0);
    FUN_004381e5(&DAT_00448dbc,(byte *)s_<C_9>_s_004442f8);
    iVar2 = *(int *)(param_1 + 0x28);
    iVar1 = FUN_0042d140(DAT_00448fb0,*(int *)(param_1 + 0x38),3);
    FUN_0042bb30(DAT_00448fb0,*(int *)(param_1 + 0x38),&DAT_00448dbc,iVar4 + 3 + iVar2,
                 iVar1 / 2 + iVar5 + -1 + *(int *)(param_1 + 0x2c),*(int *)(param_1 + 0x30),0x24,0);
    puVar6 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + 0x9d8);
    puVar7 = (undefined4 *)local_40;
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    *(undefined2 *)puVar7 = *(undefined2 *)puVar6;
    *(undefined1 *)((int)puVar7 + 2) = *(undefined1 *)((int)puVar6 + 2);
    if (((char)stack0xffffffc1 == '\x01') || ((char)stack0xffffffc1 == '\x02')) {
      FUN_0042f020(DAT_0044b9fc,aiStack_29[stack0xffffffc1 & 0xff],local_11 + iVar4,local_d + iVar5,
                   0);
    }
    iVar2 = *(int *)(param_1 + 0x228);
    local_48 = 0;
    if (0 < iVar2) {
      local_4c = param_1 + 0x4a;
      do {
        puVar6 = (undefined4 *)(*(int *)(local_4c + 0x22) * 0x3f + *(int *)(DAT_00449590 + 0x220c));
        puVar7 = (undefined4 *)local_40;
        for (iVar1 = 0xf; iVar1 != 0; iVar1 = iVar1 + -1) {
          *puVar7 = *puVar6;
          puVar6 = puVar6 + 1;
          puVar7 = puVar7 + 1;
        }
        *(undefined2 *)puVar7 = *(undefined2 *)puVar6;
        *(undefined1 *)((int)puVar7 + 2) = *(undefined1 *)((int)puVar6 + 2);
        if ((char)(stack0xffffffc1 >> 8) == '\0') {
          uVar3 = (uint)((char)stack0xffffffc1 == '\x02');
          if (local_48 == iVar2 + -1) {
            bVar9 = 0;
            iVar2 = *(int *)(*DAT_004495c0 + 0x33c + uVar3 * 4);
          }
          else {
            bVar9 = 0x20;
            iVar2 = *(int *)(*DAT_004495c0 + 0x334 + uVar3 * 4);
          }
          FUN_0042f020(DAT_0044b9fc,iVar2,local_11 + -2 + iVar4,local_d + iVar5,bVar9);
          if (local_40[1] == '\0') {
            pcVar8 = s_<C_10>_s_004442ec;
          }
          else {
            pcVar8 = s_<C_11>_s_004442e0;
          }
          FUN_004381e5(&DAT_00448dbc,(byte *)pcVar8);
          iVar2 = FUN_0042d140(DAT_00448fb0,*(int *)(param_1 + 0x38),3);
          FUN_0042bb30(DAT_00448fb0,*(int *)(param_1 + 0x38),&DAT_00448dbc,
                       local_19 / 2 + uVar3 + local_11 + iVar4,
                       (local_15 - iVar2) / 2 + uVar3 + local_d + iVar5,local_19,0x84,0);
        }
        iVar2 = *(int *)(param_1 + 0x228);
        local_48 = local_48 + 1;
        local_4c = local_4c + 0x28;
      } while (local_48 < iVar2);
    }
  }
  return;
}


// ==== FUN_00409fc0 @ 00409fc0 size=12

undefined4 * __fastcall FUN_00409fc0(undefined4 *param_1)

{
  FUN_00409fd0(param_1);
  return param_1;
}


// ==== FUN_00409fd0 @ 00409fd0 size=51

void __fastcall FUN_00409fd0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  longlong lVar3;
  
  puVar2 = param_1;
  for (iVar1 = 0x4e; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  lVar3 = FUN_0042b660(DAT_0044ba00);
  *(longlong *)(param_1 + 0x4e) = lVar3;
  param_1[0x50] = 7;
  return;
}


// ==== FUN_0040a010 @ 0040a010 size=75

void __thiscall FUN_0040a010(void *this,ushort param_1,ushort param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  if ((param_1 == (ushort)DAT_004491dc) || (param_2 == (ushort)DAT_004491dc)) {
    puVar1 = (undefined4 *)((int)this + (uint)param_1 * 0x18);
    *puVar1 = 1;
    puVar1[1] = param_3;
    puVar1 = (undefined4 *)((int)this + (uint)param_2 * 0x18);
    *puVar1 = 1;
    puVar1[1] = param_3;
  }
  return;
}


// ==== FUN_0040a060 @ 0040a060 size=282

void __fastcall FUN_0040a060(int param_1)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  longlong lVar6;
  
  lVar6 = FUN_0042b660(DAT_0044ba00);
  iVar4 = (int)((ulonglong)lVar6 >> 0x20);
  uVar3 = (uint)((uint)lVar6 < *(uint *)(param_1 + 0x138));
  uVar1 = iVar4 - *(int *)(param_1 + 0x13c);
  bVar5 = (int)(uVar1 - uVar3) < 0;
  if ((!bVar5) &&
     ((uVar1 != uVar3 &&
       (SBORROW4(iVar4,*(int *)(param_1 + 0x13c)) != SBORROW4(uVar1,uVar3)) == bVar5 ||
      (0xa2c2a < (uint)lVar6 - *(uint *)(param_1 + 0x138))))) {
    *(longlong *)(param_1 + 0x138) = lVar6;
    puVar2 = (uint *)(param_1 + 0x20);
    iVar4 = 0xc;
    do {
      switch(puVar2[-2]) {
      case 1:
        puVar2[-2] = 2;
        *puVar2 = 0;
        puVar2[1] = 0;
        puVar2[2] = 7;
        break;
      case 2:
        uVar3 = *puVar2;
        *puVar2 = uVar3 + 1;
        uVar3 = puVar2[1] + (uint)(0xfffffffe < uVar3);
        puVar2[1] = uVar3;
        if ((-1 < (int)uVar3) && ((0 < (int)uVar3 || (*puVar2 != 0)))) {
          *puVar2 = 0;
          puVar2[1] = 0;
          uVar3 = puVar2[2];
          puVar2[2] = uVar3 - 1;
          if (uVar3 - 1 == 0) {
            puVar2[-2] = 3;
          }
        }
        break;
      case 3:
        uVar3 = *puVar2;
        *puVar2 = uVar3 + 1;
        uVar3 = puVar2[1] + (uint)(0xfffffffe < uVar3);
        puVar2[1] = uVar3;
        if ((-1 < (int)uVar3) && ((0 < (int)uVar3 || (0x15 < *puVar2)))) {
          *puVar2 = 0;
          puVar2[1] = 0;
          puVar2[-2] = 4;
        }
        break;
      case 4:
        uVar3 = *puVar2;
        *puVar2 = uVar3 + 1;
        uVar3 = puVar2[1] + (uint)(0xfffffffe < uVar3);
        puVar2[1] = uVar3;
        if ((-1 < (int)uVar3) && ((0 < (int)uVar3 || (*puVar2 != 0)))) {
          *puVar2 = 0;
          puVar2[1] = 0;
          uVar3 = puVar2[2];
          puVar2[2] = uVar3 + 1;
          if (uVar3 + 1 == 8) {
            puVar2[-2] = 0;
          }
        }
      }
      puVar2 = puVar2 + 6;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return;
}


// ==== FUN_0040a190 @ 0040a190 size=315

void __fastcall FUN_0040a190(int param_1)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int local_10;
  
  iVar7 = *(int *)(DAT_00448fb4 + 0x2c0);
  iVar8 = *(int *)(DAT_00448fb4 + 0x2c4);
  piVar12 = (int *)(param_1 + 0x18);
  local_10 = 4;
  do {
    if ((*piVar12 != 0) && (*piVar12 != 1)) {
      iVar9 = *(int *)(*(int *)(DAT_0044958c + 0x40) + local_10);
      iVar10 = *(int *)(iVar9 + 4);
      sVar3 = *(short *)(iVar9 + 0x38);
      bVar1 = *(byte *)(iVar10 + 0x4ee);
      sVar4 = *(short *)(iVar10 + 0x4e8);
      iVar11 = FUN_0042d140(DAT_00448fb0,*(int *)(param_1 + 0x140),3);
      bVar2 = *(byte *)(iVar10 + 0x4ef);
      sVar5 = *(short *)(iVar10 + 0x4ea);
      sVar6 = *(short *)(iVar9 + 0x3a);
      FUN_004381e5(&DAT_00448dfc,(byte *)s_<C_0>__d_00444300);
      FUN_0042bb30(DAT_00448fb0,*(int *)(param_1 + 0x140),&DAT_00448dfc,
                   (int)sVar3 + (int)sVar4 + iVar7 * -0x30 + (uint)(bVar1 >> 1),
                   (int)sVar6 + (int)sVar5 + iVar8 * -0x18 + (int)((uint)bVar2 - iVar11) / 2,
                   (uint)*(byte *)(iVar10 + 0x4ee),0x87,piVar12[4]);
    }
    local_10 = local_10 + 4;
    piVar12 = piVar12 + 6;
  } while (local_10 < 0x31);
  return;
}


// ==== FUN_0040a2d0 @ 0040a2d0 size=31

undefined4 * __fastcall FUN_0040a2d0(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  FUN_0040a2f0((int)param_1);
  return param_1;
}


// ==== FUN_0040a2f0 @ 0040a2f0 size=321

void __fastcall FUN_0040a2f0(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  longlong lVar4;
  undefined4 local_30 [8];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  puVar2 = (undefined4 *)(param_1 + 0x3a0);
  for (iVar1 = 9; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)(param_1 + 0x40);
  for (iVar1 = 0xc5; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)(param_1 + 0x18);
  for (iVar1 = 7; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x34) = DAT_00449208;
  *(undefined4 *)(param_1 + 0x38) = DAT_0044920c;
  *(undefined4 *)(param_1 + 0x3c) = DAT_00449210;
  *(undefined2 *)(param_1 + 0x354) = 0x651c;
  *(undefined2 *)(param_1 + 0x356) = 0x549a;
  *(undefined2 *)(param_1 + 0x358) = 0x4418;
  *(undefined2 *)(param_1 + 0x35a) = 0x3396;
  *(undefined2 *)(param_1 + 0x35c) = 0x2314;
  *(undefined4 *)(param_1 + 0x360) = 0;
  *(undefined4 *)(param_1 + 0x364) = 0;
  lVar4 = FUN_0042b660(DAT_0044ba00);
  *(longlong *)(param_1 + 0x368) = lVar4;
  lVar4 = FUN_0042b660(DAT_0044ba00);
  *(longlong *)(param_1 + 0x370) = lVar4;
  *(undefined4 *)(param_1 + 0x378) = 0;
  *(undefined4 *)(param_1 + 0x37c) = 0;
  *(undefined4 *)(param_1 + 0x380) = 0;
  *(undefined4 *)(param_1 + 900) = 0;
  *(undefined4 *)(param_1 + 0x388) = 6;
  *(undefined4 *)(param_1 + 0x38c) = 7;
  *(undefined4 *)(param_1 + 0x390) = 6;
  *(undefined4 *)(param_1 + 0x394) = 0;
  *(undefined4 *)(param_1 + 0x398) = 1;
  *(undefined4 *)(param_1 + 0x39c) = 0;
  puVar2 = (undefined4 *)(DAT_004495c4 + 0x300);
  puVar3 = local_30;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  *(undefined4 *)(param_1 + 0x24) = local_10;
  *(undefined4 *)(param_1 + 0x28) = local_c;
  *(undefined4 *)(param_1 + 0x2c) = local_8;
  *(undefined4 *)(param_1 + 0x30) = local_4;
  return;
}


// ==== FUN_0040a440 @ 0040a440 size=1510

undefined4 __fastcall FUN_0040a440(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  int iVar5;
  void *pvVar6;
  int *piStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00440eca;
  piStack_c = (int *)ExceptionList;
  iVar2 = *DAT_004495c0;
  pvVar6 = (void *)(int)*(short *)(iVar2 + 0x25e);
  ExceptionList = &piStack_c;
  (**(code **)(*DAT_00448fb4 + 0x30))
            ((int)*(short *)(iVar2 + 600),(int)*(short *)(iVar2 + 0x25a),
             (int)*(short *)(iVar2 + 0x25c));
  FUN_0040a2f0((int)param_1);
  piVar4 = piStack_c;
  param_1[0xe7] = (int)piStack_c;
  FUN_0042b8c0(DAT_00448fb0,0,(ushort *)0xff,0xff,(ushort *)0xff,0,0,0);
  FUN_0042b8c0(DAT_00448fb0,1,(ushort *)0xff,0xff,(ushort *)0xff,0,0x54,0xa8);
  FUN_0042b8c0(DAT_00448fb0,2,(ushort *)0xff,0xff,(ushort *)0xff,0x40,0x84,200);
  FUN_0042b8c0(DAT_00448fb0,3,(ushort *)0xff,0xff,(ushort *)0xff,0x60,0xa0,0xe8);
  FUN_0042b8c0(DAT_00448fb0,4,(ushort *)0xc0,0xff,(ushort *)0xff,0x60,0xa0,0xe8);
  FUN_0042b8c0(DAT_00448fb0,5,(ushort *)0xff,0xff,(ushort *)0xff,0x28,0x50,0xa0);
  FUN_0042b8c0(DAT_00448fb0,6,(ushort *)0xff,0xff,(ushort *)0xff,0x38,0x6c,0xb8);
  FUN_0042b8c0(DAT_00448fb0,7,(ushort *)0xc0,0xff,(ushort *)0xff,0x38,0x6c,0xb8);
  FUN_0042b8c0(DAT_00448fb0,8,(ushort *)0xff,0xff,(ushort *)0xff,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,9,(ushort *)0x60,0xa0,(ushort *)0xe8,0x18,0x40,0x68);
  FUN_0042b8c0(DAT_00448fb0,10,(ushort *)0xb8,0xf0,(ushort *)0xf8,0x48,0x78,0xb0);
  FUN_0042b8c0(DAT_00448fb0,0xb,(ushort *)0xff,0xff,(ushort *)0xff,0x48,0x78,0xb0);
  FUN_0042b8c0(DAT_00448fb0,0xc,(ushort *)0xff,0xff,(ushort *)0x0,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,0xd,(ushort *)0xff,0xff,(ushort *)0xff,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,0xe,(ushort *)0xff,0xff,(ushort *)0x0,0,0,0);
  if (*param_1 == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x148,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x757);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_00409fc0(piStack_c);
    }
    *param_1 = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00409fd0((undefined4 *)*param_1);
  if (param_1[1] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0xbc0,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x75f);
    if (piStack_c == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = FUN_00406660((int)piStack_c);
    }
    param_1[1] = iVar2;
    if (iVar2 == 0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00406670(param_1[1]);
  if (param_1[2] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x238,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x767);
    if (piStack_c == (int *)0x0) {
      pvVar3 = (void *)0x0;
    }
    else {
      pvVar3 = FUN_00408ff0(piStack_c);
    }
    param_1[2] = (int)pvVar3;
    if (pvVar3 == (void *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00409000((void *)param_1[2],0x280,piVar4);
  if (param_1[3] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x34,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x76f);
    if (piStack_c == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = FUN_00406b00(piStack_c);
    }
    param_1[3] = (int)piVar4;
    if (piVar4 == (int *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00406b50(param_1[3]);
  if (param_1[4] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x454,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x777);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_004365e0(piStack_c);
    }
    param_1[4] = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
    piStack_c = FUN_00429480(&DAT_00449350,0x454,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x779);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_004365e0(piStack_c);
    }
    param_1[5] = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  iVar2 = param_1[0xdf];
  iVar5 = (**(code **)(*DAT_00448fb4 + 0x3c))();
  FUN_00436670((void *)param_1[4],iVar5,iVar2);
  *(int *)(param_1[4] + 0x44c) = (int)*(short *)(*DAT_004495c0 + 0x3e6);
  FUN_00436a70((void *)param_1[4],0,0,*(short *)(*DAT_004495c0 + 0x25c) + -1,
               *(short *)(*DAT_004495c0 + 0x25e) + -1);
  iVar2 = param_1[0xdf];
  iVar5 = (**(code **)(*DAT_00448fb4 + 0x38))();
  FUN_00436670((void *)param_1[5],iVar5,iVar2);
  *(int *)(param_1[5] + 0x44c) = (int)*(short *)(*DAT_004495c0 + 0x3e6);
  FUN_00436a70((void *)param_1[5],0,0,0x27f,0x1df - *(short *)(*DAT_004495c0 + 0x25e));
  iVar2 = 0x25;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    FUN_0042adf0(DAT_00449590,iVar2,5,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  iVar2 = 0x47;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x52);
  iVar2 = 0x52;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x59);
  ExceptionList = pvVar6;
  return 1;
}


// ==== FUN_0040aa30 @ 0040aa30 size=2547

uint __thiscall FUN_0040aa30(void *this,int *param_1,int *param_2)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  int *piVar6;
  int *piVar7;
  ushort uVar8;
  BOOL BVar9;
  uint uVar10;
  char *pcVar11;
  int iVar12;
  uint uVar13;
  uint *puVar14;
  uint local_4;
  
  piVar7 = param_2;
  piVar6 = param_1;
  puVar1 = (uint *)((int)this + 0x3a0);
  puVar14 = puVar1;
  for (iVar12 = 9; iVar12 != 0; iVar12 = iVar12 + -1) {
    *puVar14 = 0;
    puVar14 = puVar14 + 1;
  }
  *puVar1 = 0;
  *(int *)((int)this + 0x3a8) = *param_1;
  *(int *)((int)this + 0x3ac) = param_1[1];
  iVar12 = param_1[7];
  local_4 = (uint)(param_1[5] == 1);
  bVar4 = false;
  if ((local_4 != 0) || (bVar5 = false, param_1[5] == 2)) {
    bVar5 = true;
  }
  if ((iVar12 == 1) || (iVar12 == 2)) {
    bVar4 = true;
  }
  if ((*(byte *)(param_2 + 1) & 2) != 0) {
    (**(code **)(*DAT_00448fb4 + 0x30))
              (*(undefined4 *)((int)param_2 + 0x3f),*(undefined4 *)((int)param_2 + 0x43),
               *(undefined4 *)((int)param_2 + 0x37),*(undefined4 *)((int)param_2 + 0x3b));
  }
  if ((piVar7[1] & 4U) == 0) {
    if ((piVar7[1] & 8U) != 0) {
      param_2 = DAT_004495c4;
      BVar9 = ClipCursor((RECT *)((int)this + 0x24));
      if (BVar9 != 0) {
        param_2[200] = *(int *)((int)this + 0x24);
        param_2[0xc9] = *(int *)((int)this + 0x28);
        param_2[0xca] = *(int *)((int)this + 0x2c);
        param_2[0xcb] = *(int *)((int)this + 0x30);
      }
    }
  }
  else {
    param_2 = DAT_004495c4;
    BVar9 = ClipCursor((RECT *)((int)piVar7 + 0x3f));
    if (BVar9 != 0) {
      param_2[200] = *(int *)((int)piVar7 + 0x3f);
      param_2[0xc9] = *(int *)((int)piVar7 + 0x43);
      param_2[0xca] = *(int *)((int)piVar7 + 0x47);
      param_2[0xcb] = *(int *)((int)piVar7 + 0x4b);
    }
  }
  if ((iVar12 == 3) && (*(int *)(*(int *)((int)this + 8) + 0x230) != 0)) {
    FUN_00409a60(*(int *)((int)this + 8));
    FUN_004035b0(DAT_004495b0,0x14,100);
    return *puVar1;
  }
  if (((piVar6[1] < (int)*(short *)(*DAT_004495c0 + 0x25a)) &&
      (iVar12 = FUN_00409cf0(*(void **)((int)this + 8),piVar6), iVar12 == 0)) &&
     (iVar12 = FUN_00407260(*(void **)((int)this + 0xc),piVar6), iVar12 == 0)) {
    uVar8 = FUN_0040cd10(0,DAT_00448fb4[0xae] + *piVar6,DAT_00448fb4[0xaf] + piVar6[1]);
    if (uVar8 == 0) {
      *(undefined4 *)((int)this + 0x3a4) = 0;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 4;
      *(ushort *)((int)this + 0x3b8) = uVar8;
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)uVar8 * 4) + 8);
    }
  }
  else {
    iVar12 = FUN_0042ab60(DAT_00449590,*piVar6,piVar6[1]);
    if (iVar12 == 0xffff) {
      iVar12 = *DAT_004495c0;
      if (((int)*(short *)(iVar12 + 0x264) <= *piVar6) &&
         (*piVar6 < (int)*(short *)(iVar12 + 0x268) + (int)*(short *)(iVar12 + 0x264))) {
        if (((int)*(short *)(iVar12 + 0x266) <= piVar6[1]) &&
           (piVar6[1] < (int)*(short *)(iVar12 + 0x26a) + (int)*(short *)(iVar12 + 0x266))) {
          *(undefined4 *)((int)this + 0x3a4) = 3;
          goto LAB_0040acb6;
        }
      }
      *(undefined4 *)((int)this + 0x3a4) = 1;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *(int *)((int)this + 0x3bc) = iVar12;
    }
  }
LAB_0040acb6:
  uVar10 = *(uint *)((int)this + 0x3a4);
  if (((uVar10 == 2) || ((*(byte *)(piVar7 + 1) & 1) == 0)) && (4 < uVar10))
  goto switchD_0040acd7_caseD_1;
  switch(uVar10) {
  case 0:
    if ((DAT_00449218 == 0) && (*(int *)(*(int *)((int)this + 8) + 0x230) == 0)) {
      if ((bVar5) || (bVar4)) {
        uVar10 = 2;
      }
      else {
        uVar10 = 0;
      }
      *puVar1 = uVar10;
      *(int *)((int)this + 0x3b0) = (DAT_00448fb4[0xae] + *piVar6) / 0x30;
      *(int *)((int)this + 0x3b4) = (DAT_00448fb4[0xaf] + piVar6[1]) / 0x18;
      FUN_0040ccb0((int)this);
      return *puVar1;
    }
  case 1:
    goto switchD_0040acd7_caseD_1;
  default:
    if ((*(byte *)(piVar7 + 1) & 1) == 0) goto switchD_0040acd7_caseD_1;
    break;
  case 3:
    if ((DAT_00449218 == 0) && (*(int *)(*(int *)((int)this + 8) + 0x230) == 0)) {
      if ((bVar5) || (bVar4)) {
        uVar10 = 2;
      }
      else {
        uVar10 = 0;
      }
      *puVar1 = uVar10;
      *(int *)((int)this + 0x3b0) =
           ((*piVar6 - (int)*(short *)(*DAT_004495c0 + 0x264)) *
           (*(int *)(DAT_00449598 + 0x20014) + -1)) / (*(short *)(*DAT_004495c0 + 0x268) + -1);
      *(int *)((int)this + 0x3b4) =
           ((piVar6[1] - (int)*(short *)(*DAT_004495c0 + 0x266)) *
           (*(int *)(DAT_00449598 + 0x20018) + -1)) / (*(short *)(*DAT_004495c0 + 0x26a) + -1);
      FUN_0040ccb0((int)this);
      return *puVar1;
    }
    goto switchD_0040acd7_caseD_1;
  case 4:
    if (DAT_00449218 != 0) goto switchD_0040acd7_caseD_1;
    if (*(int *)(*(int *)((int)this + 8) + 0x230) == 0) {
      *puVar1 = -(uint)bVar4 & 2;
      *(int *)((int)this + 0x3b0) = (DAT_00448fb4[0xae] + *piVar6) / 0x30;
      *(int *)((int)this + 0x3b4) = (DAT_00448fb4[0xaf] + piVar6[1]) / 0x18;
      FUN_0040ccb0((int)this);
    }
    if (local_4 == 0) goto switchD_0040acd7_caseD_1;
    uVar8 = *(ushort *)((int)this + 0x3b8);
    if ((uVar8 == 0) || (0xc < uVar8)) {
      FUN_00409060(*(void **)((int)this + 8),2,uVar8,*piVar6,piVar6[1]);
      iVar12 = 0x14;
    }
    else {
      FUN_00409060(*(void **)((int)this + 8),0,uVar8,*piVar6,piVar6[1]);
      iVar12 = 0x14;
    }
    goto LAB_0040b408;
  }
  iVar12 = *piVar7;
  switch(iVar12) {
  case 0x25:
    if (*(int *)(*(int *)((int)this + 0xc) + 0x30) != 0) goto switchD_0040acd7_caseD_1;
    FUN_00404330();
    FUN_00406e90(*(void **)((int)this + 0xc),5);
    FUN_00409a60(*(int *)((int)this + 8));
    iVar12 = 0x14;
    goto LAB_0040b408;
  case 0x26:
    if (*(int *)(*(int *)((int)this + 0xc) + 0x30) != 0) goto switchD_0040acd7_caseD_1;
    FUN_00404330();
    FUN_00406e90(*(void **)((int)this + 0xc),0);
  case 0x28:
    FUN_00409a60(*(int *)((int)this + 8));
    iVar12 = 0x14;
    goto LAB_0040b408;
  case 0x27:
    if (DAT_00449218 == 0) {
      FUN_00404330();
      FUN_00409a60(*(int *)((int)this + 8));
      iVar12 = 0x15;
    }
    else {
      FUN_00404340();
      if (DAT_004495b4[4] < 0x139) {
        pcVar11 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                       0x4a,0xa412,0x138);
      }
      else {
        pcVar11 = *(char **)(*DAT_004495b4 + 0x9c0);
      }
      FUN_004066e0(*(void **)((int)this + 4),pcVar11,-1,1);
      iVar12 = 0x15;
    }
    goto LAB_0040b408;
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
    iVar3 = *(int *)((int)this + 8);
    cVar2 = *(char *)(iVar3 + -0x620 + iVar12 * 0x28);
    if (cVar2 == '\x13') {
      if (*(int *)(iVar3 + 0x234) == 0) {
        FUN_00409a60(iVar3);
        FUN_00409060(*(void **)((int)this + 8),1,0,-1,-1);
        *(undefined4 *)((int)this + 0x3a4) = 2;
        iVar12 = 0x14;
        *puVar1 = 0;
        *(int *)((int)this + 0x3bc) = *piVar7;
      }
      else {
        *(undefined4 *)((int)this + 0x3a4) = 2;
        *puVar1 = 4;
        *(int *)((int)this + 0x3bc) = *piVar7;
        *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
        *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
        *(undefined2 *)((int)this + 0x3ba) = *(undefined2 *)(iVar3 + -0x5fe + *piVar7 * 0x28);
        FUN_00409a60(iVar3);
        iVar12 = 0x14;
      }
    }
    else if (cVar2 == '\"') {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 4;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
      *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)
            (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(iVar3 + 0x22c) * 4) + 8);
      *(uint *)((int)this + 0x3b0) =
           (uint)(byte)(&DAT_00444144)[*(ushort *)(iVar3 + -0x5fe + *piVar7 * 0x28)];
      *(uint *)((int)this + 0x3b4) =
           (uint)(byte)(&DAT_00444154)[*(ushort *)(iVar3 + -0x5fe + *piVar7 * 0x28)];
      FUN_00409a60(iVar3);
      iVar12 = 0x14;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 4;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
      *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)
            (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(iVar3 + 0x22c) * 4) + 8);
      FUN_00409a60(iVar3);
      iVar12 = 0x14;
    }
    goto LAB_0040b408;
  case 0x35:
    FUN_004070e0(*(void **)((int)this + 0xc),1);
    break;
  case 0x36:
    FUN_004070e0(*(void **)((int)this + 0xc),2);
    break;
  case 0x37:
    FUN_004070e0(*(void **)((int)this + 0xc),3);
    break;
  case 0x38:
  case 0x3a:
  case 0x3c:
  case 0x46:
    FUN_00404340();
    goto LAB_0040b3fc;
  case 0x39:
    DAT_004491e4 = 3;
LAB_0040b3fc:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    break;
  case 0x3b:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    FUN_0040fe30();
    DAT_004491e4 = 0x10;
    break;
  case 0x3d:
  case 0x3e:
    FUN_004035b0(DAT_004495b0,0x13,100);
  case 0x3f:
    FUN_00406f50(piVar6,*piVar7);
    return *puVar1;
  case 0x40:
  case 0x41:
    FUN_004035b0(DAT_004495b0,0x13,100);
  case 0x42:
    FUN_00407040(piVar6,*piVar7);
    return *puVar1;
  case 0x43:
    DAT_00449224 = 1 - DAT_00449224;
    if (DAT_00449224 == 0) {
      FUN_00404370();
    }
    else {
      FUN_004043d0();
    }
    break;
  case 0x44:
    FUN_004070e0(*(void **)((int)this + 0xc),0);
    break;
  case 0x45:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    FUN_004035b0(DAT_004495b0,0x13,100);
    DAT_004491e4 = *(undefined4 *)(*(int *)((int)this + 0xc) + 0x28);
    iVar12 = 1;
    DAT_004491e8 = *(undefined4 *)(*(int *)((int)this + 0xc) + 0x2c);
    do {
      if ((&DAT_004491cc)[iVar12] != '\0') {
        param_1 = (int *)((uint)param_1 & 0xffffff00);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 4))(&param_1,1);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 8))(&local_4,1);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 0x24))();
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < 0xd);
    return *puVar1;
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
    if (DAT_00449218 != 0) goto switchD_0040acd7_caseD_1;
    uVar13 = (uint)((int)(DAT_004491dc & 0xffff) < iVar12 + -0x45) + iVar12 + -0x46;
    uVar10 = uVar13 & 0xffff;
    if ((&DAT_004491cc)[uVar10] != '\0') {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 3;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(short *)((int)this + 0x3b8) = (short)uVar13;
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + uVar10 * 4) + 8);
      FUN_00409a60(*(int *)((int)this + 8));
    }
    iVar12 = 0x14;
    goto LAB_0040b408;
  default:
    goto switchD_0040acd7_caseD_1;
  }
  iVar12 = 0x13;
LAB_0040b408:
  FUN_004035b0(DAT_004495b0,iVar12,100);
switchD_0040acd7_caseD_1:
  return *puVar1;
}


// ==== FUN_0040b4c0 @ 0040b4c0 size=3481

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0040b4c0(void *this,int *param_1)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  uint uVar14;
  int iVar15;
  undefined4 unaff_EBX;
  uint *puVar16;
  byte *pbVar17;
  int *piVar18;
  int *piVar19;
  byte *pbVar20;
  char *pcVar21;
  bool bVar22;
  longlong lVar23;
  uint uStack_2c;
  int *piStack_28;
  int *piStack_20;
  char *local_14;
  
  iVar6 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
  lVar23 = FUN_0042b660(DAT_0044ba00);
  iVar12 = (int)((ulonglong)lVar23 >> 0x20);
  uVar8 = (uint)lVar23;
  uVar10 = (uint)(uVar8 < *(uint *)((int)this + 0x370));
  uVar14 = iVar12 - *(int *)((int)this + 0x374);
  bVar22 = (int)(uVar14 - uVar10) < 0;
  if ((!bVar22) &&
     ((uVar14 != uVar10 &&
       (SBORROW4(iVar12,*(int *)((int)this + 0x374)) != SBORROW4(uVar14,uVar10)) == bVar22 ||
      (5000000 < uVar8 - *(uint *)((int)this + 0x370))))) {
    *(longlong *)((int)this + 0x370) = lVar23;
    *(int *)((int)this + 0x378) = 1 - *(int *)((int)this + 0x378);
    if (*(int *)(iVar6 + 0x248) < 1) {
      DAT_004485a8 = -(uint)(*(int *)(iVar6 + 0x248) != 0);
    }
    else {
      DAT_004485a8 = 1;
    }
    if (*(int *)(iVar6 + 0x244) < 1) {
      _DAT_004485ac = -(uint)(*(int *)(iVar6 + 0x244) != 0);
    }
    else {
      _DAT_004485ac = 1;
    }
    if (*(int *)(iVar6 + 0x238) < 1) {
      _DAT_004485b0 = -(uint)(*(int *)(iVar6 + 0x238) != 0);
    }
    else {
      _DAT_004485b0 = 1;
    }
    if (*(int *)(iVar6 + 0x23c) < 1) {
      _DAT_004485b4 = -(uint)(*(int *)(iVar6 + 0x23c) != 0);
    }
    else {
      _DAT_004485b4 = 1;
    }
    if (*(int *)(iVar6 + 0x240) < 1) {
      _DAT_004485b8 = -(uint)(*(int *)(iVar6 + 0x240) != 0);
    }
    else {
      _DAT_004485b8 = 1;
    }
    piVar19 = &DAT_004485a8;
    piVar18 = (int *)((int)this + 0x88);
    do {
      if ((*piVar18 != 0) || (*piVar19 != 0)) {
        iVar11 = *DAT_004495c0;
        (**(code **)(*DAT_00448fb4 + 0x30))
                  ((int)*(short *)(iVar11 + (0x21c - (int)this) + (int)piVar18),
                   (int)*(short *)((iVar11 - (int)this) + 0x21e + (int)piVar18),
                   (int)*(short *)(iVar11 + 0x2b8),(int)*(short *)(iVar11 + 0x2ba));
      }
      if (*(int *)((int)this + 0x378) == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = *piVar19;
      }
      *piVar18 = iVar11;
      piVar19 = piVar19 + 1;
      piVar18 = piVar18 + 1;
    } while ((int)piVar19 < 0x4485bc);
    DAT_004485a8 = 0;
    if ((*(int *)(iVar6 + 0x234) != 0) && (*(short *)(iVar6 + 0x254) != 0)) {
      DAT_004485a8 = ((*(int *)(iVar6 + 0x234) < 1) - 1 & 2) - 1;
    }
    if (*(int *)((int)this + 0x2b4) != 0) {
      iVar11 = *DAT_004495c0;
      (**(code **)(*DAT_00448fb4 + 0x30))
                ((int)*(short *)(iVar11 + 0x2f8 + *(int *)((int)this + 0x2b8) * 4),
                 (int)*(short *)(iVar11 + 0x2fa + *(int *)((int)this + 0x2b8) * 4),
                 (int)*(short *)(iVar11 + 0x324),(int)*(short *)(iVar11 + 0x326));
    }
    if (DAT_004485a8 != 0) {
      iVar9 = (uint)*(ushort *)(iVar6 + 0x254) -
              (((ushort)DAT_004491dc < *(ushort *)(iVar6 + 0x254)) + 1);
      *(int *)((int)this + 0x2b8) = iVar9;
      iVar11 = *DAT_004495c0;
      (**(code **)(*DAT_00448fb4 + 0x30))
                ((int)*(short *)(iVar11 + 0x2f8 + iVar9 * 4),
                 (int)*(short *)(iVar11 + 0x2fa + iVar9 * 4),(int)*(short *)(iVar11 + 0x324),
                 (int)*(short *)(iVar11 + 0x326));
    }
    *(int *)((int)this + 0x2b4) = DAT_004485a8;
  }
  uVar10 = DAT_00449214 - DAT_00449210;
  iVar11 = FUN_0040d2f0((int)this);
  if ((iVar11 == 0) || (0x32 < (int)uVar10)) {
    *(longlong *)((int)this + 0x368) = lVar23;
    *(undefined4 *)((int)this + 0x360) = 0;
    *(undefined4 *)((int)this + 0x364) = 1;
  }
  else {
    uVar14 = (uint)(uVar8 < *(uint *)((int)this + 0x368));
    uVar7 = iVar12 - *(int *)((int)this + 0x36c);
    bVar22 = (int)(uVar7 - uVar14) < 0;
    if ((!bVar22) &&
       ((uVar7 != uVar14 &&
         (SBORROW4(iVar12,*(int *)((int)this + 0x36c)) != SBORROW4(uVar7,uVar14)) == bVar22 ||
        (1000000 < uVar8 - *(uint *)((int)this + 0x368))))) {
      iVar12 = *(int *)((int)this + 0x360);
      *(longlong *)((int)this + 0x368) = lVar23;
      if (iVar12 == 0) {
        *(undefined4 *)((int)this + 0x364) = 1;
      }
      else if (iVar12 == 4) {
        *(undefined4 *)((int)this + 0x364) = 0xffffffff;
      }
      *(int *)((int)this + 0x360) = *(int *)((int)this + 0x364) + iVar12;
      iVar12 = *DAT_004495c0;
      (**(code **)(*DAT_00448fb4 + 0x30))
                ((int)*(short *)(iVar12 + 0x274),(int)*(short *)(iVar12 + 0x276),
                 (int)*(short *)(iVar12 + 0x278),(int)*(short *)(iVar12 + 0x27a));
    }
    uVar10 = uVar10 & 0x80000003;
    bVar22 = uVar10 == 0;
    if ((int)uVar10 < 0) {
      bVar22 = (uVar10 - 1 | 0xfffffffc) == 0xffffffff;
    }
    if (bVar22) {
      FUN_004035b0(DAT_004495b0,0x16,0x32);
    }
  }
  iVar12 = FUN_0040d220((int)this);
  iVar11 = *(int *)((int)this + 0x34) + 0x12d;
  if (DAT_004495b4[4] <= iVar11) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar11);
  }
  if (DAT_004495b4[4] < 0x12d) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,300);
  }
  FUN_004381e5(&DAT_00448ee8,(byte *)s__s__d____s_0044432c);
  pbVar20 = &DAT_00448ee8;
  pbVar17 = (byte *)((int)this + 0x330);
  do {
    bVar2 = *pbVar17;
    bVar22 = bVar2 < *pbVar20;
    if (bVar2 != *pbVar20) {
LAB_0040b900:
      iVar11 = (1 - (uint)bVar22) - (uint)(bVar22 != 0);
      goto LAB_0040b905;
    }
    if (bVar2 == 0) break;
    bVar2 = pbVar17[1];
    bVar22 = bVar2 < pbVar20[1];
    if (bVar2 != pbVar20[1]) goto LAB_0040b900;
    pbVar17 = pbVar17 + 2;
    pbVar20 = pbVar20 + 2;
  } while (bVar2 != 0);
  iVar11 = 0;
LAB_0040b905:
  if (iVar11 != 0) {
    uVar10 = 0xffffffff;
    pcVar13 = &DAT_00448ee8;
    do {
      pcVar21 = pcVar13;
      if (uVar10 == 0) break;
      uVar10 = uVar10 - 1;
      pcVar21 = pcVar13 + 1;
      cVar1 = *pcVar13;
      pcVar13 = pcVar21;
    } while (cVar1 != '\0');
    uVar10 = ~uVar10;
    pbVar17 = (byte *)(pcVar21 + -uVar10);
    pbVar20 = (byte *)((int)this + 0x330);
    for (uVar14 = uVar10 >> 2; uVar14 != 0; uVar14 = uVar14 - 1) {
      *(undefined4 *)pbVar20 = *(undefined4 *)pbVar17;
      pbVar17 = pbVar17 + 4;
      pbVar20 = pbVar20 + 4;
    }
    for (uVar10 = uVar10 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
      *pbVar20 = *pbVar17;
      pbVar17 = pbVar17 + 1;
      pbVar20 = pbVar20 + 1;
    }
    iVar11 = *DAT_004495c0;
    (**(code **)(*DAT_00448fb4 + 0x30))
              ((int)*(short *)(iVar11 + 0x26c),(int)*(short *)(iVar11 + 0x26e),
               (int)*(short *)(iVar11 + 0x270),(int)*(short *)(iVar11 + 0x272));
  }
  if (iVar12 == 0) {
    iVar12 = ((*(short *)(*DAT_004495c0 + 0x278) + -2) * *(int *)((int)this + 0x3c)) / DAT_00449214;
  }
  else {
    iVar12 = *(short *)(*DAT_004495c0 + 0x278) + -2;
  }
  if (*(int *)((int)this + 0x350) != iVar12) {
    *(int *)((int)this + 0x350) = iVar12;
    iVar12 = *DAT_004495c0;
    (**(code **)(*DAT_00448fb4 + 0x30))
              ((int)*(short *)(iVar12 + 0x274),(int)*(short *)(iVar12 + 0x276),
               (int)*(short *)(iVar12 + 0x278),(int)*(short *)(iVar12 + 0x27a));
  }
  uVar10 = DAT_004491dc;
  lVar23 = __ftol();
  if (*(int *)((int)this + 0x9c) != (int)lVar23) {
    *(int *)((int)this + 0x9c) = (int)lVar23;
    iVar12 = *DAT_004495c0;
    (**(code **)(*DAT_00448fb4 + 0x30))
              ((int)*(short *)(iVar12 + 0x294),(int)*(short *)(iVar12 + 0x296),
               (int)*(short *)(iVar12 + 0x298),(int)*(short *)(iVar12 + 0x29a));
    uVar10 = DAT_004491dc;
  }
  piStack_20 = &DAT_004485a8;
  iVar12 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uVar10 & 0xffff) * 4) + 4);
  *(undefined4 *)((int)this + 0xa0) = *(undefined4 *)(iVar12 + 0x540);
  uVar10 = 0xffffffff;
  pcVar13 = (char *)(iVar12 + 0x508);
  do {
    pcVar21 = pcVar13;
    if (uVar10 == 0) break;
    uVar10 = uVar10 - 1;
    pcVar21 = pcVar13 + 1;
    cVar1 = *pcVar13;
    pcVar13 = pcVar21;
  } while (cVar1 != '\0');
  uVar10 = ~uVar10;
  pcVar13 = pcVar21 + -uVar10;
  pcVar21 = (char *)((int)this + 0x40);
  for (uVar14 = uVar10 >> 2; uVar14 != 0; uVar14 = uVar14 - 1) {
    *(undefined4 *)pcVar21 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar21 = pcVar21 + 4;
  }
  for (uVar10 = uVar10 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
    *pcVar21 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar21 = pcVar21 + 1;
  }
  DAT_004485a8 = *(int *)(iVar6 + 0x20c) / 1000;
  _DAT_004485ac = *(int *)(iVar6 + 0x208) / 1000;
  piVar18 = (int *)((int)this + 0x60);
  _DAT_004485b0 = *(int *)(iVar6 + 0x1fc) / 1000;
  _DAT_004485b4 = *(int *)(iVar6 + 0x200) / 1000;
  _DAT_004485b8 = *(int *)(iVar6 + 0x204) / 1000;
  do {
    if ((*piVar18 != *piStack_20) && (*piVar18 = *piStack_20, DAT_00449220 != 0)) {
      iVar12 = *DAT_004495c0;
      (**(code **)(*DAT_00448fb4 + 0x30))
                ((int)*(short *)(iVar12 + (0x244 - (int)this) + (int)piVar18),
                 (int)*(short *)(iVar12 + (-0x60 - (int)this) + 0x2a6 + (int)piVar18),
                 (int)*(short *)(iVar12 + 0x2b8),(int)*(short *)(iVar12 + 0x2ba));
    }
    iVar12 = ((*(short *)(*DAT_004495c0 + 0x2b8) + -2) * *piVar18) / 1000;
    if (piVar18[5] != iVar12) {
      piVar18[5] = iVar12;
      iVar12 = *DAT_004495c0;
      (**(code **)(*DAT_00448fb4 + 0x30))
                ((int)*(short *)(iVar12 + (0x244 - (int)this) + (int)piVar18),
                 (int)*(short *)(iVar12 + (-0x60 - (int)this) + 0x2a6 + (int)piVar18),
                 (int)*(short *)(iVar12 + 0x2b8),(int)*(short *)(iVar12 + 0x2ba));
    }
    piVar18 = piVar18 + 1;
    piStack_20 = piStack_20 + 1;
  } while ((int)piStack_20 < 0x4485bc);
  piStack_20 = (int *)0x0;
  piStack_28 = (int *)(iVar6 + 300);
  uStack_2c = 1;
  local_14 = (char *)((int)this + 0xa4);
  puVar16 = (uint *)((int)this + 0x25c);
  iVar11 = 0x68 - (int)this;
  iVar12 = -(int)this;
  do {
    if (uStack_2c != (DAT_004491dc & 0xffff)) {
      uVar10 = 0xffffffff;
      iVar9 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (-0x128 - iVar6) + (int)piStack_28)
                      + 4);
      pcVar13 = (char *)(iVar9 + 0x508);
      do {
        pcVar21 = pcVar13;
        if (uVar10 == 0) break;
        uVar10 = uVar10 - 1;
        pcVar21 = pcVar13 + 1;
        cVar1 = *pcVar13;
        pcVar13 = pcVar21;
      } while (cVar1 != '\0');
      uVar10 = ~uVar10;
      pcVar13 = pcVar21 + -uVar10;
      pcVar21 = local_14;
      for (uVar14 = uVar10 >> 2; uVar14 != 0; uVar14 = uVar14 - 1) {
        *(undefined4 *)pcVar21 = *(undefined4 *)pcVar13;
        pcVar13 = pcVar13 + 4;
        pcVar21 = pcVar21 + 4;
      }
      for (uVar10 = uVar10 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
        *pcVar21 = *pcVar13;
        pcVar13 = pcVar13 + 1;
        pcVar21 = pcVar21 + 1;
      }
      puVar16[-0x16] = *(uint *)(iVar9 + 0x538);
      bVar2 = (&DAT_004491cc)[uStack_2c];
      puVar16[-0xb] = (uint)bVar2;
      if ((*puVar16 != *piStack_28 / 1000) &&
         (*puVar16 = -(uint)(bVar2 != 0) & *piStack_28 / 1000, DAT_00449220 != 0)) {
        iVar9 = *DAT_004495c0;
        (**(code **)(*DAT_00448fb4 + 0x30))
                  ((int)*(short *)((int)puVar16 + iVar9 + iVar11),
                   (int)*(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a),
                   (int)*(short *)(iVar9 + 0x2f0),(int)*(short *)(iVar9 + 0x2f2));
      }
      uVar10 = (int)((*(short *)(*DAT_004495c0 + 0x324) + -2) * *puVar16) / 1000;
      if (puVar16[0xb] != uVar10) {
        puVar16[0xb] = uVar10;
        iVar9 = *DAT_004495c0;
        (**(code **)(*DAT_00448fb4 + 0x30))
                  ((int)*(short *)((int)puVar16 + iVar9 + (0x9c - (int)this)),
                   (int)*(short *)((int)puVar16 + iVar9 + iVar12 + 0x9e),
                   (int)*(short *)(iVar9 + 0x324),(int)*(short *)(iVar9 + 0x326));
      }
      if (((&DAT_004491cc)[uStack_2c] == '\0') || (*piStack_28 < 800000)) {
        iVar9 = *(int *)((int)this + 0x2d4);
        if ((int *)iVar9 == piStack_20) {
          iVar15 = *DAT_004495c0;
          (**(code **)(*DAT_00448fb4 + 0x30))
                    ((int)*(short *)(iVar15 + 0x2c4 + iVar9 * 4),
                     (int)*(short *)(iVar15 + 0x2c6 + iVar9 * 4),(int)*(short *)(iVar15 + 0x2f0),
                     (int)*(short *)(iVar15 + 0x2f2));
          *(undefined4 *)((int)this + 0x2d4) = 0xffffffff;
        }
      }
      else {
        iVar9 = *(int *)((int)this + 0x2d4);
        if ((int *)iVar9 != piStack_20) {
          iVar15 = *DAT_004495c0;
          (**(code **)(*DAT_00448fb4 + 0x30))
                    ((int)*(short *)(iVar15 + 0x2c4 + iVar9 * 4),
                     (int)*(short *)(iVar15 + 0x2c6 + iVar9 * 4),(int)*(short *)(iVar15 + 0x2f0),
                     (int)*(short *)(iVar15 + 0x2f2));
          *(undefined4 *)((int)this + 0x2d4) = unaff_EBX;
          iVar9 = *DAT_004495c0;
          (**(code **)(*DAT_00448fb4 + 0x30))
                    ((int)*(short *)((int)puVar16 + iVar9 + iVar11),
                     (int)*(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a),
                     (int)*(short *)(iVar9 + 0x2f0),(int)*(short *)(iVar9 + 0x2f2));
        }
      }
      if ((&DAT_004491cc)[uStack_2c] == '\0') {
        uVar10 = puVar16[0x1f];
joined_r0x0040bf27:
        if (uVar10 != 0) {
          puVar16[0x1f] = 0;
          iVar9 = *DAT_004495c0;
          iVar15 = *DAT_00448fb4;
LAB_0040bf40:
          (**(code **)(iVar15 + 0x30))
                    ((int)*(short *)((int)puVar16 + iVar9 + iVar11),
                     (int)*(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a),
                     (int)*(short *)(iVar9 + 0x2f0),(int)*(short *)(iVar9 + 0x2f2));
        }
      }
      else {
        uVar14 = FUN_0040d340(uStack_2c);
        uVar10 = puVar16[0x1f];
        if ((short)uVar14 == 0) goto joined_r0x0040bf27;
        if (uVar10 == 0) {
          puVar16[0x1f] = 1;
          iVar9 = *DAT_004495c0;
          iVar15 = *DAT_00448fb4;
          goto LAB_0040bf40;
        }
      }
      if (((&DAT_004491cc)[uStack_2c] == '\0') || (199999 < *piStack_28)) {
        if (puVar16[0x2a] != 0) {
          puVar16[0x2a] = 0;
          iVar9 = *DAT_004495c0;
          iVar15 = *DAT_00448fb4;
          sVar3 = *(short *)(iVar9 + 0x2f2);
          sVar4 = *(short *)(iVar9 + 0x2f0);
          sVar5 = *(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a);
          goto LAB_0040c049;
        }
      }
      else if (puVar16[0x2a] == 0) {
        iVar9 = *DAT_004495c0;
        (**(code **)(*DAT_00448fb4 + 0x30))
                  ((int)*(short *)((int)puVar16 + iVar9 + iVar11),
                   (int)*(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a),
                   (int)*(short *)(iVar9 + 0x2f0),(int)*(short *)(iVar9 + 0x2f2));
        puVar16[0x2a] = 1;
        iVar9 = *DAT_004495c0;
        iVar15 = *DAT_00448fb4;
        sVar3 = *(short *)(iVar9 + 0x2f2);
        sVar4 = *(short *)(iVar9 + 0x2f0);
        sVar5 = *(short *)((int)puVar16 + iVar9 + iVar12 + 0x6a);
LAB_0040c049:
        (**(code **)(iVar15 + 0x30))
                  ((int)*(short *)((int)puVar16 + iVar9 + iVar11),(int)sVar5,(int)sVar4,(int)sVar3);
      }
      piStack_20 = (int *)((int)piStack_20 + 1);
      local_14 = local_14 + 0x20;
      puVar16 = puVar16 + 1;
    }
    uStack_2c = uStack_2c + 1;
    piStack_28 = piStack_28 + 1;
  } while ((int)uStack_2c < 0xd);
  if (*(int *)((int)this + 0x2d4) == -1) {
    if (*(int *)((int)this + 0x2c4) != 0) {
      *(undefined4 *)((int)this + 0x2c4) = 0;
      goto LAB_0040c0ba;
    }
  }
  else if (*(int *)((int)this + 0x2c4) == 0) {
    *(undefined4 *)((int)this + 0x2c4) = 1;
LAB_0040c0ba:
    iVar6 = *DAT_004495c0;
    (**(code **)(*DAT_00448fb4 + 0x30))
              ((int)*(short *)(iVar6 + 0x27c),(int)*(short *)(iVar6 + 0x27e),
               (int)*(short *)(iVar6 + 0x280),(int)*(short *)(iVar6 + 0x282));
  }
  if (DAT_004491da == (ushort)DAT_004491dc) {
    *(undefined4 *)((int)this + 700) = 1;
    *(undefined4 *)((int)this + 0x2c8) = 0xffffffff;
  }
  else {
    *(undefined4 *)((int)this + 700) = 0;
    *(uint *)((int)this + 0x2c8) = (uint)DAT_004491da - (((ushort)DAT_004491dc < DAT_004491da) + 1);
  }
  if (DAT_004491dc._2_2_ == (ushort)DAT_004491dc) {
    local_14 = (char *)_DAT_004491e0;
  }
  else {
    if (DAT_004491e0 != (ushort)DAT_004491dc) {
      *(undefined4 *)((int)this + 0x2c0) = 0;
      *(uint *)((int)this + 0x2cc) =
           (uint)DAT_004491dc._2_2_ - (((ushort)DAT_004491dc < DAT_004491dc._2_2_) + 1);
      *(uint *)((int)this + 0x2d0) =
           (_DAT_004491e0 & 0xffff) - (((ushort)DAT_004491dc < (ushort)_DAT_004491e0) + 1);
      goto LAB_0040c1d5;
    }
    local_14 = (char *)(uint)DAT_004491dc._2_2_;
  }
  *(undefined4 *)((int)this + 0x2c0) = 1;
  bVar22 = (ushort)DAT_004491dc < (ushort)local_14;
  *(undefined4 *)((int)this + 0x2d0) = 0xffffffff;
  *(uint *)((int)this + 0x2cc) = ((uint)local_14 & 0xffff) - (bVar22 + 1);
LAB_0040c1d5:
                    /* WARNING: Load size is inaccurate */
  FUN_0040a060(*this);
  FUN_0040c260(this,param_1);
  FUN_0040cc00((int)this);
  if (((DAT_00449218 != 0) && (DAT_00449210 != 0)) &&
     (*(int *)(*(int *)((int)this + 0xc) + 0x30) == 0)) {
    if (DAT_004495b4[4] < 0x138) {
      pcVar13 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                     0xa412,0x137);
    }
    else {
      pcVar13 = *(char **)(*DAT_004495b4 + 0x9b8);
    }
    FUN_004066e0(*(void **)((int)this + 4),pcVar13,-1,1);
  }
  FUN_00406870(*(uint **)((int)this + 4));
  return;
}


// ==== FUN_0040c260 @ 0040c260 size=2424

void __thiscall FUN_0040c260(void *this,int *param_1)

{
  char cVar1;
  short sVar2;
  int *piVar3;
  bool bVar4;
  byte *pbVar5;
  undefined3 extraout_var;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  ushort uVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  undefined4 uVar14;
  int iVar15;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  DAT_00448bbc = 0;
  DAT_004484b4 = 0;
  if (*(int *)((int)this + 0x3a4) != 2) {
    if (((*(int *)((int)this + 0x3a4) != 4) || (DAT_00449218 != 0)) ||
       (iVar7 = *(int *)(DAT_0044958c + 0x40),
       (*(byte *)(*(int *)(iVar7 + (DAT_004491dc & 0xffff) * 4) + 0x48) & 1) != 0))
    goto switchD_0040c510_default;
    uVar6 = (uint)*(ushort *)((int)this + 0x3b8);
    if ((uVar6 == 0) || (uVar6 != 0xc && 0xb < *(ushort *)((int)this + 0x3b8))) {
      iVar7 = *(int *)(iVar7 + uVar6 * 4);
      FUN_004381e5(&DAT_004484b4,(byte *)s_<C_0>_s_0044434c);
      sVar2 = *(short *)(iVar7 + 8);
      if (sVar2 != 0x15) {
        if (sVar2 == 0x30) {
          if (*(short *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + 0x54) + 0x44) == 0)
          goto switchD_0040c510_default;
          if (DAT_004495b4[4] < 0x1d3) {
            uVar14 = 0x1d2;
            goto LAB_0040c41a;
          }
          pbVar5 = *(byte **)(*DAT_004495b4 + 0xe90);
        }
        else {
          if (sVar2 != 0x33) {
            if (*(short *)(iVar7 + 0x44) == 0) goto switchD_0040c510_default;
            if (DAT_004495b4[4] < 0x1d2) {
              uVar14 = 0x1d1;
              goto LAB_0040c4b7;
            }
            pbVar5 = *(byte **)(*DAT_004495b4 + 0xe88);
            goto LAB_0040c4d7;
          }
          if (*(int *)(iVar7 + 0x58) == 0) goto switchD_0040c510_default;
          if (DAT_004495b4[4] < 0x1d5) {
            uVar14 = 0x1d4;
            goto LAB_0040c41a;
          }
          pbVar5 = *(byte **)(*DAT_004495b4 + 0xea0);
        }
        goto LAB_0040c43a;
      }
      if (*(short *)(iVar7 + 0x44) == 0) goto switchD_0040c510_default;
      if (DAT_004495b4[4] < 0x1d4) {
        uVar14 = 0x1d3;
LAB_0040c4b7:
        pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a
                                      ,0xa412,uVar14);
      }
      else {
        pbVar5 = *(byte **)(*DAT_004495b4 + 0xe98);
      }
LAB_0040c4d7:
      FUN_004381e5(&DAT_00448f28,pbVar5);
    }
    else {
      iVar7 = *(int *)(iVar7 + uVar6 * 4);
      FUN_004381e5(&DAT_004484b4,(byte *)s_<C_0>_s_0044434c);
      if (*(short *)(iVar7 + 0xe) != 0x37) goto switchD_0040c510_default;
      if (*(short *)(iVar7 + 0x254) == 0x38) {
        if (DAT_004495b4[4] < 0x1d6) {
          uVar14 = 0x1d5;
LAB_0040c41a:
          pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                        0x4a,0xa412,uVar14);
        }
        else {
          pbVar5 = *(byte **)(*DAT_004495b4 + 0xea8);
        }
      }
      else {
        if (DAT_004495b4[4] < 0x1d7) {
          uVar14 = 0x1d6;
          goto LAB_0040c41a;
        }
        pbVar5 = *(byte **)(*DAT_004495b4 + 0xeb0);
      }
LAB_0040c43a:
      FUN_004381e5(&DAT_00448f28,pbVar5);
    }
    uVar6 = 0xffffffff;
    pcVar12 = &DAT_00448f28;
    do {
      pcVar11 = pcVar12;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar11 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar11;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar11 = pcVar11 + -uVar6;
    pcVar12 = &DAT_004484b4;
    goto LAB_0040c466;
  }
  iVar15 = *(int *)((int)this + 0x3bc);
  iVar7 = iVar15 + -0x47;
  switch(iVar15) {
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
    uVar6 = (uint)((int)(DAT_004491dc & 0xffff) < iVar15 + -0x45) + iVar15 + -0x46;
    FUN_004381e5(&DAT_00448bbc,(byte *)s_<C_14>_s<C_0>_00444338);
    piVar3 = DAT_004495b4;
    uVar10 = (ushort)uVar6;
    if (*(int *)((int)this + 0x2c8) == iVar7) {
      if (DAT_004495b4[4] < 0x1c3) {
        iVar15 = 0x1c2;
        goto LAB_0040c600;
      }
      pbVar5 = *(byte **)(*DAT_004495b4 + 0xe10);
LAB_0040c620:
      FUN_004381e5(&DAT_00448f28,pbVar5);
      uVar8 = 0xffffffff;
      pcVar12 = &DAT_00448f28;
      do {
        pcVar11 = pcVar12;
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        pcVar11 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar11;
      } while (cVar1 != '\0');
      uVar8 = ~uVar8;
      iVar15 = -1;
      pcVar12 = &DAT_00448bbc;
      do {
        pcVar13 = pcVar12;
        if (iVar15 == 0) break;
        iVar15 = iVar15 + -1;
        pcVar13 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar13;
      } while (cVar1 != '\0');
      pcVar12 = pcVar11 + -uVar8;
      pcVar11 = pcVar13 + -1;
      for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar12;
        pcVar12 = pcVar12 + 4;
        pcVar11 = pcVar11 + 4;
      }
      for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pcVar11 = *pcVar12;
        pcVar12 = pcVar12 + 1;
        pcVar11 = pcVar11 + 1;
      }
    }
    else {
      if ((*(int *)((int)this + 0x2cc) == iVar7) || (*(int *)((int)this + 0x2d0) == iVar7)) {
        if (DAT_004491dc._2_2_ == uVar10) {
          if (DAT_004495b4[4] < 0x1c4) {
            iVar15 = 0x1c3;
LAB_0040c600:
            pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                          0x4a,0xa412,iVar15);
          }
          else {
            pbVar5 = *(byte **)(*DAT_004495b4 + 0xe18);
          }
        }
        else {
          if (DAT_004495b4[4] < 0x1c5) {
            iVar15 = 0x1c4;
            goto LAB_0040c600;
          }
          pbVar5 = *(byte **)(*DAT_004495b4 + 0xe20);
        }
        goto LAB_0040c620;
      }
      if (*(int *)((int)this + iVar7 * 4 + 0x230) == 0) {
        iVar15 = FUN_0040d3a0(uVar10);
        iVar15 = iVar15 + 0x1c5;
        if (piVar3[4] <= iVar15) goto LAB_0040c600;
        pbVar5 = *(byte **)(*piVar3 + iVar15 * 8);
        goto LAB_0040c620;
      }
    }
    if ((*(int *)((int)this + iVar7 * 4 + 0x2d8) != 0) || (*(int *)((int)this + 0x2d4) == iVar7)) {
      uVar8 = FUN_0040d340(uVar6);
      piVar3 = DAT_004495b4;
      if ((short)uVar8 == (ushort)DAT_004491dc) {
        iVar15 = FUN_0040d3a0(uVar10);
        iVar15 = iVar15 + 0x1c7;
        if (iVar15 < piVar3[4]) {
          pbVar5 = *(byte **)(*piVar3 + iVar15 * 8);
        }
        else {
          pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                        0x4a,0xa412,iVar15);
        }
      }
      else {
        iVar15 = FUN_0040d3a0(uVar10);
        iVar15 = iVar15 + 0x1c7;
        if (iVar15 < piVar3[4]) {
          pbVar5 = *(byte **)(*piVar3 + iVar15 * 8);
        }
        else {
          pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                        0x4a,0xa412,iVar15);
        }
      }
      FUN_004381e5(&DAT_00448f28,pbVar5);
      uVar8 = 0xffffffff;
      pcVar12 = &DAT_00448f28;
      do {
        pcVar11 = pcVar12;
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        pcVar11 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar11;
      } while (cVar1 != '\0');
      uVar8 = ~uVar8;
      iVar15 = -1;
      pcVar12 = &DAT_00448bbc;
      do {
        pcVar13 = pcVar12;
        if (iVar15 == 0) break;
        iVar15 = iVar15 + -1;
        pcVar13 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar13;
      } while (cVar1 != '\0');
      pcVar12 = pcVar11 + -uVar8;
      pcVar11 = pcVar13 + -1;
      for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar12;
        pcVar12 = pcVar12 + 4;
        pcVar11 = pcVar11 + 4;
      }
      for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pcVar11 = *pcVar12;
        pcVar12 = pcVar12 + 1;
        pcVar11 = pcVar11 + 1;
      }
    }
    if ((&DAT_004491cc)[uVar6 & 0xffff] == '\0') break;
    if (DAT_004495b4[4] < 0x1ca) {
      pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,0x1c9);
    }
    else {
      pbVar5 = *(byte **)(*DAT_004495b4 + 0xe48);
    }
    FUN_004381e5(&DAT_00448f28,pbVar5);
    uVar6 = 0xffffffff;
    pcVar12 = &DAT_00448f28;
    do {
      pcVar11 = pcVar12;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar11 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar11;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    iVar15 = -1;
    pcVar12 = &DAT_00448bbc;
    do {
      pcVar13 = pcVar12;
      if (iVar15 == 0) break;
      iVar15 = iVar15 + -1;
      pcVar13 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar13;
    } while (cVar1 != '\0');
    pcVar12 = pcVar11 + -uVar6;
    pcVar11 = pcVar13 + -1;
    for (uVar8 = uVar6 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
      *(undefined4 *)pcVar11 = *(undefined4 *)pcVar12;
      pcVar12 = pcVar12 + 4;
      pcVar11 = pcVar11 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar11 = *pcVar12;
      pcVar12 = pcVar12 + 1;
      pcVar11 = pcVar11 + 1;
    }
    if (*(int *)((int)this + iVar7 * 4 + 0x304) == 0) break;
    if (DAT_004495b4[4] < 0x1cb) {
      pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,0x1ca);
    }
    else {
      pbVar5 = *(byte **)(*DAT_004495b4 + 0xe50);
    }
    FUN_004381e5(&DAT_00448f28,pbVar5);
    uVar6 = 0xffffffff;
    pcVar12 = &DAT_00448f28;
    do {
      pcVar11 = pcVar12;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar11 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar11;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar11 = pcVar11 + -uVar6;
    pcVar12 = &DAT_00448bbc;
    goto LAB_0040c466;
  case 0x52:
    FUN_004381e5(&DAT_00448bbc,(byte *)s_<C_14>_s<C_0>_00444338);
    if (*(int *)((int)this + 700) != 0) {
      if (DAT_004495b4[4] < 0x1c3) {
        uVar14 = 0x1c2;
        goto LAB_0040c8e0;
      }
      pbVar5 = *(byte **)(*DAT_004495b4 + 0xe10);
      goto LAB_0040c919;
    }
    if (*(int *)((int)this + 0x2c0) != 0) {
      if (DAT_004491dc._2_2_ == (ushort)DAT_004491dc) {
        if (DAT_004495b4[4] < 0x1c4) {
          uVar14 = 0x1c3;
LAB_0040c8e0:
          pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                        0x4a,0xa412,uVar14);
        }
        else {
          pbVar5 = *(byte **)(*DAT_004495b4 + 0xe18);
        }
      }
      else {
        if (DAT_004495b4[4] < 0x1c5) {
          uVar14 = 0x1c4;
          goto LAB_0040c8e0;
        }
        pbVar5 = *(byte **)(*DAT_004495b4 + 0xe20);
      }
LAB_0040c919:
      FUN_004381e5(&DAT_00448f28,pbVar5);
      uVar6 = 0xffffffff;
      pcVar12 = &DAT_00448f28;
      do {
        pcVar11 = pcVar12;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar11 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar11;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      iVar7 = -1;
      pcVar12 = &DAT_00448bbc;
      do {
        pcVar13 = pcVar12;
        if (iVar7 == 0) break;
        iVar7 = iVar7 + -1;
        pcVar13 = pcVar12 + 1;
        cVar1 = *pcVar12;
        pcVar12 = pcVar13;
      } while (cVar1 != '\0');
      pcVar12 = pcVar11 + -uVar6;
      pcVar11 = pcVar13 + -1;
      for (uVar8 = uVar6 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar12;
        pcVar12 = pcVar12 + 4;
        pcVar11 = pcVar11 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar11 = *pcVar12;
        pcVar12 = pcVar12 + 1;
        pcVar11 = pcVar11 + 1;
      }
    }
    if (*(int *)((int)this + 0x2c4) == 0) break;
    FUN_0040d340(CONCAT22((short)((uint)*(int *)((int)this + 0x2c4) >> 0x10),(ushort)DAT_004491dc));
    piVar3 = DAT_004495b4;
    iVar7 = FUN_0040d3a0((ushort)DAT_004491dc);
    iVar7 = iVar7 + 0x1c7;
    if (iVar7 < piVar3[4]) {
      pbVar5 = *(byte **)(*piVar3 + iVar7 * 8);
    }
    else {
      pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,iVar7);
    }
    FUN_004381e5(&DAT_00448f28,pbVar5);
    uVar6 = 0xffffffff;
    pcVar12 = &DAT_00448f28;
    do {
      pcVar11 = pcVar12;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar11 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar11;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar11 = pcVar11 + -uVar6;
    pcVar12 = &DAT_00448bbc;
LAB_0040c466:
    iVar7 = -1;
    do {
      pcVar13 = pcVar12;
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      pcVar13 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar13;
    } while (cVar1 != '\0');
    pcVar12 = pcVar13 + -1;
    for (uVar8 = uVar6 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
      *(undefined4 *)pcVar12 = *(undefined4 *)pcVar11;
      pcVar11 = pcVar11 + 4;
      pcVar12 = pcVar12 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar12 = *pcVar11;
      pcVar11 = pcVar11 + 1;
      pcVar12 = pcVar12 + 1;
    }
    break;
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
    iVar15 = iVar15 + 0x178;
    if (iVar15 < DAT_004495b4[4]) {
      pbVar5 = *(byte **)(*DAT_004495b4 + iVar15 * 8);
    }
    else {
      pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,iVar15);
    }
    FUN_004381e5(&DAT_00448bbc,pbVar5);
    break;
  case 0x58:
    if (DAT_004495b4[4] < 0x1d1) {
      pbVar5 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,0x1d0);
    }
    else {
      pbVar5 = *(byte **)(*DAT_004495b4 + 0xe80);
    }
    FUN_004381e5(&DAT_00448bbc,pbVar5);
  }
switchD_0040c510_default:
  bVar4 = FUN_00436770(*(void **)((int)this + 0x10),*param_1,
                       param_1[1] - *(int *)((int)this + 0x39c),0x448bbc,&local_10);
  if (CONCAT31(extraout_var,bVar4) != 0) {
    local_4 = local_4 + *(int *)((int)this + 0x39c);
    local_c = local_c + *(int *)((int)this + 0x39c);
    (**(code **)(*DAT_00448fb4 + 0x30))(local_10,local_c,local_8 - local_10,local_4 - local_c);
  }
  uVar6 = DAT_00448fb4[0xae] + DAT_00448fb4[0xb0] * -0x30;
  uVar8 = DAT_00448fb4[0xaf] + DAT_00448fb4[0xb1] * -0x18;
  FUN_00436a70(*(void **)((int)this + 0x14),uVar6,uVar8,uVar6 + 0x27f,
               (uVar8 - (int)*(short *)(*DAT_004495c0 + 0x25e)) + 0x1df);
  FUN_00436770(*(void **)((int)this + 0x14),
               DAT_00448fb4[0xae] + DAT_00448fb4[0xb0] * -0x30 + *param_1,
               DAT_00448fb4[0xaf] + DAT_00448fb4[0xb1] * -0x18 + param_1[1],0x4484b4,&local_10);
  return;
}


// ==== FUN_0040cc00 @ 0040cc00 size=170

void __fastcall FUN_0040cc00(int param_1)

{
  int iVar1;
  int *unaff_EDI;
  
  (**(code **)(*DAT_00448fb4 + 0x30))
            (*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
             (int)*(short *)(*DAT_004495c0 + 0x3e4),(int)*(short *)(*DAT_004495c0 + 0x3e6));
  *(int *)(param_1 + 0x18) = *unaff_EDI + -5;
  iVar1 = unaff_EDI[1];
  *(int *)(param_1 + 0x1c) = iVar1;
  (**(code **)(*DAT_00448fb4 + 0x30))
            (*(undefined4 *)(param_1 + 0x18),iVar1,(int)*(short *)(*DAT_004495c0 + 0x3e4),
             (int)*(short *)(*DAT_004495c0 + 0x3e6));
  if ((*(int *)(param_1 + 0x3a4) == 4) && (DAT_00449218 == 0)) {
    *(int *)(param_1 + 0x20) = *(int *)(*DAT_004495c0 + 1000) + 1;
    return;
  }
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*DAT_004495c0 + 1000);
  return;
}


// ==== FUN_0040ccb0 @ 0040ccb0 size=88

void __fastcall FUN_0040ccb0(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x3b0) < 0) {
    *(undefined4 *)(param_1 + 0x3b0) = 0;
  }
  else {
    iVar1 = *(int *)(DAT_00449598 + 0x20014) + -1;
    if (iVar1 < *(int *)(param_1 + 0x3b0)) {
      *(int *)(param_1 + 0x3b0) = iVar1;
    }
  }
  if (*(int *)(param_1 + 0x3b4) < 0) {
    *(undefined4 *)(param_1 + 0x3b4) = 0;
    return;
  }
  iVar1 = *(int *)(DAT_00449598 + 0x20018) + -1;
  if (iVar1 < *(int *)(param_1 + 0x3b4)) {
    *(int *)(param_1 + 0x3b4) = iVar1;
  }
  return;
}


// ==== FUN_0040cd10 @ 0040cd10 size=374

ushort FUN_0040cd10(undefined4 param_1,int param_2,int param_3)

{
  short sVar1;
  bool bVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  short sVar8;
  short sVar9;
  int local_c;
  
  sVar9 = -1;
  uVar3 = 0;
  sVar8 = -1;
  bVar2 = false;
  local_c = 0;
  piVar6 = DAT_00449598;
  do {
    iVar5 = *(int *)((int)&DAT_00444164 + local_c) + param_2 / 0x30;
    iVar7 = *(int *)((int)&DAT_004441a0 + local_c) + param_3 / 0x18;
    if ((((-1 < iVar5) && (iVar5 <= piVar6[0x8005] + -1)) && (-1 < iVar7)) &&
       (iVar7 <= piVar6[0x8006] + -1)) {
      uVar4 = (**(code **)(*piVar6 + 0x24))(param_1,iVar5,iVar7);
      piVar6 = DAT_00449598;
      if (uVar4 != 0) {
        iVar7 = (uint)uVar4 * 4;
        iVar5 = (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar7) + 0x74))
                          (param_2,param_3);
        piVar6 = DAT_00449598;
        if (iVar5 != 0) {
          if ((uVar4 == 0) || (0xc < uVar4)) {
            iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + iVar7);
            sVar1 = *(short *)(iVar5 + 0x42);
            if ((sVar8 < sVar1) ||
               (((!bVar2 && (sVar8 == sVar1)) && (sVar9 < *(short *)(iVar5 + 0x40))))) {
              sVar9 = *(short *)(iVar5 + 0x40);
              bVar2 = false;
              sVar8 = sVar1;
              uVar3 = uVar4;
            }
          }
          else {
            iVar5 = *(int *)(*(int *)(DAT_0044958c + 0x40) + iVar7);
            sVar1 = *(short *)(iVar5 + 0x56);
            if ((sVar8 < sVar1) || ((sVar8 == sVar1 && (sVar9 < *(short *)(iVar5 + 0x54))))) {
              sVar9 = *(short *)(iVar5 + 0x54);
              bVar2 = true;
              sVar8 = sVar1;
              uVar3 = uVar4;
            }
          }
        }
      }
    }
    local_c = local_c + 4;
  } while (local_c < 0x3c);
  return uVar3;
}


// ==== FUN_0040ce90 @ 0040ce90 size=742

void __fastcall FUN_0040ce90(int param_1)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  byte *pbVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  
  bVar2 = *(byte *)(param_1 + 0x3c1);
  if ((bVar2 & 1) == 0) {
    iVar8 = 0x177;
  }
  else if ((bVar2 & 2) == 0) {
    iVar8 = 0x178;
  }
  else if ((bVar2 & 4) == 0) {
    iVar8 = 0x179;
  }
  else if ((bVar2 & 8) == 0) {
    iVar8 = 0x17a;
  }
  else {
    iVar8 = 0x17b;
    if ((bVar2 & 0x10) != 0) {
      iVar8 = param_1;
    }
  }
  switch((uint)*(byte *)(param_1 + 0x3c0)) {
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
    iVar10 = *(byte *)(param_1 + 0x3c0) + 0x171;
    if (iVar10 < DAT_004495b4[4]) {
      pcVar3 = *(char **)(*DAT_004495b4 + iVar10 * 8);
    }
    else {
LAB_0040cf0a:
      pcVar3 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                    0xa412,iVar10);
    }
    break;
  default:
    DAT_00448a3c = 0;
    DAT_00448e68 = 0;
    piVar7 = DAT_004495b4;
    goto LAB_0040d11f;
  case 0x19:
    if (DAT_004495b4[4] < 0x19c) {
      iVar10 = 0x19b;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcd8);
    break;
  case 0x1b:
    if (DAT_004495b4[4] < 0x19a) {
      iVar10 = 0x199;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcc8);
    break;
  case 0x1c:
    if (DAT_004495b4[4] < 0x19b) {
      iVar10 = 0x19a;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcd0);
    break;
  case 0x1d:
    if (DAT_004495b4[4] < 0x199) {
      iVar10 = 0x198;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcc0);
    break;
  case 0x1e:
    if (DAT_004495b4[4] < 0x19d) {
      iVar10 = 0x19c;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xce0);
    break;
  case 0x21:
    if (DAT_004495b4[4] < 0x19f) {
      iVar10 = 0x19e;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcf0);
    break;
  case 0x22:
    if (DAT_004495b4[4] < 0x192) {
      iVar10 = 0x191;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xc88);
    break;
  case 0x24:
    if (DAT_004495b4[4] < 0x19e) {
      iVar10 = 0x19d;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xce8);
    break;
  case 0x25:
    if (DAT_004495b4[4] < 0x198) {
      iVar10 = 0x197;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcb8);
    break;
  case 0x26:
    if (DAT_004495b4[4] < 0x1a0) {
      iVar10 = 0x19f;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xcf8);
    break;
  case 0x27:
    if (DAT_004495b4[4] < 400) {
      iVar10 = 399;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xc78);
    break;
  case 0x28:
    if (DAT_004495b4[4] < 0x191) {
      iVar10 = 400;
      goto LAB_0040cf0a;
    }
    pcVar3 = *(char **)(*DAT_004495b4 + 0xc80);
  }
  piVar7 = DAT_004495b4;
  uVar5 = 0xffffffff;
  do {
    pcVar9 = pcVar3;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar3 = pcVar9 + -uVar5;
  pcVar9 = &DAT_00448e68;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar9 = pcVar9 + 1;
  }
LAB_0040d11f:
  if (iVar8 < piVar7[4]) {
    pbVar4 = *(byte **)(*piVar7 + iVar8 * 8);
  }
  else {
    pbVar4 = (byte *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                  0xa412,iVar8);
  }
  FUN_004407a6((uint *)&DAT_00448e68);
  FUN_004381e5(&DAT_00448a3c,pbVar4);
  FUN_004066e0(*(void **)(param_1 + 4),&DAT_00448a3c,0x15,1);
  return;
}


// ==== FUN_0040d1d0 @ 0040d1d0 size=69

undefined4 __fastcall FUN_0040d1d0(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00407330(*(int *)(param_1 + 0xc));
  if (iVar1 != 0) {
    FUN_00404330();
    FUN_00406e90(*(void **)(param_1 + 0xc),4);
    FUN_00409a60(*(int *)(param_1 + 8));
    FUN_004035b0(DAT_004495b0,0x15,100);
    return 1;
  }
  return 0;
}


// ==== FUN_0040d220 @ 0040d220 size=166

undefined4 __fastcall FUN_0040d220(int param_1)

{
  undefined4 uVar1;
  
  *(int *)(param_1 + 0x38) = DAT_0044920c;
  uVar1 = DAT_00449208;
  *(undefined4 *)(param_1 + 0x34) = DAT_00449208;
  *(int *)(param_1 + 0x3c) = DAT_00449210;
  if (DAT_00449210 == 0) {
    switch(uVar1) {
    case 0:
      *(undefined4 *)(param_1 + 0x34) = 6;
      *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
      break;
    case 1:
      *(undefined4 *)(param_1 + 0x34) = 0;
      *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
      break;
    case 3:
      *(undefined4 *)(param_1 + 0x34) = 2;
      *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
      break;
    case 5:
      if (*(int *)(param_1 + 0x38) != 4) {
        *(undefined4 *)(param_1 + 0x34) = 4;
        *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
      }
      break;
    case 6:
      if (*(int *)(param_1 + 0x38) == 0x3d) {
        *(undefined4 *)(param_1 + 0x38) = 0x3c;
        *(undefined4 *)(param_1 + 0x34) = 5;
      }
    }
  }
  if (*(int *)(param_1 + 0x38) != DAT_0044920c) {
    *(undefined4 *)(param_1 + 0x3c) = DAT_00449214;
    return 1;
  }
  return 0;
}


// ==== FUN_0040d2f0 @ 0040d2f0 size=44

undefined4 __fastcall FUN_0040d2f0(int param_1)

{
  switch(DAT_00449208) {
  case 0:
  case 2:
  case 6:
    return 1;
  default:
    return 0;
  case 4:
    break;
  case 5:
    if (*(int *)(param_1 + 0x38) == 0x3c) {
      return 1;
    }
    return 0;
  }
  if (*(int *)(param_1 + 0x38) == 3) {
    return 0;
  }
  return 1;
}


// ==== FUN_0040d340 @ 0040d340 size=81

uint FUN_0040d340(uint param_1)

{
  undefined4 in_EAX;
  uint uVar1;
  int *piVar2;
  uint uVar3;
  
  uVar3 = param_1 & 0xffff;
  uVar1 = CONCAT31((int3)((uint)in_EAX >> 8),(&DAT_004491cc)[uVar3]);
  if ((&DAT_004491cc)[uVar3] != '\0') {
    uVar1 = 1;
    piVar2 = (int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + uVar3 * 4) + 300);
    do {
      if (((uVar1 != uVar3) && ((&DAT_004491cc)[uVar1] != '\0')) && (799999 < *piVar2)) {
        return uVar1;
      }
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 1;
    } while ((int)uVar1 < 0xd);
  }
  return uVar1 & 0xffff0000;
}


// ==== FUN_0040d3a0 @ 0040d3a0 size=30

undefined4 FUN_0040d3a0(ushort param_1)

{
  if ((6 < param_1) && (param_1 < 0xd)) {
    return 1;
  }
  return 0;
}


// ==== FUN_0040e450 @ 0040e450 size=50

void __fastcall FUN_0040e450(int *param_1)

{
  FUN_0040a190(*param_1);
  FUN_00406a00(param_1[1]);
  FUN_00409d40(param_1[2]);
  FUN_004073e0((int *)param_1[3]);
  FUN_0040e500((int)param_1);
  FUN_0040e5a0((int)param_1);
  return;
}


// ==== FUN_0040e490 @ 0040e490 size=111

void __fastcall FUN_0040e490(int param_1)

{
  int iVar1;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  iVar1 = FUN_00436cd0(*(void **)(param_1 + 0x10),&local_10);
  if (iVar1 != 0) {
    local_4 = local_4 + *(int *)(param_1 + 0x39c);
    local_c = local_c + *(int *)(param_1 + 0x39c);
    iVar1 = (**(code **)(*DAT_00448fb4 + 0x34))
                      (local_10,local_c,local_8 - local_10,local_4 - local_c);
    if (iVar1 != 0) {
      FUN_00436b50(*(void **)(param_1 + 0x10),0,0xffff,*(uint *)(param_1 + 0x37c));
    }
  }
  return;
}


// ==== FUN_0040e500 @ 0040e500 size=50

void __fastcall FUN_0040e500(int param_1)

{
  int iVar1;
  undefined4 local_10 [4];
  
  iVar1 = FUN_00436cd0(*(void **)(param_1 + 0x14),local_10);
  if (iVar1 != 0) {
    FUN_00436b50(*(void **)(param_1 + 0x14),0,0xffff,*(uint *)(param_1 + 0x37c));
  }
  return;
}


// ==== FUN_0040e540 @ 0040e540 size=86

void __fastcall FUN_0040e540(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_00448fb4 + 0x34))
                    (*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                     (int)*(short *)(*DAT_004495c0 + 0x3e4),(int)*(short *)(*DAT_004495c0 + 0x3e6));
  if (iVar1 != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(param_1 + 0x20),*(int *)(param_1 + 0x18),
                 *(int *)(param_1 + 0x1c) - *(int *)(param_1 + 0x39c),0x21);
  }
  return;
}


// ==== FUN_0040e5a0 @ 0040e5a0 size=77

void __fastcall FUN_0040e5a0(int param_1)

{
  FUN_0042f020(DAT_0044b9fc,*(int *)(param_1 + 0x20),
               *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30 +
               *(int *)(param_1 + 0x18),
               *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18 +
               *(int *)(param_1 + 0x1c),0x21);
  return;
}


// ==== FUN_0040e5f0 @ 0040e5f0 size=124

int FUN_0040e5f0(int param_1)

{
  int iVar1;
  undefined4 local_4;
  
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


// ==== FUN_0040e670 @ 0040e670 size=298

void __fastcall FUN_0040e670(int *param_1)

{
  int iVar1;
  
  if ((undefined4 *)param_1[4] != (undefined4 *)0x0) {
    FUN_004366f0((undefined4 *)param_1[4]);
    FUN_00429a40(&DAT_00449350,param_1[4],s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe1e);
    param_1[4] = 0;
  }
  if ((undefined4 *)param_1[5] != (undefined4 *)0x0) {
    FUN_004366f0((undefined4 *)param_1[5]);
    FUN_00429a40(&DAT_00449350,param_1[5],s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe24);
    param_1[5] = 0;
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe2b);
    *param_1 = 0;
  }
  FUN_00406d30();
  if (param_1[3] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[3],s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe33);
    param_1[3] = 0;
  }
  if (param_1[2] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[2],s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe3a);
    param_1[2] = 0;
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0xe41);
    param_1[1] = 0;
  }
  iVar1 = 0x25;
  do {
    FUN_0042adf0(DAT_00449590,iVar1,4,1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x28);
  iVar1 = 0x47;
  do {
    FUN_0042adf0(DAT_00449590,iVar1,4,1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x52);
  iVar1 = 0x52;
  do {
    FUN_0042adf0(DAT_00449590,iVar1,4,1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x59);
  return;
}


