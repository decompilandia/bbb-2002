// ==== FUN_004264a0 @ 004264a0 size=323

uint __thiscall FUN_004264a0(void *this,uint param_1,int param_2,int param_3)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int *piVar4;
  ushort uVar5;
  int local_1c;
  int local_18;
  uint local_14;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  local_1c = 0;
  local_4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  bVar1 = *(byte *)(param_2 * 0x100 + param_3 + 0x202c0 + (int)this);
  local_14 = (uint)bVar1;
  *(byte *)((int)this + *(short *)(local_4 + 0x5a) + 0x202c0 + *(short *)(local_4 + 0x58) * 0x100) =
       bVar1;
  while ((param_2 != *(short *)(local_4 + 0x58) || (param_3 != *(short *)(local_4 + 0x5a)))) {
    local_1c = local_1c + 1;
    if (8 < local_1c) {
      local_1c = 0;
      FUN_00426970(this,param_1,(char)param_2,(char)param_3);
    }
    piVar4 = &DAT_00444bc0;
    uVar5 = *(ushort *)((int)this + (param_2 * 0x100 + param_3) * 2 + 0x2c0);
    do {
      local_18 = param_3;
      local_10 = param_2;
      FUN_00426a80(&local_10,&local_18,*piVar4);
      iVar3 = local_10 * 0x100 + local_18;
      uVar2 = *(ushort *)((int)this + iVar3 * 2 + 0x2c0);
      if ((uVar2 < uVar5) && (*(byte *)(iVar3 + 0x202c0 + (int)this) == local_14)) {
        local_c = local_10;
        local_8 = local_18;
        uVar5 = uVar2;
      }
      piVar4 = piVar4 + 1;
    } while ((int)piVar4 < 0x444be0);
    param_2 = local_c;
    param_3 = local_8;
  }
  return local_14;
}


// ==== FUN_004265f0 @ 004265f0 size=627

void FUN_004265f0(uint param_1,int *param_2,int *param_3)

{
  undefined1 uVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  int *unaff_retaddr;
  int iVar17;
  uint uVar18;
  undefined4 uStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_14;
  int iStack_10;
  int iStack_8;
  int *piStack_4;
  
  iVar12 = 0xffff;
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  uVar1 = *(undefined1 *)(*(int *)(iVar2 + 4) + 0x4f8);
  if (((*param_2 != (int)*(short *)(iVar2 + 0x58)) || (*param_3 != (int)*(short *)(iVar2 + 0x5a)))
     && ((iVar4 = (**(code **)*DAT_00449598)(uVar1,*param_2,*param_3), iVar4 != 0 ||
         (iVar4 = (**(code **)(*DAT_00449598 + 4))(uVar1,*piStack_4,*unaff_retaddr), iVar4 == 0))))
  {
    iStack_20 = 0xffff;
    bVar3 = false;
    iVar4 = 1;
    uVar18 = 0xffffffff;
    piVar8 = DAT_00449598;
    do {
      iStack_1c = iVar4 << 3;
      iVar17 = 1;
      iStack_8 = 0;
      uVar9 = uVar18;
      uVar15 = uVar18;
      if (0 < iStack_1c) {
        do {
          iVar14 = *piStack_4 + uVar15;
          iVar16 = *unaff_retaddr + uVar9;
          if (((((iVar14 < piVar8[0x8005] + -1) && (0 < iVar14)) && (iVar16 < piVar8[0x8006] + -1))
              && (0 < iVar16)) &&
             (((iVar5 = (**(code **)*piVar8)(uStack_24,iVar14,iVar16), iVar5 == 0 &&
               (iVar5 = (**(code **)(*DAT_00449598 + 4))(uStack_24,iVar14,iVar16), iVar5 != 0)) ||
              ((piVar8 = DAT_00449598, iVar14 == *(short *)(iVar2 + 0x58) &&
               (iVar16 == *(short *)(iVar2 + 0x5a))))))) {
            bVar3 = true;
            iVar5 = ((uVar9 ^ (int)uVar9 >> 0x1f) - ((int)uVar9 >> 0x1f)) +
                    ((uVar15 ^ (int)uVar15 >> 0x1f) - ((int)uVar15 >> 0x1f));
            piVar8 = DAT_00449598;
            if (iVar5 < iStack_20) {
              uVar6 = iVar16 - *(short *)(iVar2 + 0x5a);
              uVar10 = (int)uVar6 >> 0x1f;
              uVar7 = iVar14 - *(short *)(iVar2 + 0x58);
              uVar11 = (int)uVar7 >> 0x1f;
              iVar13 = ((uVar6 ^ uVar10) - uVar10) + ((uVar7 ^ uVar11) - uVar11);
              iStack_20 = iVar5;
            }
            else if ((iVar5 != iStack_20) ||
                    (uVar6 = iVar16 - *(short *)(iVar2 + 0x5a), uVar10 = (int)uVar6 >> 0x1f,
                    uVar7 = iVar14 - *(short *)(iVar2 + 0x58), uVar11 = (int)uVar7 >> 0x1f,
                    iVar13 = ((uVar6 ^ uVar10) - uVar10) + ((uVar7 ^ uVar11) - uVar11),
                    iVar12 <= iVar13)) goto LAB_004267b9;
            iVar12 = iVar13;
            iStack_14 = iVar14;
            iStack_10 = iVar16;
          }
LAB_004267b9:
          if ((iVar4 < (int)(uVar15 + iVar17)) ||
             (iVar14 = iVar17, (int)(uVar15 + iVar17) < (int)uVar18)) {
            iVar14 = 0;
            iStack_8 = iVar17;
          }
          iVar17 = iVar14;
          iVar14 = iStack_8;
          if ((iVar4 < (int)(iStack_8 + uVar9)) || ((int)(iStack_8 + uVar9) < (int)uVar18)) {
            iStack_8 = 0;
            iVar17 = -iVar14;
          }
          iStack_1c = iStack_1c + -1;
          uVar9 = uVar9 + iStack_8;
          uVar15 = uVar15 + iVar17;
        } while (iStack_1c != 0);
      }
      iVar4 = iVar4 + 1;
      uVar18 = uVar18 - 1;
    } while (!bVar3);
    *piStack_4 = iStack_14;
    *unaff_retaddr = iStack_10;
  }
  return;
}


