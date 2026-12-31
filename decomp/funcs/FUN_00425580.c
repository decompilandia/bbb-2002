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


