// ==== FUN_00423fc0 @ 00423fc0 size=21

void __fastcall FUN_00423fc0(int *param_1)

{
  uint uVar1;
  
  uVar1 = (**(code **)(*param_1 + 0x14))();
  if ((uVar1 & 1) != 0) {
    (**(code **)(*param_1 + 0x18))();
  }
  return;
}


// ==== FUN_00423fe0 @ 00423fe0 size=6

undefined4 FUN_00423fe0(void)

{
  return 1;
}


// ==== FUN_00424010 @ 00424010 size=7

void __fastcall FUN_00424010(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_00442464;
  return;
}


// ==== FUN_00424020 @ 00424020 size=148

undefined4 * __thiscall
FUN_00424020(void *this,ushort param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  undefined4 *puVar4;
  int iVar5;
  
  FUN_00423ec0(this,param_1);
  *(undefined ***)this = &PTR_FUN_00442490;
  *(undefined2 *)((int)this + 0x38) = param_2;
  *(undefined2 *)((int)this + 0x3a) = param_3;
  *(undefined1 *)((int)this + 0x3c) = *(undefined1 *)(*(int *)((int)this + 4) + 0x4ed);
  puVar4 = (undefined4 *)((int)this + 0x14);
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  iVar5 = 0;
  iVar2 = 0;
  puVar3 = (ushort *)((int)this + 0x18);
  do {
    if ((iVar5 < (int)(uint)*(byte *)(*(int *)((int)this + 4) + 0x4ec)) &&
       ((*(byte *)(iVar2 + 0x12 + *(int *)((int)this + 4)) & 2) != 0)) {
      iVar1 = 1;
    }
    else {
      iVar1 = 0;
    }
    iVar2 = iVar2 + 0x10;
    puVar3[-2] = (ushort)(iVar1 << 0xe) | puVar3[-2] & 0xbfff;
    *puVar3 = *puVar3 | 0xfff;
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 3;
  } while (iVar2 < 0x60);
  return (undefined4 *)this;
}


// ==== FUN_004240c0 @ 004240c0 size=17

void __fastcall FUN_004240c0(int *param_1)

{
  FUN_00423fc0(param_1);
  (**(code **)(*param_1 + 100))();
  return;
}


// ==== FUN_00424190 @ 00424190 size=46

void __thiscall FUN_00424190(void *this,int param_1,uint param_2)

{
  ushort *puVar1;
  
  puVar1 = (ushort *)((int)this + param_1 * 6 + 0x14);
  *puVar1 = *puVar1 & 0xff00 ^ (ushort)param_2 & 0xf | (ushort)((param_2 & 0xf) << 4);
  return;
}


// ==== FUN_00424400 @ 00424400 size=46

void __fastcall FUN_00424400(int *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(char *)(param_1[1] + 0x4ec) != '\0') {
    do {
      (**(code **)(*param_1 + 0x60))(iVar1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < (int)(uint)*(byte *)(param_1[1] + 0x4ec));
  }
  return;
}


// ==== FUN_00424450 @ 00424450 size=518

undefined4 __thiscall FUN_00424450(void *this,int param_1,int *param_2)

{
  ushort *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int unaff_EBX;
  int iVar6;
  int unaff_retaddr;
  
  if (((*(byte *)((int)this + param_1 * 6 + 0x15) & 0x40) != 0) &&
     ((*(byte *)((int)this + 0x12) & 4) == 0)) {
    puVar1 = (ushort *)((int)this + (param_1 * 3 + 0xc) * 2);
    param_2[6] = 0;
    uVar2 = (*puVar1 & 0xfc0) >> 6;
    if (uVar2 == 0x3f) {
      *(short *)(param_2 + 8) =
           (short)((*(ushort *)(param_1 * 0x10 + 0x12 + *(int *)((int)this + 4)) & 0x1e00) >> 9);
    }
    else {
      *(ushort *)(param_2 + 8) =
           (ushort)*(byte *)((*(ushort *)((int)this + param_1 * 6 + 0x16) >> 8) + 0xe4 +
                            *(int *)((int)this + 4) +
                            (uint)*(ushort *)(*(int *)((int)this + 4) + 0x66 + (uVar2 & 0x1f) * 4));
    }
    if ((short)param_2[8] != 8) {
      if ((short)param_2[8] != 0) {
        param_2[6] = 8;
      }
                    /* WARNING: Load size is inaccurate */
      iVar3 = (**(code **)(*this + 0x68))(param_1);
      uVar2 = (uint)(byte)*puVar1;
      if ((uVar2 & 0x3f) == 0x3f) {
        iVar6 = 0;
        unaff_retaddr = param_1;
      }
      else {
        iVar6 = *(int *)((int)this + 4);
        uVar2 = uVar2 & 0x1f;
        uVar4 = (uint)*(byte *)(*(ushort *)(iVar6 + 0x66 + uVar2 * 4) + 0xe4 +
                               iVar6 + (uint)*(byte *)(unaff_EBX + 0x16));
        if (uVar4 == 0xfc) {
          return 0;
        }
        iVar6 = uVar4 + *(ushort *)(iVar6 + 100 + uVar2 * 4);
      }
      iVar5 = unaff_retaddr * 0x10;
      if ((*(byte *)(iVar5 + 0x12 + *(int *)((int)this + 4)) & 1) == 0) {
        if (8 < (*(byte *)(unaff_EBX + 0x14) & 0xf)) {
          param_2[6] = param_2[6] | 2;
        }
        uVar2 = 0;
      }
      else {
        uVar2 = *(byte *)(unaff_EBX + 0x14) & 0xf;
        if (8 < uVar2) {
          uVar2 = 0x10 - uVar2;
          param_2[6] = param_2[6] | 2;
        }
      }
      *param_2 = uVar2 + iVar6 + iVar3;
      iVar3 = *(int *)(iVar5 + 4 + *(int *)((int)this + 4));
      param_2[1] = iVar3;
      if ((*(byte *)(iVar5 + 0x12 + *(int *)((int)this + 4)) & 4) == 0) {
        param_2[1] = (uint)*(ushort *)(param_2 + 8) * 0x200 + iVar3;
      }
      else {
        param_2[6] = param_2[6] | 0x10;
        *(undefined2 *)((int)param_2 + 0x22) =
             *(undefined2 *)((unaff_retaddr + 1) * 0x10 + *(int *)((int)this + 4));
      }
      param_2[2] = (int)*(short *)(iVar5 + 8 + *(int *)((int)this + 4)) +
                   (int)*(short *)(*(int *)((int)this + 4) + 0x4e8) +
                   (int)*(short *)((int)this + 0x38);
      param_2[3] = (int)*(short *)(iVar5 + 10 + *(int *)((int)this + 4)) +
                   (int)*(short *)(*(int *)((int)this + 4) + 0x4ea) +
                   (int)*(short *)((int)this + 0x3a);
      param_2[7] = (uint)*(byte *)(*(int *)((int)this + 4) + 0x4f0);
      param_2[4] = (uint)*(byte *)(iVar5 + 0xc + *(int *)((int)this + 4));
      param_2[5] = (uint)*(byte *)(iVar5 + 0xd + *(int *)((int)this + 4));
      return 1;
    }
  }
  return 0;
}