// ==== FUN_00426870 @ 00426870 size=120

void __thiscall FUN_00426870(void *this,uint param_1,uint *param_2,uint *param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = param_1 & 0xffff;
  uVar1 = *(ushort *)(*(int *)((int)this + 0x302c8) + uVar3 * 2);
  if (uVar1 != 0) {
    *param_2 = (uint)*(byte *)(*(int *)((int)this + 0x302c4) + (uint)uVar1 * 4);
    *param_3 = (uint)*(byte *)(*(int *)((int)this + 0x302c4) + 1 +
                              (uint)*(ushort *)(*(int *)((int)this + 0x302c8) + uVar3 * 2) * 4);
    return;
  }
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + uVar3 * 4);
  *param_2 = (int)*(short *)(iVar2 + 0x5c);
  *param_3 = (int)*(short *)(iVar2 + 0x5e);
  return;
}


// ==== FUN_004268f0 @ 004268f0 size=116

void __thiscall FUN_004268f0(void *this,uint param_1,uint *param_2,uint *param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 *puVar4;
  
  iVar3 = (param_1 & 0xffff) * 2;
  uVar1 = *(ushort *)(*(int *)((int)this + 0x302c8) + iVar3);
  if (uVar1 != 0) {
    puVar4 = (undefined2 *)(*(int *)((int)this + 0x302c4) + 2 + (uint)uVar1 * 4);
    uVar2 = *puVar4;
    *puVar4 = *(undefined2 *)((int)this + 0x306dc);
    puVar4 = (undefined2 *)(iVar3 + *(int *)((int)this + 0x302c8));
    *(undefined2 *)((int)this + 0x306dc) = *puVar4;
    *puVar4 = uVar2;
    *(int *)((int)this + 0x306e4) = *(int *)((int)this + 0x306e4) + -1;
  }
  FUN_00426870(this,param_1,param_2,param_3);
  return;
}


// ==== FUN_00426970 @ 00426970 size=149

void __thiscall FUN_00426970(void *this,uint param_1,undefined1 param_2,undefined1 param_3)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  int iVar3;
  
  if (*(ushort *)((int)this + 0x306dc) != 0) {
    puVar1 = (undefined2 *)
             (*(int *)((int)this + 0x302c4) + 2 + (uint)*(ushort *)((int)this + 0x306dc) * 4);
    uVar2 = *puVar1;
    iVar3 = (param_1 & 0xffff) * 2;
    *puVar1 = *(undefined2 *)(*(int *)((int)this + 0x302c8) + iVar3);
    *(undefined1 *)(*(int *)((int)this + 0x302c4) + (uint)*(ushort *)((int)this + 0x306dc) * 4) =
         param_2;
    *(undefined1 *)(*(int *)((int)this + 0x302c4) + 1 + (uint)*(ushort *)((int)this + 0x306dc) * 4)
         = param_3;
    *(undefined2 *)(*(int *)((int)this + 0x302c8) + iVar3) = *(undefined2 *)((int)this + 0x306dc);
    *(undefined2 *)((int)this + 0x306dc) = uVar2;
    *(int *)((int)this + 0x306e4) = *(int *)((int)this + 0x306e4) + 1;
  }
  return;
}


// ==== FUN_00426a10 @ 00426a10 size=111

void __thiscall FUN_00426a10(void *this,uint param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  int iVar4;
  
  iVar4 = (param_1 & 0xffff) * 2;
  uVar1 = *(ushort *)(*(int *)((int)this + 0x302c8) + iVar4);
  while (uVar1 != 0) {
    puVar3 = (undefined2 *)(*(int *)((int)this + 0x302c4) + 2 + (uint)uVar1 * 4);
    uVar2 = *puVar3;
    *puVar3 = *(undefined2 *)((int)this + 0x306dc);
    puVar3 = (undefined2 *)(*(int *)((int)this + 0x302c8) + iVar4);
    *(undefined2 *)((int)this + 0x306dc) = *puVar3;
    *puVar3 = uVar2;
    *(int *)((int)this + 0x306e4) = *(int *)((int)this + 0x306e4) + -1;
    uVar1 = *(ushort *)(*(int *)((int)this + 0x302c8) + iVar4);
  }
  return;
}


