// ==== FUN_00417220 @ 00417220 size=1154


undefined4 * __thiscall FUN_00417220(void *this,ushort param_1,short param_2,short param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_00441108;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_00424920(this,param_1,param_2,param_3);
  *(undefined ***)this = &PTR_LAB_00442208;
  puVar12 = (undefined4 *)((int)this + 0x128);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  puVar12 = (undefined4 *)((int)this + 0x15c);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  puVar12 = (undefined4 *)((int)this + 400);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  *(undefined4 *)((int)this + 0x1e0) = 0;
  local_4 = 0;
  *(undefined4 *)((int)this + 0x1e4) = 0;
  *(undefined4 *)((int)this + 0x1e8) = 0;
  *(undefined4 *)((int)this + 0x1ec) = 0;
  *(undefined4 *)((int)this + 0x1c4) = 0;
  *(undefined4 *)((int)this + 0x1c8) = 0;
  *(undefined4 *)((int)this + 0x1cc) = 0;
  *(undefined1 *)((int)this + 0x1d0) = 0;
  *(undefined4 *)((int)this + 0x1d1) = 0;
  *(undefined4 *)((int)this + 0x1d5) = 0;
  *(undefined4 *)((int)this + 0x1d9) = 0;
  *(undefined1 *)((int)this + 0x1dd) = 0;
  *(undefined4 *)((int)this + 500) = 0;
  *(undefined4 *)((int)this + 0x220) = 0;
  *(undefined4 *)((int)this + 0x21c) = 0xc;
  *(undefined4 *)((int)this + 0x218) = 0;
  *(undefined4 *)((int)this + 0x224) = 0;
  *(undefined4 *)((int)this + 0x1f8) = 0;
  *(undefined2 *)((int)this + 0x254) = 0;
  *(undefined2 *)((int)this + 0x256) = 0;
  *(undefined2 *)((int)this + 600) = 0;
  *(undefined1 *)((int)this + 0x25a) = 0;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x1fc) = iVar11;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x200) = iVar11;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x204) = iVar11;
  *(undefined4 *)((int)this + 0x228) = 0;
  *(undefined4 *)((int)this + 0x22c) = 0;
  *(undefined4 *)((int)this + 0x230) = 0;
  *(undefined4 *)((int)this + 0x234) = 0;
  *(undefined4 *)((int)this + 0x238) = 0;
  *(undefined4 *)((int)this + 0x23c) = 0;
  *(undefined4 *)((int)this + 0x240) = 0;
  *(undefined4 *)((int)this + 0x244) = 0;
  *(undefined4 *)((int)this + 0x248) = 0;
  *(undefined4 *)((int)this + 0x24c) = 0;
  *(undefined4 *)((int)this + 0x250) = 0;
  *(undefined4 *)((int)this + 0x260) = 0;
  uVar8 = FUN_004378e0(DAT_004495ac,0x10);
  FUN_00424190(this,0,uVar8);
  puVar12 = (undefined4 *)((int)this + 0xa8);
  for (iVar11 = 0x20; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 1000;
    puVar12 = puVar12 + 1;
  }
  iVar11 = *(int *)((int)this + 4);
  iVar10 = *DAT_004495c0;
  iVar9 = *(int *)(iVar10 + 0x644);
  iVar1 = *(int *)(iVar10 + 0x648);
  iVar2 = *(int *)(iVar10 + 0x640);
  iVar3 = *(int *)(iVar10 + 0x658);
  iVar4 = *(int *)(iVar10 + 0x64c);
  iVar5 = *(int *)(iVar10 + 0x650);
  iVar6 = *(int *)(iVar10 + 0x654);
  iVar7 = *(int *)(iVar10 + 0x65c);
  iVar10 = *(int *)(iVar10 + 0x660);
  uVar8 = FUN_004378e0(DAT_004495ac,0xf4241);
  iVar9 = ((uint)*(byte *)(iVar11 + 0x550) * iVar7 + (uint)*(byte *)(iVar11 + 0x54b) * iVar3 +
           (uint)*(byte *)(iVar11 + 0x54c) * iVar6 + (uint)*(byte *)(iVar11 + 0x54d) * iVar5 +
           (uint)*(byte *)(iVar11 + 0x54e) * iVar4 + (uint)*(byte *)(iVar11 + 0x549) * iVar1 +
           (uint)*(byte *)(iVar11 + 0x54f) * iVar9 + (uint)*(byte *)(iVar11 + 0x54a) * iVar2) *
          200000 + uVar8 * iVar10;
  *(int *)((int)this + 0x210) = iVar9;
  iVar11 = *DAT_004495c0;
  iVar10 = *(int *)((int)this + 4);
  *(int *)((int)this + 0x210) =
       iVar9 / (*(int *)(iVar11 + 0x660) + *(int *)(iVar11 + 0x65c) + *(int *)(iVar11 + 0x658) +
                *(int *)(iVar11 + 0x654) + *(int *)(iVar11 + 0x650) + *(int *)(iVar11 + 0x64c) +
                *(int *)(iVar11 + 0x648) + *(int *)(iVar11 + 0x644) + *(int *)(iVar11 + 0x640));
  iVar11 = *DAT_004495c0;
  iVar9 = *(int *)(iVar11 + 0x668);
  iVar1 = *(int *)(iVar11 + 0x66c);
  iVar2 = *(int *)(iVar11 + 0x664);
  iVar3 = *(int *)(iVar11 + 0x67c);
  iVar4 = *(int *)(iVar11 + 0x670);
  iVar5 = *(int *)(iVar11 + 0x674);
  iVar6 = *(int *)(iVar11 + 0x678);
  iVar7 = *(int *)(iVar11 + 0x680);
  iVar11 = *(int *)(iVar11 + 0x684);
  uVar8 = FUN_004378e0(DAT_004495ac,0xf4241);
  iVar10 = ((uint)*(byte *)(iVar10 + 0x550) * iVar7 + (uint)*(byte *)(iVar10 + 0x54b) * iVar3 +
            (uint)*(byte *)(iVar10 + 0x54c) * iVar6 + (uint)*(byte *)(iVar10 + 0x54d) * iVar5 +
            (uint)*(byte *)(iVar10 + 0x54e) * iVar4 + (uint)*(byte *)(iVar10 + 0x549) * iVar1 +
            (uint)*(byte *)(iVar10 + 0x54f) * iVar9 + (uint)*(byte *)(iVar10 + 0x54a) * iVar2) *
           200000 + uVar8 * iVar11;
  *(int *)((int)this + 0x214) = iVar10;
  iVar11 = *DAT_004495c0;
  iVar10 = iVar10 / (*(int *)(iVar11 + 0x684) + *(int *)(iVar11 + 0x680) + *(int *)(iVar11 + 0x67c)
                     + *(int *)(iVar11 + 0x678) + *(int *)(iVar11 + 0x674) +
                     *(int *)(iVar11 + 0x670) + *(int *)(iVar11 + 0x66c) + *(int *)(iVar11 + 0x668)
                    + *(int *)(iVar11 + 0x664));
  *(undefined4 *)((int)this + 0x208) = *(undefined4 *)((int)this + 0x210);
  *(int *)((int)this + 0x214) = iVar10;
  *(int *)((int)this + 0x20c) = iVar10;
  ExceptionList = local_c;
  return (undefined4 *)this;
}