// ==== FUN_00424660 @ 00424660 size=541

undefined4 __thiscall FUN_00424660(void *this,int *param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar3 = *(int *)((int)this + 4);
  if (*(char *)(iVar3 + 0x5c) == '\0') {
    return 0;
  }
  if ((*(byte *)((int)this + 0x12) & 4) != 0) {
    return 0;
  }
  if (*(byte *)((int)this + 0x3c) == 0xff) {
    *(undefined2 *)(param_1 + 8) = 4;
                    /* WARNING: Load size is inaccurate */
    iVar3 = (**(code **)(*this + 0x68))(5);
    param_1[6] = 4;
    iVar6 = 0;
    if ((*(byte *)(*(int *)((int)this + 4) + 0x62) & 1) != 0) {
      uVar4 = *(byte *)((int)this + 0x14) & 0xf;
      if (8 < uVar4) {
        param_1[6] = 6;
        uVar4 = 0x10 - uVar4;
      }
      goto LAB_00424805;
    }
    if (8 < (*(byte *)((int)this + 0x14) & 0xf)) {
      param_1[6] = 6;
    }
  }
  else {
    uVar4 = (uint)*(byte *)((int)this + 0x3c);
    if ((*(byte *)((int)this + uVar4 * 6 + 0x15) & 0x40) == 0) {
      return 0;
    }
    uVar2 = (*(ushort *)((int)this + (uVar4 * 3 + 0xc) * 2) & 0xfc0) >> 6;
    if (uVar2 == 0x3f) {
      *(short *)(param_1 + 8) = (short)((*(ushort *)(uVar4 * 0x10 + 0x12 + iVar3) & 0x1e00) >> 9);
    }
    else {
      *(ushort *)(param_1 + 8) =
           (ushort)*(byte *)((*(ushort *)((int)this + uVar4 * 6 + 0x16) >> 8) + 0xe4 +
                            iVar3 + (uint)*(ushort *)(iVar3 + 0x66 + (uVar2 & 0x1f) * 4));
    }
    if (*(ushort *)(param_1 + 8) == 8) {
      return 0;
    }
    param_1[6] = 4;
    *(ushort *)(param_1 + 8) = (*(ushort *)(param_1 + 8) >> 1) + 4;
                    /* WARNING: Load size is inaccurate */
    iVar3 = (**(code **)(*this + 0x68))(5);
    uVar2 = (uint)*(byte *)((int)this + 0x3c);
    uVar4 = (uint)*(byte *)((int)this + (uVar2 * 3 + 0xc) * 2);
    if ((uVar4 & 0x3f) == 0x3f) {
      iVar6 = 0;
    }
    else {
      uVar4 = uVar4 & 0x1f;
      uVar5 = (uint)*(byte *)(*(ushort *)(*(int *)((int)this + 4) + 0x66 + uVar4 * 4) + 0xe4 +
                             *(int *)((int)this + 4) + (uint)*(byte *)((int)this + uVar2 * 6 + 0x16)
                             );
      if (uVar5 == 0xfc) {
        return 0;
      }
      iVar6 = uVar5 + *(ushort *)(*(int *)((int)this + 4) + 100 + uVar4 * 4);
    }
    bVar1 = *(byte *)((int)this + uVar2 * 6 + 0x14);
    if ((*(byte *)(uVar2 * 0x10 + 0x12 + *(int *)((int)this + 4)) & 1) != 0) {
      uVar4 = bVar1 & 0xf;
      if (8 < uVar4) {
        uVar4 = 0x10 - uVar4;
        param_1[6] = param_1[6] | 2;
      }
      goto LAB_00424805;
    }
    if (8 < (bVar1 & 0xf)) {
      param_1[6] = param_1[6] | 2;
    }
  }
  uVar4 = 0;
LAB_00424805:
  param_1[1] = 0;
  *param_1 = uVar4 + iVar6 + iVar3;
  param_1[2] = (int)*(short *)(*(int *)((int)this + 4) + 0x4e8) +
               (int)*(short *)(*(int *)((int)this + 4) + 0x58) + (int)*(short *)((int)this + 0x38);
  param_1[3] = (int)*(short *)(*(int *)((int)this + 4) + 0x4ea) +
               (int)*(short *)(*(int *)((int)this + 4) + 0x5a) + (int)*(short *)((int)this + 0x3a);
  param_1[7] = (uint)*(byte *)(*(int *)((int)this + 4) + 0x4f1);
  param_1[4] = (uint)*(byte *)(*(int *)((int)this + 4) + 0x5c);
  param_1[5] = (uint)*(byte *)(*(int *)((int)this + 4) + 0x5d);
  return 1;
}


// ==== FUN_00424910 @ 00424910 size=11

void __fastcall FUN_00424910(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_00442490;
  FUN_00424010(param_1);
  return;
}


// ==== FUN_00424920 @ 00424920 size=178

int * __thiscall FUN_00424920(void *this,ushort param_1,short param_2,short param_3)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_00441128;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_00424020(this,param_1,param_2 * 0x30,param_3 * 0x18);
  local_4 = 0;
  *(byte *)((int)this + 0x48) = *(byte *)((int)this + 0x48) & 0xf0;
  *(undefined ***)this = &PTR_FUN_00442508;
  *(undefined4 *)((int)this + 0x40) = 0;
  *(undefined4 *)((int)this + 0x44) = 0;
  *(undefined1 *)((int)this + 0x49) = 0;
  *(undefined1 *)((int)this + 0x4a) = 0;
  *(undefined2 *)((int)this + 0x4c) = 0;
  *(undefined2 *)((int)this + 0x4e) = 0;
  *(undefined2 *)((int)this + 0x50) = 0;
  *(undefined1 *)((int)this + 0x52) = 0;
  *(undefined2 *)((int)this + 0x62) = 0;
  *(undefined2 *)((int)this + 0x60) = 0;
  *(undefined2 *)((int)this + 100) = 0;
  *(short *)((int)this + 0x5c) = param_2;
  *(short *)((int)this + 0x58) = param_2;
  *(short *)((int)this + 0x54) = param_2;
  *(short *)((int)this + 0x5e) = param_3;
  *(short *)((int)this + 0x5a) = param_3;
  *(short *)((int)this + 0x56) = param_3;
  FUN_00424ed0((int *)this);
  ExceptionList = local_c;
  return (int *)this;
}


// ==== FUN_004249e0 @ 004249e0 size=117

bool __thiscall FUN_004249e0(void *this,char *param_1)