// ==== FUN_00426a80 @ 00426a80 size=39

void FUN_00426a80(int *param_1,int *param_2,int param_3)

{
  *param_1 = *param_1 + *(int *)(&DAT_00444be0 + param_3 * 4);
  *param_2 = *param_2 + *(int *)(&DAT_00444c00 + param_3 * 4);
  return;
}


// ==== FUN_00426ab0 @ 00426ab0 size=159

undefined1 FUN_00426ab0(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  uVar4 = param_4 - param_2;
  uVar6 = param_3 - param_1;
  iVar3 = (uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f);
  uVar1 = 0;
  iVar5 = (uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f);
  if ((uVar6 != 0) || (uVar4 != 0)) {
    if (iVar5 < iVar3) {
      iVar2 = (iVar5 * 0x100) / iVar3;
    }
    else {
      iVar2 = (iVar3 * 0x100) / iVar5;
    }
    iVar3 = (uint)(iVar5 < iVar3) + ((uint)(0 < (int)uVar4) + (uint)(0 < (int)uVar6) * 2) * 2;
    if (iVar2 < 0x34) {
      return (&DAT_00444c20)[iVar3 * 3];
    }
    if (iVar2 < 0xac) {
      return (&DAT_00444c21)[iVar3 * 3];
    }
    uVar1 = (&DAT_00444c22)[iVar3 * 3];
  }
  return uVar1;
}


// ==== FUN_00426b50 @ 00426b50 size=130

undefined4 FUN_00426b50(int param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  undefined4 unaff_ESI;
  
  FUN_00426a80(&param_1,&param_2,param_3);
  if ((short)param_4 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined1 *)
             (*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (param_4 & 0xffff) * 4) + 4) + 0x4f8
             );
  }
  iVar2 = param_2;
  iVar1 = (**(code **)*DAT_00449598)(uVar3,param_1,param_2);
  if (iVar1 == 0) {
    iVar2 = (**(code **)(*DAT_00449598 + 4))(uVar3,iVar2,unaff_ESI);
    if (iVar2 != 0) {
      return 0;
    }
  }
  return 1;
}


// ==== FUN_00426be0 @ 00426be0 size=151

void __thiscall FUN_00426be0(void *this,undefined1 param_1,undefined1 param_2,int param_3)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = *(ushort *)((int)this + 0x306de);
  uVar3 = (uint)uVar1;
  uVar4 = *(int *)((int)this + 0x306ec) + param_3 & 0xff;
  *(undefined2 *)((int)this + 0x306de) =
       *(undefined2 *)(*(int *)((int)this + 0x302cc) + 2 + uVar3 * 4);
  *(undefined2 *)(*(int *)((int)this + 0x302cc) + 2 + uVar3 * 4) = 0;
  *(undefined1 *)(*(int *)((int)this + 0x302cc) + uVar3 * 4) = param_1;
  *(undefined1 *)(*(int *)((int)this + 0x302cc) + 1 + uVar3 * 4) = param_2;
  uVar2 = *(ushort *)((int)this + uVar4 * 2 + 0x304d0);
  if (uVar2 == 0) {
    *(ushort *)((int)this + uVar4 * 2 + 0x302d0) = uVar1;
  }
  else {
    *(ushort *)(*(int *)((int)this + 0x302cc) + 2 + (uint)uVar2 * 4) = uVar1;
  }
  *(ushort *)((int)this + uVar4 * 2 + 0x304d0) = uVar1;
  *(int *)((int)this + 0x306e8) = *(int *)((int)this + 0x306e8) + 1;
  return;
}


// ==== FUN_00426c80 @ 00426c80 size=204

void __thiscall FUN_00426c80(void *this,uint *param_1,uint *param_2)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  
  sVar2 = *(short *)((int)this + *(int *)((int)this + 0x306ec) * 2 + 0x302d0);
  while (sVar2 == 0) {
    uVar3 = *(int *)((int)this + 0x306ec) + 1U & 0xff;
    *(uint *)((int)this + 0x306ec) = uVar3;
    sVar2 = *(short *)((int)this + uVar3 * 2 + 0x302d0);
  }
  uVar1 = *(ushort *)((int)this + *(int *)((int)this + 0x306ec) * 2 + 0x302d0);
  iVar4 = (uint)uVar1 * 4;
  *param_1 = (uint)*(byte *)(*(int *)((int)this + 0x302cc) + iVar4);
  *param_2 = (uint)*(byte *)(*(int *)((int)this + 0x302cc) + 1 + iVar4);
  *(undefined2 *)((int)this + *(int *)((int)this + 0x306ec) * 2 + 0x302d0) =
       *(undefined2 *)(*(int *)((int)this + 0x302cc) + 2 + iVar4);
  if (*(short *)((int)this + *(int *)((int)this + 0x306ec) * 2 + 0x302d0) == 0) {
    *(undefined2 *)((int)this + *(int *)((int)this + 0x306ec) * 2 + 0x304d0) = 0;
  }
  *(undefined2 *)(*(int *)((int)this + 0x302cc) + 2 + iVar4) = *(undefined2 *)((int)this + 0x306de);
  *(ushort *)((int)this + 0x306de) = uVar1;
  *(int *)((int)this + 0x306e8) = *(int *)((int)this + 0x306e8) + -1;
  return;
}


