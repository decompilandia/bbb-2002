```c
// Cleaned Ghidra decompilation for TileLayer/MapView helpers (0x00423f90..0x004249e0)

// ==== FinalizeSlot @ 00423f90 size=33
// Finalizes a slot if it is in the expected pending state.
void __fastcall FinalizeSlot(int param_1)
{
  if ((*(short *)(param_1 + 0xe) == 1) && (*(short *)(param_1 + 0x10) == 0)) {
    FUN_00423cf0(DAT_0044958c, *(ushort *)(param_1 + 10));
  }
  return;
}

// ==== TickOrRefresh @ 00423fc0 size=21
// Ticks or refreshes an object when its status bit is set.
void __fastcall TickOrRefresh(int *param_1)
{
  uint uVar1;

  uVar1 = (**(code **)(*param_1 + 0x14))();
  if ((uVar1 & 1) != 0) {
    (**(code **)(*param_1 + 0x18))();
  }
  return;
}

// ==== SetBaseVTable_442464 @ 00424010 size=7
// Installs the base vtable at 0x00442464.
void __fastcall SetBaseVTable_442464(undefined4 *param_1)
{
  *param_1 = &PTR_FUN_00442464;
  return;
}

// ==== TileLayer_ctor @ 00424020 size=148
// Constructs a tile layer and initializes its cell flags.
undefined4 * __thiscall TileLayer_ctor(void *this, ushort param_1, undefined2 param_2, undefined2 param_3)
{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  undefined4 *puVar4;
  int iVar5;

  FUN_00423ec0(this, param_1);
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

// ==== UpdateLayer @ 004240c0 size=17
// Refreshes the layer and invokes its update callback.
void __fastcall UpdateLayer(int *param_1)
{
  TickOrRefresh(param_1);
  (**(code **)(*param_1 + 100))();
  return;
}

// ==== SetCellWordFlags @ 00424190 size=46
// Updates packed word flags for one cell.
void __thiscall SetCellWordFlags(void *this, int param_1, uint param_2)
{
  ushort *puVar1;

  puVar1 = (ushort *)((int)this + param_1 * 6 + 0x14);
  *puVar1 = *puVar1 & 0xff00 ^ (ushort)param_2 & 0xf | (ushort)((param_2 & 0xf) << 4);
  return;
}

// ==== RefreshAllCells @ 00424400 size=46
// Refreshes every cell in the layer.
void __fastcall RefreshAllCells(int *param_1)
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

// ==== GetCellRenderInfo @ 00424450 size=518
// Fills render information for a normal cell.
undefined4 __thiscall GetCellRenderInfo(void *this, int param_1, int *param_2)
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

// ==== GetSpecialCellRenderInfo @ 00424660 size=541
// Fills render information for the special/overlay cell.
undefined4 __thiscall GetSpecialCellRenderInfo(void *this, int *param_1)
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

// ==== dtor_TileLayer @ 00424910 size=11
// Resets the tile layer vtable and base vtable during destruction.
void __fastcall dtor_TileLayer(undefined4 *param_1)
{
  *param_1 = &PTR_FUN_00442490;
  SetBaseVTable_442464(param_1);
  return;
}

// ==== MapView_ctor @ 00424920 size=178
// Constructs a map view and initializes its dimensions/state.
int * __thiscall MapView_ctor(void *this, ushort param_1, short param_2, short param_3)
{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;

  local_4 = 0xffffffff;
  puStack_8 = &LAB_00441128;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  TileLayer_ctor(this, param_1, param_2 * 0x30, param_3 * 0x18);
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

// ==== SetViewDimensions @ 004249e0 size=117
// Sets or validates map view dimensions.
bool __thiscall SetViewDimensions(void *this, char *param_1)
{
  bool bVar1;

  if (*param_1 != '\0') {
    bVar1 = FUN_00423f10(this, param_1);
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
```