{
  bool bVar1;
  
  if (*param_1 != '\0') {
    bVar1 = FUN_00423f10(this,param_1);
    return bVar1;
  }
  if (*(short *)((int)this + 0xe) == 0) {
    if ((((*(byte *)((int)this + 0x48) & 1) == 0) &&
        ((ushort)(byte)param_1[1] == *(ushort *)((int)this + 0x54))) &&
       ((ushort)(byte)param_1[2] == *(ushort *)((int)this + 0x56))) {
      return true;
    }
    if (((ushort)(byte)param_1[1] == *(ushort *)((int)this + 0x5c)) &&
       ((ushort)(byte)param_1[2] == *(ushort *)((int)this + 0x5e))) {
      return true;
    }
  }
  return false;
}


// ==== FUN_00424a60 @ 00424a60 size=89

void __thiscall FUN_00424a60(void *this,char *param_1)

{
  undefined2 extraout_var;
  
  if (*param_1 != '\0') {
    FUN_00423f40(this,param_1);
    FUN_00425540(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)this + 10)));
    return;
  }
  *(undefined2 *)((int)this + 0xe) = 0;
  *(ushort *)((int)this + 0x5c) = (ushort)(byte)param_1[1];
  *(ushort *)((int)this + 0x5e) = (ushort)(byte)param_1[2];
  FUN_00425540(DAT_004495b8,CONCAT22((short)((uint)this >> 0x10),*(undefined2 *)((int)this + 10)));
  return;
}


// ==== FUN_00424cc0 @ 00424cc0 size=43

undefined4 __fastcall FUN_00424cc0(int param_1)

{
  undefined4 uVar1;
  
  if (*(short *)(param_1 + 0xe) != 0) {
    uVar1 = FUN_00423fe0();
    return uVar1;
  }
  uVar1 = 1;
  if ((*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) ||
     (*(short *)(param_1 + 0x5a) != *(short *)(param_1 + 0x5e))) {
    uVar1 = 3;
  }
  return uVar1;
}


// ==== FUN_00424cf0 @ 00424cf0 size=182

void __fastcall FUN_00424cf0(int *param_1,undefined4 param_2)

{
  undefined2 extraout_var;
  undefined4 uStack_10;
  
  if ((*(byte *)((int)param_1 + 0x12) & 4) == 0) {
    uStack_10 = CONCAT22((short)((uint)param_2 >> 0x10),*(undefined2 *)((int)param_1 + 10));
    (**(code **)(*DAT_00449598 + 0x48))();
    FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)param_1 + 10)));
    (**(code **)(*param_1 + 4))(&stack0xfffffff8,3);
    (**(code **)(*param_1 + 8))(&uStack_10,3);
    param_1[0x10] = 0;
    *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xf0;
    *(short *)(param_1 + 0x17) = (short)param_1[0x15];
    *(short *)(param_1 + 0x16) = (short)param_1[0x15];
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
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfc | 4;
    *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
    *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  }
  return;
}


// ==== FUN_00424db0 @ 00424db0 size=263

void __thiscall FUN_00424db0(void *this,int param_1,int param_2,int param_3)

{
  ushort uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  uint uVar2;
  
  if ((*(byte *)((int)this + 0x12) & 4) != 0) {
    if ((param_1 == -1) || (param_2 == -1)) {
      param_1 = (int)*(short *)((int)this + 0x54);
      param_2 = (int)*(short *)((int)this + 0x56);
    }
    if (param_3 == 0) {
      (**(code **)(*DAT_00449598 + 0x4c))
                (*(undefined1 *)(*(int *)((int)this + 4) + 0x4f8),&param_1,&param_2);
    }
    else if (param_3 == 1) {
      (**(code **)(*DAT_00449598 + 0x4c))(0xffffffff,&param_1,&param_2);
    }
    uVar1 = (ushort)param_1 & 0xff;
    *(ushort *)((int)this + 0x5c) = uVar1;
    *(ushort *)((int)this + 0x58) = uVar1;
    *(ushort *)((int)this + 0x54) = uVar1;
    uVar1 = (ushort)param_2 & 0xff;
    *(ushort *)((int)this + 0x5e) = uVar1;
    *(ushort *)((int)this + 0x5a) = uVar1;
    *(ushort *)((int)this + 0x56) = uVar1;
    uVar2 = CONCAT31((int3)((uint)param_1 >> 8),*(undefined1 *)((int)this + 0x12)) & 0xfffffffb;
    *(ushort *)((int)this + 0x38) = (ushort)param_1 * 0x30;
    *(ushort *)((int)this + 0x3a) = (ushort)param_2 * 0x18;
    *(byte *)((int)this + 0x12) = (byte)uVar2 | 3;
    (**(code **)(*DAT_00449598 + 0x44))
              (CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)this + 10)));
    FUN_00426e90(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)this + 10)));
    FUN_00425540(DAT_004495b8,CONCAT22(extraout_var_00,*(undefined2 *)((int)this + 10)));
                    /* WARNING: Load size is inaccurate */
    (**(code **)(*this + 0x84))();
  }
  return;
}


// ==== FUN_00424ed0 @ 00424ed0 size=94

void __fastcall FUN_00424ed0(int *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar2 = param_1[1];
  if (*(char *)(iVar2 + 0x4ec) != '\0') {
    do {
      bVar1 = *(byte *)(iVar2 + 0x4fa + iVar4);
      uVar3 = (**(code **)(*param_1 + 0x40))(iVar4);
      if (uVar3 != bVar1) {
        (**(code **)(*param_1 + 0x50))(iVar4,*(undefined1 *)(iVar4 + 0x4fa + param_1[1]));
      }
      iVar2 = param_1[1];
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(byte *)(iVar2 + 0x4ec));
  }
  return;
}


// ==== FUN_00424f30 @ 00424f30 size=94

void __fastcall FUN_00424f30(int *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar2 = param_1[1];
  if (*(char *)(iVar2 + 0x4ec) != '\0') {
    do {
      bVar1 = *(byte *)(iVar2 + 0x500 + iVar4);
      uVar3 = (**(code **)(*param_1 + 0x40))(iVar4);
      if (uVar3 != bVar1) {
        (**(code **)(*param_1 + 0x50))(iVar4,*(undefined1 *)(iVar4 + 0x500 + param_1[1]));
      }
      iVar2 = param_1[1];
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(byte *)(iVar2 + 0x4ec));
  }
  return;
}


// ==== FUN_00424f90 @ 00424f90 size=11

void __fastcall FUN_00424f90(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_00442508;
  FUN_00424910(param_1);
  return;
}


// ==== FUN_00424fa0 @ 00424fa0 size=61

undefined4 * __thiscall FUN_00424fa0(void *this,ushort param_1,short param_2,short param_3)

{
  FUN_00424020(this,param_1,param_2 * 0x30,param_3 * 0x18);
  *(short *)((int)this + 0x42) = param_3;
  *(undefined ***)this = &PTR_LAB_00442594;
  *(short *)((int)this + 0x40) = param_2;
  return (undefined4 *)this;
}


// ==== FUN_00425100 @ 00425100 size=219