// ==== FUN_00426d50 @ 00426d50 size=168

void FUN_00426d50(uint param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_EDI;
  byte bVar5;
  byte bVar6;
  int local_8;
  int local_4;
  
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  uVar2 = *(ushort *)(iVar3 + 0x58);
  uVar4 = (uint)(short)uVar2;
  bVar1 = *(byte *)(*(int *)(iVar3 + 4) + 0x4f8);
  local_8 = (int)*(short *)(iVar3 + 0x5a);
  param_1 = uVar4;
  local_4 = local_8;
  FUN_00426a80((int *)&param_1,&local_8,param_2);
  bVar5 = bVar1;
  (**(code **)(*DAT_00449598 + 0x1c))(bVar1,uVar4,local_4);
  bVar6 = (byte)uVar4;
  (**(code **)(*DAT_00449598 + 0x10))(bVar1,local_8,unaff_EDI);
  *(ushort *)(iVar3 + 0x56) = (ushort)bVar6;
  *(ushort *)(iVar3 + 0x54) = uVar2 & 0xff;
  *(ushort *)(iVar3 + 0x58) = (ushort)(byte)unaff_EDI;
  *(ushort *)(iVar3 + 0x5a) = (ushort)bVar5;
  return;
}


// ==== FUN_00426e00 @ 00426e00 size=136

void FUN_00426e00(uint param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  uVar1 = *(undefined1 *)(*(int *)(iVar2 + 4) + 0x4f8);
  (**(code **)(*DAT_00449598 + 0x28))
            (uVar1,(int)*(short *)(iVar2 + 0x54),(int)*(short *)(iVar2 + 0x56),0);
  (**(code **)(*DAT_00449598 + 0x28))
            (uVar1,(int)*(short *)(iVar2 + 0x58),(int)*(short *)(iVar2 + 0x5a),param_1);
  (**(code **)(*DAT_00449598 + 0x18))
            (uVar1,(int)*(short *)(iVar2 + 0x54),(int)*(short *)(iVar2 + 0x56));
  (**(code **)(*DAT_00449598 + 0xc))
            (uVar1,(int)*(short *)(iVar2 + 0x58),(int)*(short *)(iVar2 + 0x5a));
  return;
}


// ==== FUN_00426e90 @ 00426e90 size=167