void __thiscall FUN_00425100(void *this,int param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined2 extraout_var;
  
  if ((*(byte *)((int)this + 0x12) & 4) != 0) {
    if ((param_1 == -1) || (param_2 == -1)) {
      param_1 = (int)*(short *)((int)this + 0x40);
      param_2 = (int)*(short *)((int)this + 0x42);
    }
    if (param_3 == 0) {
      (**(code **)(*DAT_00449598 + 0x4c))
                (*(undefined1 *)(*(int *)((int)this + 4) + 0x526),&param_1,&param_2);
    }
    else if (param_3 == 1) {
      (**(code **)(*DAT_00449598 + 0x4c))(0xffffffff,&param_1,&param_2);
    }
    *(ushort *)((int)this + 0x40) = (ushort)param_1 & 0xff;
    *(ushort *)((int)this + 0x42) = (ushort)param_2 & 0xff;
    uVar1 = CONCAT31((int3)((uint)param_2 >> 8),*(undefined1 *)((int)this + 0x12)) & 0xfffffffb;
    *(ushort *)((int)this + 0x38) = (ushort)param_1 * 0x30;
    *(ushort *)((int)this + 0x3a) = (ushort)param_2 * 0x18;
    *(byte *)((int)this + 0x12) = (byte)uVar1 | 3;
    (**(code **)(*DAT_00449598 + 0x44))
              (CONCAT22((short)(uVar1 >> 0x10),*(undefined2 *)((int)this + 10)));
    FUN_00426e90(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)this + 10)));
  }
  return;
}


// ==== FUN_004251e0 @ 004251e0 size=140

undefined4 * __fastcall FUN_004251e0(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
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
  return param_1;
}


// ==== FUN_00425270 @ 00425270 size=646

undefined4 __thiscall
FUN_00425270(void *this,int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
            int param_5,byte *param_6)

{
  undefined4 *puVar1;
  FILE *pFVar2;
  char *pcVar3;
  int *piVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  void *local_4;
  
  local_4 = this;
  FUN_00427240((undefined4 *)this);
  *(short *)((int)this + 0x306d4) = (short)param_1;
  *(undefined2 *)((int)this + 0x306d6) = param_2;
  *(undefined2 *)((int)this + 0x306da) = param_4;
  *(undefined2 *)((int)this + 0x306d8) = param_3;
  puVar1 = FUN_00429480(&DAT_00449350,param_1 << 0x11,s_E__WORK_VSS_Game_Components_move_00444c48,
                        0x38);
  *(undefined4 **)((int)this + 0x302c0) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1 = FUN_00429480(&DAT_00449350,(uint)*(ushort *)((int)this + 0x306d6) << 2,
                          s_E__WORK_VSS_Game_Components_move_00444c48,0x39);
    *(undefined4 **)((int)this + 0x302c4) = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      puVar1 = FUN_00429480(&DAT_00449350,(uint)*(ushort *)((int)this + 0x306d8) << 1,
                            s_E__WORK_VSS_Game_Components_move_00444c48,0x3a);
      *(undefined4 **)((int)this + 0x302c8) = puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        puVar1 = FUN_00429480(&DAT_00449350,(uint)*(ushort *)((int)this + 0x306da) << 2,
                              s_E__WORK_VSS_Game_Components_move_00444c48,0x3b);
        *(undefined4 **)((int)this + 0x302cc) = puVar1;
        if (puVar1 != (undefined4 *)0x0) {
          uVar6 = (uint)*(ushort *)((int)this + 0x306d8) << 1;
          iVar10 = 0;
          puVar1 = *(undefined4 **)((int)this + 0x302c8);
          for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *puVar1 = 0;
            puVar1 = puVar1 + 1;
          }
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *(undefined1 *)puVar1 = 0;
            puVar1 = (undefined4 *)((int)puVar1 + 1);
          }
          if (*(short *)((int)this + 0x306d4) != 0) {
            do {
              iVar9 = iVar10 * 0x20000;
              puVar1 = (undefined4 *)(*(int *)((int)this + 0x302c0) + iVar9);
              for (iVar8 = 0x4000; iVar8 != 0; iVar8 = iVar8 + -1) {
                *puVar1 = 0xffffffff;
                puVar1 = puVar1 + 1;
              }
              iVar10 = iVar10 + 1;
              puVar1 = (undefined4 *)(*(int *)((int)this + 0x302c0) + 0x10000 + iVar9);
              for (iVar8 = 0x4000; iVar8 != 0; iVar8 = iVar8 + -1) {
                *puVar1 = 0x1010101;
                puVar1 = puVar1 + 1;
              }
            } while ((ushort)iVar10 < *(ushort *)((int)this + 0x306d4));
          }
          uVar5 = 1;
          if (1 < (int)(*(ushort *)((int)this + 0x306d6) - 1)) {
            uVar7 = 1;
            do {
              uVar5 = uVar5 + 1;
              *(ushort *)(*(int *)((int)this + 0x302c4) + 2 + uVar7 * 4) = uVar5;
              uVar7 = (uint)uVar5;
            } while ((int)uVar7 < (int)(*(ushort *)((int)this + 0x306d6) - 1));
          }
          *(undefined2 *)
           (*(int *)((int)this + 0x302c4) + -2 + (uint)*(ushort *)((int)this + 0x306d6) * 4) = 0;
          *(undefined2 *)((int)this + 0x306dc) = 1;
          *(undefined4 *)((int)this + 0x306e4) = 0;
          pFVar2 = FUN_0042a170(param_5,param_6);
          if (pFVar2 != (FILE *)0x0) {
            FUN_00438791((char *)&local_4,4,1,(int *)pFVar2);
            FUN_00438791((char *)this,0x100,1,(int *)pFVar2);
            FUN_00438791((char *)((int)this + 0x100),0x40,1,(int *)pFVar2);
            FUN_00438791((char *)((int)this + 0x140),0x180,1,(int *)pFVar2);
            pcVar3 = (char *)FUN_00429480(&DAT_00449350,(uint)local_4,
                                          s_E__WORK_VSS_Game_Components_move_00444c48,0x58);
            *(char **)((int)this + 0x306d0) = pcVar3;
            if (pcVar3 != (char *)0x0) {
              FUN_00438791(pcVar3,(uint)local_4,1,(int *)pFVar2);
              FUN_004388a8(pFVar2);
              iVar10 = 8;
              piVar4 = (int *)this;
              do {
                iVar8 = 8;
                do {
                  if (*piVar4 != 0) {
                    *piVar4 = *(int *)((int)this + 0x306d0) + *piVar4;
                  }
                  piVar4 = piVar4 + 1;
                  iVar8 = iVar8 + -1;
                } while (iVar8 != 0);
                iVar10 = iVar10 + -1;
              } while (iVar10 != 0);
              return 1;
            }
            FUN_004388a8(pFVar2);
          }
        }
      }
    }
  }
  return 0;
}


// ==== FUN_00425500 @ 00425500 size=61