void __thiscall FUN_00426e90(void *this,uint param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  FUN_00426a10(this,param_1);
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  bVar1 = **(byte **)(iVar2 + 4);
  if ((bVar1 & 2) == 0) {
    if ((bVar1 & 4) != 0) {
      iVar4 = 0;
      do {
        iVar5 = 0;
        do {
          iVar3 = *(int *)(iVar2 + 4);
          if (*(char *)(iVar3 + iVar4 * 8 + 0x4f4 + iVar5) != '\0') {
            FUN_00427140(this,(uint)*(byte *)(iVar3 + 0x526),
                         ((int)*(short *)(iVar2 + 0x40) - (uint)*(byte *)(iVar3 + 0x524)) + iVar4,
                         ((int)*(short *)(iVar2 + 0x42) - (uint)*(byte *)(iVar3 + 0x525)) + iVar5);
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 8);
        iVar4 = iVar4 + 1;
      } while (iVar4 < 6);
    }
    return;
  }
  FUN_00427140(this,(uint)(*(byte **)(iVar2 + 4))[0x4f8],(int)*(short *)(iVar2 + 0x54),
               (int)*(short *)(iVar2 + 0x56));
  return;
}


// ==== FUN_00426f40 @ 00426f40 size=167

void __thiscall FUN_00426f40(void *this,uint param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  FUN_00426a10(this,param_1);
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  bVar1 = **(byte **)(iVar2 + 4);
  if ((bVar1 & 2) == 0) {
    if ((bVar1 & 4) != 0) {
      iVar4 = 0;
      do {
        iVar5 = 0;
        do {
          iVar3 = *(int *)(iVar2 + 4);
          if (*(char *)(iVar3 + iVar4 * 8 + 0x4f4 + iVar5) != '\0') {
            FUN_004271b0(this,(uint)*(byte *)(iVar3 + 0x526),
                         ((int)*(short *)(iVar2 + 0x40) - (uint)*(byte *)(iVar3 + 0x524)) + iVar4,
                         ((int)*(short *)(iVar2 + 0x42) - (uint)*(byte *)(iVar3 + 0x525)) + iVar5);
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 8);
        iVar4 = iVar4 + 1;
      } while (iVar4 < 6);
    }
    return;
  }
  FUN_004271b0(this,(uint)(*(byte **)(iVar2 + 4))[0x4f8],(int)*(short *)(iVar2 + 0x54),
               (int)*(short *)(iVar2 + 0x56));
  return;
}


// ==== FUN_00426ff0 @ 00426ff0 size=330

void __fastcall FUN_00426ff0(int param_1)

{
  int *piVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  local_c = 1;
  piVar1 = DAT_00449598;
  if (1 < DAT_00449598[0x8005] + -1) {
    do {
      iVar6 = 1;
      if (1 < piVar1[0x8006] + -1) {
        do {
          local_10 = 0;
          if (*(short *)(param_1 + 0x306d4) != 0) {
            iVar4 = local_c << 8;
            do {
              iVar5 = 7;
              *(undefined1 *)(*(int *)(param_1 + 0x302c0) + iVar4 + iVar6) = 0;
              do {
                local_4 = local_c;
                local_8 = iVar6;
                FUN_00426a80(&local_4,&local_8,iVar5);
                iVar3 = *(int *)(param_1 + 0x302c0) + iVar4;
                *(char *)(iVar3 + iVar6) = *(char *)(iVar3 + iVar6) << 1;
                iVar3 = (**(code **)*DAT_00449598)(local_10,local_4,local_8);
                if ((iVar3 == 0) &&
                   (iVar3 = (**(code **)(*DAT_00449598 + 4))(local_10,local_4,local_8), iVar3 != 0))
                {
                  bVar2 = 0;
                }
                else {
                  bVar2 = 1;
                }
                iVar3 = *(int *)(param_1 + 0x302c0) + iVar4;
                iVar5 = iVar5 + -1;
                *(byte *)(iVar3 + iVar6) = *(byte *)(iVar3 + iVar6) | bVar2;
              } while (-1 < iVar5);
              local_10 = local_10 + 1;
              iVar4 = iVar4 + 0x20000;
              piVar1 = DAT_00449598;
            } while (local_10 < (int)(uint)*(ushort *)(param_1 + 0x306d4));
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < piVar1[0x8006] + -1);
      }
      local_c = local_c + 1;
    } while (local_c < piVar1[0x8005] + -1);
  }
  return;
}


// ==== FUN_00427140 @ 00427140 size=99

void __thiscall FUN_00427140(void *this,int param_1,int param_2,int param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = param_3;
  iVar5 = 0;
  iVar4 = param_1 * 0x200;
  do {
    param_1 = param_2;
    param_3 = iVar3;
    FUN_00426a80(&param_1,&param_3,iVar5);
    pbVar2 = (byte *)((iVar4 + param_1) * 0x100 + param_3 + *(int *)((int)this + 0x302c0));
    pbVar1 = &DAT_00444c38 + iVar5;
    iVar5 = iVar5 + 1;
    *pbVar2 = *pbVar2 | *pbVar1;
  } while (iVar5 < 8);
  return;
}


// ==== FUN_004271b0 @ 004271b0 size=127

void __thiscall FUN_004271b0(void *this,undefined4 param_1,int param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  byte *pbVar3;
  int unaff_EBP;
  
  iVar2 = (**(code **)(*DAT_00449598 + 4))(param_1,param_2,param_3);
  if (iVar2 != 0) {
    iVar2 = 0;
    do {
      FUN_00426a80((int *)&stack0x00000000,(int *)&stack0xfffffffc,iVar2);
      pbVar1 = &DAT_00444c40 + iVar2;
      pbVar3 = (byte *)((unaff_EBP * 0x200 + param_2) * 0x100 + *(int *)((int)this + 0x302c0) +
                       param_3);
      iVar2 = iVar2 + 1;
      *pbVar3 = *pbVar3 & *pbVar1;
    } while (iVar2 < 8);
  }
  return;
}


// ==== FUN_00427230 @ 00427230 size=11

void __fastcall FUN_00427230(int param_1)

{
  *(undefined4 *)(param_1 + 0x306f0) = 0;
  return;
}


// ==== FUN_00427240 @ 00427240 size=299

void __fastcall FUN_00427240(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (param_1[0xc0b0] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xc0b0],s_E__WORK_VSS_Game_Components_move_00444c48,0x49f);
  }
  if (param_1[0xc0b1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xc0b1],s_E__WORK_VSS_Game_Components_move_00444c48,0x4a1);
  }
  if (param_1[0xc0b2] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xc0b2],s_E__WORK_VSS_Game_Components_move_00444c48,0x4a3);
  }
  if (param_1[0xc0b3] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xc0b3],s_E__WORK_VSS_Game_Components_move_00444c48,0x4a5);
  }
  if (param_1[0xc1b4] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xc1b4],s_E__WORK_VSS_Game_Components_move_00444c48,0x4a7);
  }
  puVar2 = param_1;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x40;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x50;
  for (iVar1 = 0x60; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xc0b0] = 0;
  param_1[0xc0b1] = 0;
  param_1[0xc0b2] = 0;
  param_1[0xc0b3] = 0;
  param_1[0xc1b4] = 0;
  *(undefined2 *)(param_1 + 0xc1b5) = 0;
  *(undefined2 *)((int)param_1 + 0x306d6) = 0;
  *(undefined2 *)(param_1 + 0xc1b6) = 0;
  *(undefined2 *)((int)param_1 + 0x306da) = 0;
  *(undefined2 *)(param_1 + 0xc1b7) = 0;
  *(undefined2 *)((int)param_1 + 0x306de) = 0;
  param_1[0xc1b9] = 0;
  param_1[0xc1ba] = 0;
  param_1[0xc1bb] = 0;
  param_1[0xc1bc] = 0;
  return;
}