void __thiscall FUN_00425500(void *this,uint param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  *(undefined1 *)(iVar1 + 0x52) = 0;
  *(undefined2 *)(iVar1 + 0x62) = 0;
  *(undefined2 *)(iVar1 + 0x60) = 0;
  *(byte *)(iVar1 + 0x48) = *(byte *)(iVar1 + 0x48) | 4;
  FUN_00426f40(this,param_1);
  return;
}


// ==== FUN_00425540 @ 00425540 size=54

void __thiscall FUN_00425540(void *this,uint param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  if ((**(byte **)(iVar1 + 4) & 2) != 0) {
    *(byte *)(iVar1 + 0x48) = *(byte *)(iVar1 + 0x48) & 0xfd | 4;
    FUN_00426a10(this,param_1);
  }
  return;
}


// ==== FUN_00425580 @ 00425580 size=1439

undefined1 __thiscall FUN_00425580(void *this,uint param_1)

{
  void *pvVar1;
  int *piVar2;
  byte bVar3;
  short sVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int iVar5;
  uint uVar6;
  int iVar7;
  short *psVar8;
  uint uVar9;
  ushort uVar10;
  
  piVar2 = *(int **)(*(int *)((int)DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  uVar10 = (ushort)param_1;
  switch(*(undefined1 *)((int)piVar2 + 0x52)) {
  case 0:
    bVar3 = FUN_004239e0(DAT_0044958c,uVar10);
    if (CONCAT31(extraout_var,bVar3) != 0) {
      return 1;
    }
    *(byte *)(piVar2 + 0x12) = *(byte *)(piVar2 + 0x12) | 4;
    uVar6 = FUN_00425b40(this,param_1);
    if (uVar6 != 0xfffffffe) {
      if (uVar6 == 0xffffffff) {
        return 2;
      }
      (**(code **)(*piVar2 + 0x88))();
      (**(code **)(*piVar2 + 0x5c))(0,uVar6 * 2);
      *(undefined1 *)((int)piVar2 + 0x52) = 1;
      return 3;
    }
    return 5;
  case 1:
    bVar3 = FUN_004239e0(DAT_0044958c,uVar10);
    if (CONCAT31(extraout_var_00,bVar3) != 0) {
      return 1;
    }
    iVar5 = (**(code **)(*piVar2 + 0x4c))(0);
    iVar7 = (**(code **)(*piVar2 + 0x48))(0);
    if (iVar7 != iVar5) {
      return 3;
    }
    *(byte *)(piVar2 + 0x12) = *(byte *)(piVar2 + 0x12) | 4;
    uVar6 = FUN_00425b40(this,param_1);
    if (uVar6 == 0xfffffffe) {
      *(undefined1 *)((int)piVar2 + 0x52) = 0;
      return 5;
    }
    if (uVar6 == 0xffffffff) {
      *(undefined1 *)((int)piVar2 + 0x52) = 0;
      return 2;
    }
    iVar5 = (**(code **)(*piVar2 + 0x48))(0);
    if (iVar5 >> 1 != uVar6) {
      (**(code **)(*piVar2 + 0x5c))(0,uVar6 * 2);
      return 3;
    }
    *(undefined2 *)((int)piVar2 + 0x5a) = *(undefined2 *)((int)piVar2 + 0x56);
    *(short *)(piVar2 + 0x16) = (short)piVar2[0x15];
    FUN_00426d50(param_1,uVar6);
    piVar2[0x10] = *(int *)((int)this + uVar6 * 0x24);
    iVar5 = (**(code **)(*piVar2 + 0x80))();
    pvVar1 = (void *)((int)this +
                     (iVar5 + (*(byte *)(uVar6 * 9 + 0x100 + (int)this) + 5) * 0x10) * 4);
    piVar2[0x11] = (int)pvVar1;
    uVar10 = *(ushort *)((int)pvVar1 + 2);
    *(undefined1 *)((int)piVar2 + 0x52) = 2;
    *(ushort *)(piVar2 + 0x19) = uVar10 >> 1;
    return 3;
  case 2:
    if ((*(byte *)(piVar2 + 0x12) & 8) == 0) {
      sVar4 = (**(code **)(*DAT_00449598 + 0x24))
                        (*(undefined1 *)(piVar2[1] + 0x4f8),(int)(short)piVar2[0x16],
                         (int)*(short *)((int)piVar2 + 0x5a));
      if (sVar4 == 0) {
        (**(code **)(*piVar2 + 0x3c))(0);
        uVar10 = *(ushort *)(piVar2 + 0x19);
        iVar5 = piVar2[0x10];
        *(undefined1 *)((int)piVar2 + 0x52) = 3;
        *(ushort *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
        uVar6 = (**(code **)(*piVar2 + 0x48))(0);
        uVar9 = (uint)(uVar10 >> 8);
        if (uVar9 < *(ushort *)(piVar2 + 0x19) >> 8) {
          iVar7 = (*(ushort *)(piVar2 + 0x19) >> 8) - uVar9;
          psVar8 = (short *)(iVar5 + uVar9 * 2);
          do {
            *(short *)(piVar2 + 0xe) = (short)piVar2[0xe] + ((short)(*psVar8 << 10) >> 10);
            *(short *)((int)piVar2 + 0x3a) =
                 *(short *)((int)piVar2 + 0x3a) + ((short)(*psVar8 << 4) >> 10);
            uVar6 = uVar6 + ((int)*psVar8 >> 0xc);
            iVar7 = iVar7 + -1;
            psVar8 = psVar8 + 1;
          } while (iVar7 != 0);
        }
        (**(code **)(*piVar2 + 0x58))(0,uVar6 & 0xf);
        (**(code **)(*piVar2 + 0x5c))(0,uVar6 & 0xf);
        return 3;
      }
      (**(code **)(*piVar2 + 0x38))(0);
      return 3;
    }
    *(byte *)(piVar2 + 0x12) = *(byte *)(piVar2 + 0x12) & 0xf7;
    uVar6 = (**(code **)(*piVar2 + 0x14))();
    if ((uVar6 & 2) == 0) {
      bVar3 = FUN_004239e0(DAT_0044958c,uVar10);
      return CONCAT31(extraout_var_01,bVar3) != 0;
    }
    *(undefined1 *)((int)piVar2 + 0x52) = 0;
    return 3;
  case 3:
    uVar10 = *(ushort *)(piVar2 + 0x19);
    iVar5 = piVar2[0x10];
    *(ushort *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
    uVar6 = (**(code **)(*piVar2 + 0x48))(0);
    uVar9 = (uint)(uVar10 >> 8);
    if (uVar9 < *(ushort *)(piVar2 + 0x19) >> 8) {
      iVar7 = (*(ushort *)(piVar2 + 0x19) >> 8) - uVar9;
      psVar8 = (short *)(iVar5 + uVar9 * 2);
      do {
        *(short *)(piVar2 + 0xe) = (short)piVar2[0xe] + ((short)(*psVar8 << 10) >> 10);
        *(short *)((int)piVar2 + 0x3a) =
             *(short *)((int)piVar2 + 0x3a) + ((short)(*psVar8 << 4) >> 10);
        uVar6 = uVar6 + ((int)*psVar8 >> 0xc);
        iVar7 = iVar7 + -1;
        psVar8 = psVar8 + 1;
      } while (iVar7 != 0);
    }
    (**(code **)(*piVar2 + 0x58))(0,uVar6 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0,uVar6 & 0xf);
    if (*(ushort *)(piVar2[0x11] + 2) <= *(ushort *)(piVar2 + 0x19)) {
      *(undefined1 *)((int)piVar2 + 0x52) = 4;
      return 3;
    }
    break;
  case 4:
    FUN_00426e00(param_1);
    uVar6 = (**(code **)(*piVar2 + 0x14))();
    if ((uVar6 & 2) == 0) {
      iVar5 = (**(code **)(*piVar2 + 0x48))(0);
      *(short *)(piVar2 + 0x15) = (short)piVar2[0x16];
      *(byte *)(piVar2 + 0x12) = *(byte *)(piVar2 + 0x12) | 8;
      *(undefined2 *)((int)piVar2 + 0x56) = *(undefined2 *)((int)piVar2 + 0x5a);
      piVar2[0x10] = *(int *)((int)this + (iVar5 >> 1) * 0x24);
      iVar7 = (**(code **)(*piVar2 + 0x80))();
      bVar3 = *(byte *)((iVar5 >> 1) * 9 + 0x100 + (int)this);
      *(undefined1 *)((int)piVar2 + 0x52) = 5;
      piVar2[0x11] = (int)((int)this + (iVar7 + (bVar3 + 5) * 0x10) * 4);
    }
    else {
      uVar6 = FUN_00425b40(this,param_1);
      if ((uVar6 != 0xffffffff) && (uVar6 != 0xfffffffe)) {
        iVar5 = (**(code **)(*piVar2 + 0x48))(0);
        iVar5 = *(int *)((int)this + (uVar6 + (iVar5 >> 1) * 8) * 4);
        piVar2[0x10] = iVar5;
        if (iVar5 != 0) {
          FUN_00426d50(param_1,uVar6);
          iVar5 = (**(code **)(*piVar2 + 0x48))(0);
          bVar3 = *(byte *)(uVar6 + 0x100 + (iVar5 >> 1) * 8 + (int)this);
          iVar5 = (**(code **)(*piVar2 + 0x80))();
          *(undefined1 *)((int)piVar2 + 0x52) = 5;
          piVar2[0x11] = (int)((int)this + ((bVar3 + 5) * 0x10 + iVar5) * 4);
          goto LAB_004259fd;
        }
      }
      iVar5 = (**(code **)(*piVar2 + 0x48))(0);
      *(undefined2 *)((int)piVar2 + 0x56) = *(undefined2 *)((int)piVar2 + 0x5a);
      *(short *)(piVar2 + 0x15) = (short)piVar2[0x16];
      piVar2[0x10] = *(int *)((int)this + (iVar5 >> 1) * 0x24);
      iVar7 = (**(code **)(*piVar2 + 0x80))();
      bVar3 = *(byte *)((int)this + (iVar5 >> 1) * 9 + 0x100);
      *(undefined1 *)((int)piVar2 + 0x52) = 6;
      piVar2[0x11] = (int)((int)this + (iVar7 + (bVar3 + 5) * 0x10) * 4);
    }
LAB_004259fd:
    psVar8 = (short *)piVar2[0x10];
    *(undefined2 *)(piVar2 + 0x19) = *(undefined2 *)piVar2[0x11];
    uVar9 = (**(code **)(*piVar2 + 0x48))(0);
    for (uVar6 = (uint)(*(ushort *)(piVar2 + 0x19) >> 8); uVar6 != 0; uVar6 = uVar6 - 1) {
      *(short *)(piVar2 + 0xe) = (short)piVar2[0xe] + ((short)(*psVar8 << 10) >> 10);
      *(short *)((int)piVar2 + 0x3a) =
           *(short *)((int)piVar2 + 0x3a) + ((short)(*psVar8 << 4) >> 10);
      uVar9 = uVar9 + ((int)*psVar8 >> 0xc);
      psVar8 = psVar8 + 1;
    }
    (**(code **)(*piVar2 + 0x58))(0,uVar9 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0,uVar9 & 0xf);
    return 4;
  case 5:
  case 6:
    uVar10 = *(ushort *)(piVar2 + 0x19);
    iVar5 = piVar2[0x10];
    *(ushort *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
    uVar6 = (**(code **)(*piVar2 + 0x48))(0);
    uVar9 = (uint)(uVar10 >> 8);
    if (uVar9 < *(ushort *)(piVar2 + 0x19) >> 8) {
      iVar7 = (*(ushort *)(piVar2 + 0x19) >> 8) - uVar9;
      psVar8 = (short *)(iVar5 + uVar9 * 2);
      do {
        *(short *)(piVar2 + 0xe) = (short)piVar2[0xe] + ((short)(*psVar8 << 10) >> 10);
        *(short *)((int)piVar2 + 0x3a) =
             *(short *)((int)piVar2 + 0x3a) + ((short)(*psVar8 << 4) >> 10);
        uVar6 = uVar6 + ((int)*psVar8 >> 0xc);
        iVar7 = iVar7 + -1;
        psVar8 = psVar8 + 1;
      } while (iVar7 != 0);
    }
    (**(code **)(*piVar2 + 0x58))(0,uVar6 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0,uVar6 & 0xf);
    if (*(ushort *)(piVar2[0x11] + 2) >> 1 <= *(ushort *)(piVar2 + 0x19)) {
      *(byte *)((int)piVar2 + 0x52) = (*(char *)((int)piVar2 + 0x52) != '\x05') - 1U & 2;
    }
  }
  return 3;
}


// ==== FUN_00425b40 @ 00425b40 size=425

uint __thiscall FUN_00425b40(void *this,uint param_1)

{
  int iVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  void *local_4;
  
  uVar3 = param_1;
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  local_4 = this;
  FUN_00426870(this,param_1,(uint *)&local_4,&param_1);
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
    FUN_004268f0(this,uVar3,(uint *)&local_4,&param_1);
  }
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x5c)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5e))) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  FUN_004265f0(uVar3,(int *)&local_4,(int *)&param_1);
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
    if ((bVar2) && (*(short *)(iVar1 + 0xe) == 0)) {
      *(ushort *)(iVar1 + 0x5c) = (ushort)(byte)local_4;
      *(ushort *)(iVar1 + 0x5e) = (ushort)(byte)param_1;
    }
    return 0xffffffff;
  }
  uVar4 = FUN_00425cf0(this,uVar3,(int)local_4,param_1);
  if (uVar4 == 0xffffffff) {
    if ((0x800 < *(int *)((int)this + 0x306f0)) && (*(char *)(iVar1 + 0x52) == '\0')) {
      return 0xfffffffe;
    }
    iVar5 = FUN_00425ec0(uVar3,local_4,param_1);
    if (*(int *)((int)this + 0x306e0) == 0) {
      return 0xffffffff;
    }
    if (iVar5 == 0) {
      local_4 = (void *)(int)*(short *)(iVar1 + 0x5c);
      param_1 = (uint)*(short *)(iVar1 + 0x5e);
      FUN_004262c0(this,(int *)&local_4,(int *)&param_1,(int)*(short *)(iVar1 + 0x58),
                   (int)*(short *)(iVar1 + 0x5a));
      if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
         (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
        return 0xffffffff;
      }
      FUN_00426a10(this,uVar3);
      FUN_00426970(this,uVar3,(char)local_4,(char)param_1);
    }
    *(byte *)(iVar1 + 0x48) = *(byte *)(iVar1 + 0x48) | 4;
    uVar4 = FUN_004264a0(this,uVar3,(int)local_4,param_1);
  }
  return uVar4;
}


// ==== FUN_00425cf0 @ 00425cf0 size=462

uint __thiscall FUN_00425cf0(void *this,uint param_1,int param_2,int param_3)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int local_14;
  int local_10;
  int local_8;
  int local_4;
  
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  if ((*(byte *)(iVar3 + 0x48) & 4) != 0) {
    iVar10 = 0;
    *(byte *)(iVar3 + 0x48) = *(byte *)(iVar3 + 0x48) & 0xfb;
    iVar4 = param_2 - *(short *)(iVar3 + 0x58);
    if (iVar4 < 1) {
      iVar4 = -iVar4;
    }
    else {
      iVar10 = 4;
    }
    iVar5 = param_3 - *(short *)(iVar3 + 0x5a);
    if (iVar5 < 1) {
      iVar5 = -iVar5;
    }
    else {
      iVar10 = iVar10 + 2;
    }
    iVar6 = iVar4;
    if (iVar5 < iVar4) {
      iVar10 = iVar10 + 1;
      iVar6 = iVar5;
      iVar5 = iVar4;
    }
    *(undefined1 *)(iVar3 + 0x49) = *(undefined1 *)(iVar10 + 0x444a50);
    *(undefined1 *)(iVar3 + 0x4a) = *(undefined1 *)(iVar10 + 0x444a58);
    sVar2 = (short)iVar6;
    *(short *)(iVar3 + 0x4c) = sVar2 * 2 - (short)iVar5;
    *(short *)(iVar3 + 0x4e) = (sVar2 - (short)iVar5) * 2;
    *(short *)(iVar3 + 0x50) = sVar2 * 2;
  }
  local_8 = (int)*(short *)(iVar3 + 0x58);
  uVar8 = (uint)*(byte *)(*(int *)(iVar3 + 4) + 0x4f8);
  local_14 = 0;
  local_10 = (int)*(short *)(iVar3 + 0x4c);
  local_4 = (int)*(short *)(iVar3 + 0x5a);
  while( true ) {
    if (local_10 < 0) {
      sVar2 = *(short *)(iVar3 + 0x50);
      bVar1 = *(byte *)(iVar3 + 0x49);
    }
    else {
      sVar2 = *(short *)(iVar3 + 0x4e);
      bVar1 = *(byte *)(iVar3 + 0x4a);
    }
    local_10 = local_10 + sVar2;
    uVar9 = (uint)bVar1;
    if (local_14 == 0) {
      uVar7 = FUN_00426b50(local_8,local_4,uVar9,param_1);
    }
    else {
      uVar7 = (uint)*(byte *)((uVar8 * 0x200 + local_8) * 0x100 + *(int *)((int)this + 0x302c0) +
                             local_4) & *(uint *)(uVar9 * 4 + 0x444a60);
    }
    FUN_00426a80(&local_8,&local_4,uVar9);
    local_14 = local_14 + 1;
    if ((1 < *(byte *)((uVar8 * 0x200 + 0x100 + local_8) * 0x100 + *(int *)((int)this + 0x302c0) +
                      local_4)) || (uVar7 != 0)) break;
    if ((local_8 == param_2) && (local_4 == param_3)) {
      sVar2 = *(short *)(iVar3 + 0x4c);
      if (sVar2 < 0) {
        *(short *)(iVar3 + 0x4c) = *(short *)(iVar3 + 0x50) + sVar2;
        return (uint)*(byte *)(iVar3 + 0x49);
      }
      *(short *)(iVar3 + 0x4c) = *(short *)(iVar3 + 0x4e) + sVar2;
      return (uint)*(byte *)(iVar3 + 0x4a);
    }
  }
  return 0xffffffff;
}