// ==== FUN_00427370 @ 00427370 size=19

void __fastcall FUN_00427370(undefined4 *param_1)

{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== FUN_00427390 @ 00427390 size=733

undefined4 __thiscall FUN_00427390(void *this,uint param_1,byte *param_2)

{
  uint *puVar1;
  ushort uVar2;
  FILE *pFVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint local_8;
  ushort *local_4;
  
  FUN_00427710((int *)this);
  pFVar3 = FUN_0042a170(param_1,param_2);
  if (pFVar3 != (FILE *)0x0) {
    puVar1 = (uint *)((int)this + 0xc);
    FUN_00438791((char *)puVar1,4,1,(int *)pFVar3);
    FUN_00438791((char *)((int)this + 0x10),4,1,(int *)pFVar3);
    FUN_00438791((char *)&local_8,4,1,(int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350,*puVar1 * 0xc,s_E__WORK_VSS_Game_Components_vide_00444c70,
                          0x2b);
    *(undefined4 **)this = puVar4;
    if (puVar4 != (undefined4 *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350,local_8,s_E__WORK_VSS_Game_Components_vide_00444c70,0x2c);
      *(undefined4 **)((int)this + 4) = puVar4;
      if (puVar4 != (undefined4 *)0x0) {
        puVar4 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x10) << 10,
                              s_E__WORK_VSS_Game_Components_vide_00444c70,0x2d);
        iVar7 = 0;
        *(undefined4 **)((int)this + 8) = puVar4;
        if (puVar4 != (undefined4 *)0x0) {
                    /* WARNING: Load size is inaccurate */
          FUN_00438791(*this,0xc,*puVar1,(int *)pFVar3);
          param_1 = 0;
          if (*puVar1 != 0) {
            do {
                    /* WARNING: Load size is inaccurate */
              *(int *)(*this + iVar7) = *(int *)(*this + iVar7) + *(int *)((int)this + 4);
                    /* WARNING: Load size is inaccurate */
              *(int *)(*this + 4 + iVar7) =
                   *(int *)(*this + 4 + iVar7) * 0x400 + *(int *)((int)this + 8);
                    /* WARNING: Load size is inaccurate */
              uVar2 = *(ushort *)(*this + 8 + iVar7);
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar5 = uVar2 >> 5 & 0x3f;
                }
                else {
                  uVar5 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (ushort)((uVar2 & 0x1f) <<
                                ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (ushort)(uVar5 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *(ushort *)(*this + 8 + iVar7) = uVar2;
                    /* WARNING: Load size is inaccurate */
              local_4 = (ushort *)(*this + 10 + iVar7);
              uVar2 = *local_4;
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar5 = uVar2 >> 5 & 0x3f;
                }
                else {
                  uVar5 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (ushort)((uVar2 & 0x1f) <<
                                ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (ushort)(uVar5 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *local_4 = uVar2;
              param_1 = param_1 + 1;
              iVar7 = iVar7 + 0xc;
            } while (param_1 < *(uint *)((int)this + 0xc));
          }
          FUN_00438791(*(char **)((int)this + 8),*(int *)((int)this + 0x10) << 10,1,(int *)pFVar3);
          uVar5 = 0;
          if ((*(uint *)((int)this + 0x10) & 0x7fffff) != 0) {
            do {
              uVar2 = *(ushort *)(*(int *)((int)this + 8) + uVar5 * 2);
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar6 = uVar2 >> 5 & 0x3f;
                }
                else {
                  uVar6 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (ushort)((uVar2 & 0x1f) <<
                                ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (ushort)(uVar6 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *(ushort *)(*(int *)((int)this + 8) + uVar5 * 2) = uVar2;
              uVar5 = uVar5 + 1;
            } while (uVar5 < (uint)(*(int *)((int)this + 0x10) << 9));
          }
          FUN_00438791(*(char **)((int)this + 4),local_8,1,(int *)pFVar3);
          FUN_004388a8(pFVar3);
          return 1;
        }
      }
    }
    FUN_004388a8(pFVar3);
    FUN_00427710((int *)this);
  }
  return 0;
}


// ==== FUN_00427670 @ 00427670 size=65

void __thiscall
FUN_00427670(void *this,int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
                    /* WARNING: Load size is inaccurate */
  FUN_00429340(*(byte **)(*this + param_1 * 0xc),
               (undefined4 *)(param_4 + (param_6 + (param_3 * param_5 + param_2 * 4) * 0xc) * 2),
               *(int *)(*this + 4 + param_1 * 0xc),param_5);
  return;
}


// ==== FUN_004276c0 @ 004276c0 size=65

void __thiscall
FUN_004276c0(void *this,int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
                    /* WARNING: Load size is inaccurate */
  FUN_004293a0(*(byte **)(*this + param_1 * 0xc),
               param_4 + (param_6 + (param_3 * param_5 + param_2 * 4) * 0xc) * 2,
               *(int *)(*this + 4 + param_1 * 0xc),param_5);
  return;
}


// ==== FUN_00427710 @ 00427710 size=97

void __fastcall FUN_00427710(int *param_1)

{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_Game_Components_vide_00444c70,0x6c);
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_Game_Components_vide_00444c70,0x6e);
  }
  if (param_1[2] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[2],s_E__WORK_VSS_Game_Components_vide_00444c70,0x70);
  }
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== FUN_00427780 @ 00427780 size=143

void __fastcall FUN_00427780(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_00442610;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[0x403] = 0;
  param_1[0x404] = 0;
  param_1[0x405] = 0;
  param_1[0x406] = 0;
  param_1[0x407] = 0;
  param_1[0x408] = 0;
  param_1[0x409] = 0;
  param_1[0x40a] = 0;
  param_1[0x40b] = 0;
  param_1[0x40c] = 0;
  param_1[0x40d] = 0;
  param_1[0x40e] = 0;
  param_1[0x40f] = 0;
  param_1[0x410] = 0;
  param_1[0x411] = 0;
  param_1[0x412] = 0;
  param_1[0x413] = 0;
  param_1[0x414] = 0;
  param_1[0x417] = 0;
  param_1[0x415] = 0;
  param_1[0x416] = 0;
  return;
}


// ==== FUN_00427810 @ 00427810 size=860

undefined4 __thiscall FUN_00427810(void *this,int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  
                    /* WARNING: Load size is inaccurate */
  (**(code **)(*this + 0x34))();
  iVar4 = param_1[2];
  *(int *)((int)this + 0x1044) = iVar4;
  iVar1 = param_1[3];
  *(int *)((int)this + 0x1048) = iVar1;
  *(int *)((int)this + 0x103c) = (param_1[2] - iVar4 >> 1) + *param_1;
  *(int *)((int)this + 0x1040) = (param_1[3] - iVar1 >> 1) + param_1[1];
  iVar1 = *(int *)(DAT_00449598 + 0x20014);
  iVar7 = 0;
  iVar2 = 0;
  if (0 < iVar4) {
    piVar3 = (int *)((int)this + 0x80c);
    do {
      *piVar3 = iVar2 >> 0x10;
      iVar7 = iVar7 + 1;
      iVar2 = iVar2 + (iVar1 << 0x10) / iVar4;
      piVar3 = piVar3 + 1;
    } while (iVar7 < *(int *)((int)this + 0x1044));
  }
  iVar4 = *(int *)(DAT_00449598 + 0x20018);
  iVar1 = *(int *)((int)this + 0x1048);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((int)this + 0xc0c);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)((int)this + 0x1048));
  }
  iVar4 = *(int *)((int)this + 0x1044);
  iVar1 = *(int *)(DAT_00449598 + 0x20014);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((int)this + 0xc);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(DAT_00449598 + 0x20014));
  }
  iVar4 = *(int *)((int)this + 0x1048);
  iVar1 = *(int *)(DAT_00449598 + 0x20018);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((int)this + 0x40c);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(DAT_00449598 + 0x20018));
  }
  iVar4 = FUN_0042d6e0(DAT_0044b9fc,*(undefined4 *)((int)this + 0x1044),
                       *(undefined4 *)((int)this + 0x1048),1,-1);
  *(int *)((int)this + 0x100c) = iVar4;
  if (iVar4 != 0) {
    iVar4 = FUN_0042d6e0(DAT_0044b9fc,*(undefined4 *)((int)this + 0x1044),
                         *(undefined4 *)((int)this + 0x1048),1,-1);
    *(int *)((int)this + 0x1010) = iVar4;
    if (iVar4 != 0) {
                    /* WARNING: Load size is inaccurate */
      (*(code *)**this)();
      *(int *)((int)this + 0x1024) = param_1[4];
      *(int *)((int)this + 0x1028) = param_1[5];
      *(int *)((int)this + 0x102c) = param_1[6];
      *(int *)((int)this + 0x1030) = param_1[7];
      *(int *)((int)this + 0x1034) = param_1[8];
      *(int *)((int)this + 0x1038) = param_1[9];
      *(short *)((int)this + 0x1060) = (short)param_1[0xe];
      *(int *)((int)this + 0x101c) =
           ((*(int *)((int)this + 0x1024) / 0x30 + 2) * *(int *)((int)this + 0x1044)) /
           *(int *)(DAT_00449598 + 0x20014) + 2;
      iVar4 = *(int *)(DAT_00449598 + 0x20018);
      *(undefined4 *)((int)this + 0x1014) = 0;
      *(undefined4 *)((int)this + 0x1018) = 0;
      *(int *)((int)this + 0x1020) =
           ((*(int *)((int)this + 0x1028) / 0x18 + 2) * *(int *)((int)this + 0x1048)) / iVar4 + 2;
      *(int *)((int)this + 0x104c) = param_1[10];
      *(int *)((int)this + 0x1050) = param_1[0xb];
      *(int *)((int)this + 0x105c) = param_1[0xd];
      *(int *)((int)this + 0x1054) = param_1[0xc];
      puVar5 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x104c) << 2,
                            s_E__WORK_VSS_Game_Components_vide_00444c70,0xd8);
      *(undefined4 **)((int)this + 4) = puVar5;
      if (puVar5 != (undefined4 *)0x0) {
        puVar5 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x104c) << 2,
                              s_E__WORK_VSS_Game_Components_vide_00444c70,0xd9);
        *(undefined4 **)((int)this + 8) = puVar5;
        if (puVar5 != (undefined4 *)0x0) {
          puVar5 = *(undefined4 **)((int)this + 4);
          for (uVar6 = *(uint *)((int)this + 0x104c) & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar5 = 0;
            puVar5 = puVar5 + 1;
          }
          for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
            *(undefined1 *)puVar5 = 0;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
          }
          puVar5 = *(undefined4 **)((int)this + 8);
          for (uVar6 = *(uint *)((int)this + 0x104c) & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar5 = 0;
            puVar5 = puVar5 + 1;
          }
          for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
            *(undefined1 *)puVar5 = 0;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
          }
          iVar4 = 0;
          if (0 < *(int *)((int)this + 0x104c)) {
            do {
              puVar5 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x1054) * 6,
                                    s_E__WORK_VSS_Game_Components_vide_00444c70,0xdf);
              *(undefined4 **)(*(int *)((int)this + 4) + iVar4 * 4) = puVar5;
              if (puVar5 == (undefined4 *)0x0) {
                return 0;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < *(int *)((int)this + 0x104c));
          }
          return 1;
        }
      }
    }
  }
  return 0;
}