// ==== FUN_00425ec0 @ 00425ec0 size=1014

int __thiscall FUN_00425ec0(void *param_1,int *param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  int *local_c;
  int local_8;
  uint local_4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + ((uint)param_2 & 0xffff) * 4);
  local_4 = (uint)*(byte *)(*(int *)(iVar2 + 4) + 0x4f8);
  local_14 = (uint)*(short *)(iVar2 + 0x58);
  local_18 = (uint)*(short *)(iVar2 + 0x5a);
  puVar6 = (undefined4 *)((int)param_1 + 0x2c0);
  for (iVar2 = 0xc000; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0xffffffff;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)((int)param_1 + (local_14 * 0x100 + local_18) * 2 + 0x2c0) = 0;
  *(undefined4 *)((int)param_1 + 0x306e0) = 0;
  *(undefined4 *)((int)param_1 + 0x306e8) = 0;
  *(undefined4 *)((int)param_1 + 0x306ec) = 0;
  *(undefined2 *)((int)param_1 + 0x306de) = 1;
  puVar6 = (undefined4 *)((int)param_1 + 0x302d0);
  for (iVar2 = 0x80; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)param_1 + 0x304d0);
  for (iVar2 = 0x80; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  iVar2 = 1;
  local_10 = 0;
  if (1 < (int)(*(ushort *)((int)param_1 + 0x306da) - 1)) {
    do {
      *(short *)(*(int *)((int)param_1 + 0x302cc) + 2 + iVar2 * 4) = (short)iVar2 + 1;
      iVar2 = iVar2 + 1;
    } while (iVar2 < (int)(*(ushort *)((int)param_1 + 0x306da) - 1));
  }
  local_c = &DAT_00444a80;
  *(undefined2 *)
   (*(int *)((int)param_1 + 0x302cc) + -2 + (uint)*(ushort *)((int)param_1 + 0x306da) * 4) = 0;
  uVar4 = (int)(local_14 - param_3) >> 0x1f;
  uVar5 = (int)(local_18 - param_4) >> 0x1f;
  local_8 = (uint)((int)((local_18 - param_4 ^ uVar5) - uVar5) <
                  (int)((local_14 - param_3 ^ uVar4) - uVar4)) +
            ((uint)((int)param_4 < (int)local_18) + (uint)((int)param_3 < (int)local_14) * 2) * 2;
  do {
    iVar2 = *local_c;
    iVar1 = FUN_00426b50(local_14,local_18,iVar2,(uint)param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      local_20 = local_18;
      FUN_00426a80((int *)&local_1c,(int *)&local_20,iVar2);
      iVar1 = (uint)*(byte *)((local_4 * 0x200 + 0x100 + local_1c) * 0x100 +
                              *(int *)((int)param_1 + 0x302c0) + local_20) +
              *(int *)(&DAT_00444ac0 + (iVar2 + local_8 * 8) * 4);
      *(short *)((int)param_1 + (local_1c * 0x100 + local_20) * 2 + 0x2c0) = (short)iVar1;
      *(char *)(local_1c * 0x100 + local_20 + 0x202c0 + (int)param_1) = (char)iVar2;
      FUN_00426be0(param_1,(char)local_1c,(char)local_20,iVar1);
      *(int *)((int)param_1 + 0x306e0) = iVar1;
      if ((local_1c == param_3) && (local_20 == param_4)) {
        local_10 = 1;
      }
    }
    local_c = local_c + 1;
  } while ((int)local_c < 0x444aa0);
  iVar2 = *(int *)((int)param_1 + 0x306e8);
  *(undefined4 *)((int)param_1 + 0x306ec) = 1;
  while ((0 < iVar2 && (local_10 == 0))) {
    FUN_00426c80(param_1,&local_14,&local_18);
    uVar4 = (int)(local_14 - param_3) >> 0x1f;
    uVar5 = (int)(local_18 - param_4) >> 0x1f;
    local_8 = (uint)((int)((local_18 - param_4 ^ uVar5) - uVar5) <
                    (int)((local_14 - param_3 ^ uVar4) - uVar4)) +
              ((uint)((int)param_4 < (int)local_18) + (uint)((int)param_3 < (int)local_14) * 2) * 2;
    iVar2 = local_14 * 0x100 + local_18;
    *(uint *)((int)param_1 + 0x306e0) = (uint)*(ushort *)((int)param_1 + iVar2 * 2 + 0x2c0);
    local_c = (int *)(uint)*(byte *)(iVar2 + 0x202c0 + (int)param_1);
    param_2 = &DAT_00444a80;
    iVar2 = local_4 * 0x200;
    uVar4 = local_14;
    do {
      iVar1 = *param_2;
      if (((&DAT_00444aa0)[iVar1 * 4] &
          *(byte *)((iVar2 + uVar4) * 0x100 + local_18 + *(int *)((int)param_1 + 0x302c0))) == 0) {
        local_20 = local_18;
        local_1c = uVar4;
        FUN_00426a80((int *)&local_1c,(int *)&local_20,iVar1);
        iVar3 = local_1c * 0x100 + local_20;
        iVar1 = (uint)*(byte *)((iVar2 + 0x100 + local_1c) * 0x100 + local_20 +
                               *(int *)((int)param_1 + 0x302c0)) +
                *(int *)(&DAT_00444ac0 + (iVar1 + local_8 * 8) * 4) +
                *(int *)((int)param_1 + 0x306e0);
        uVar4 = local_14;
        if (iVar1 < (int)(uint)*(ushort *)((int)param_1 + iVar3 * 2 + 0x2c0)) {
          *(short *)((int)param_1 + iVar3 * 2 + 0x2c0) = (short)iVar1;
          *(undefined1 *)(local_1c * 0x100 + local_20 + 0x202c0 + (int)param_1) = local_c._0_1_;
          FUN_00426be0(param_1,(char)local_1c,(char)local_20,
                       iVar1 - *(int *)((int)param_1 + 0x306e0));
          uVar4 = local_14;
          if ((local_1c == param_3) && (local_20 == param_4)) {
            local_10 = 1;
          }
        }
      }
      param_2 = param_2 + 1;
    } while ((int)param_2 < 0x444aa0);
    iVar2 = *(int *)((int)param_1 + 0x306e8);
    *(int *)((int)param_1 + 0x306f0) = *(int *)((int)param_1 + 0x306f0) + 1;
  }
  return local_10;
}


// ==== FUN_004262c0 @ 004262c0 size=478

void __thiscall FUN_004262c0(void *this,int *param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int local_38;
  int local_34;
  uint local_30;
  int local_2c;
  int local_24;
  int local_20;
  int local_18;
  int local_14;
  
  iVar7 = 0xffff;
  local_2c = 0xffff;
  bVar3 = false;
  local_20 = 1;
  local_30 = 0xffffffff;
  do {
    local_24 = local_20 * 8;
    local_38 = 1;
    local_34 = 0;
    if (0 < local_24) {
      uVar4 = local_30;
      uVar10 = local_30;
      do {
        iVar1 = *param_1 + uVar4;
        iVar2 = *param_2 + uVar10;
        if ((((iVar1 < *(int *)(DAT_00449598 + 0x20014) + -1) && (0 < iVar1)) &&
            (iVar2 < *(int *)(DAT_00449598 + 0x20018) + -1)) &&
           ((0 < iVar2 && (*(short *)((int)this + (iVar1 * 0x100 + iVar2) * 2 + 0x2c0) != -1)))) {
          bVar3 = true;
          iVar9 = ((uVar10 ^ (int)uVar10 >> 0x1f) - ((int)uVar10 >> 0x1f)) +
                  ((uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f));
          if (iVar9 < local_2c) {
            uVar5 = iVar1 - param_3 >> 0x1f;
            uVar6 = iVar2 - param_4 >> 0x1f;
            iVar8 = ((iVar1 - param_3 ^ uVar5) - uVar5) + ((iVar2 - param_4 ^ uVar6) - uVar6);
            local_2c = iVar9;
          }
          else if ((iVar9 != local_2c) ||
                  (uVar5 = iVar1 - param_3 >> 0x1f, uVar6 = iVar2 - param_4 >> 0x1f,
                  iVar8 = ((iVar1 - param_3 ^ uVar5) - uVar5) + ((iVar2 - param_4 ^ uVar6) - uVar6),
                  iVar7 <= iVar8)) goto LAB_00426405;
          iVar7 = iVar8;
          local_18 = iVar1;
          local_14 = iVar2;
        }
LAB_00426405:
        if ((local_20 < (int)(uVar4 + local_38)) || ((int)(uVar4 + local_38) < (int)local_30)) {
          local_34 = local_38;
          local_38 = 0;
        }
        iVar1 = local_34;
        if ((local_20 < (int)(uVar10 + local_34)) || ((int)(uVar10 + local_34) < (int)local_30)) {
          local_34 = 0;
          local_38 = -iVar1;
        }
        uVar4 = uVar4 + local_38;
        uVar10 = uVar10 + local_34;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    local_20 = local_20 + 1;
    local_30 = local_30 - 1;
    if (bVar3) {
      *param_1 = local_18;
      *param_2 = local_14;
      return;
    }
  } while( true );
}