// ==== FUN_004282d0 @ 004282d0 size=33

void __fastcall FUN_004282d0(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar3 = *(undefined4 **)(param_1 + 8);
  for (uVar1 = *(uint *)(param_1 + 0x104c) & 0x3fffffff; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined1 *)puVar3 = 0;
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  return;
}


// ==== FUN_00428380 @ 00428380 size=92

void __fastcall FUN_00428380(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_00448fb4 + 0x34))
                    (*(undefined4 *)(param_1 + 0x103c),*(undefined4 *)(param_1 + 0x1040),
                     *(undefined4 *)(param_1 + 0x1044),*(undefined4 *)(param_1 + 0x1048));
  if (iVar1 != 0) {
    FUN_0042ee50(DAT_0044b9fc,*(int *)(param_1 + 0x1010),(int *)0x0,*(int *)(param_1 + 0x103c),
                 *(int *)(param_1 + 0x1040) - *(int *)(param_1 + 0x1028),0);
  }
  return;
}


// ==== FUN_004283e0 @ 004283e0 size=298

void __fastcall FUN_004283e0(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 4) != 0) {
    iVar2 = 0;
    if (0 < *(int *)(param_1 + 0x104c)) {
      do {
        iVar1 = *(int *)(*(int *)(param_1 + 4) + iVar2 * 4);
        if (iVar1 != 0) {
          FUN_00429a40(&DAT_00449350,iVar1,s_E__WORK_VSS_Game_Components_vide_00444c70,0x1ec);
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)(param_1 + 0x104c));
    }
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 4),s_E__WORK_VSS_Game_Components_vide_00444c70,
                 0x1ee);
  }
  if (*(int *)(param_1 + 8) != 0) {
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 8),s_E__WORK_VSS_Game_Components_vide_00444c70,
                 0x1f1);
  }
  if (*(int *)(param_1 + 0x100c) != 0) {
    FUN_0042d860(DAT_0044b9fc,*(int *)(param_1 + 0x100c));
  }
  if (*(int *)(param_1 + 0x1010) != 0) {
    FUN_0042d860(DAT_0044b9fc,*(int *)(param_1 + 0x1010));
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0x100c) = 0;
  *(undefined4 *)(param_1 + 0x1010) = 0;
  *(undefined4 *)(param_1 + 0x1014) = 0;
  *(undefined4 *)(param_1 + 0x1018) = 0;
  *(undefined4 *)(param_1 + 0x101c) = 0;
  *(undefined4 *)(param_1 + 0x1020) = 0;
  *(undefined4 *)(param_1 + 0x1024) = 0;
  *(undefined4 *)(param_1 + 0x1028) = 0;
  *(undefined4 *)(param_1 + 0x102c) = 0;
  *(undefined4 *)(param_1 + 0x1030) = 0;
  *(undefined4 *)(param_1 + 0x1034) = 0;
  *(undefined4 *)(param_1 + 0x1038) = 0;
  *(undefined4 *)(param_1 + 0x103c) = 0;
  *(undefined4 *)(param_1 + 0x1040) = 0;
  *(undefined4 *)(param_1 + 0x1044) = 0;
  *(undefined4 *)(param_1 + 0x1048) = 0;
  *(undefined4 *)(param_1 + 0x104c) = 0;
  *(undefined4 *)(param_1 + 0x1050) = 0;
  *(undefined4 *)(param_1 + 0x105c) = 0;
  *(undefined4 *)(param_1 + 0x1054) = 0;
  *(undefined4 *)(param_1 + 0x1058) = 0;
  return;
}


