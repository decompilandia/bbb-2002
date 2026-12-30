```c
// ==== sub_00425540 @ 00425540 size=54
// Marks a tile/object as needing path cleanup and clears its waypoint queue entry.
void __thiscall sub_00425540(void *this, uint param_1)
{
  int iVar1;

  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  if ((**(unsigned char **)(iVar1 + 4) & 2) != 0) {
    *(unsigned char *)(iVar1 + 0x48) = *(unsigned char *)(iVar1 + 0x48) & 0xfd | 4;
    WaypointQueue_Clear(this, param_1);
  }
  return;
}

// ==== sub_00425580 @ 00425580 size=1439
// Main pathing/animation state machine for a slot; returns status code.
unsigned char __thiscall sub_00425580(void *this, uint param_1)
{
  void *pvVar1;
  int *piVar2;
  unsigned char bVar3;
  short sVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int iVar5;
  uint uVar6;
  int iVar7;
  short *psVar8;
  uint uVar9;
  unsigned short uVar10;

  piVar2 = *(int **)(*(int *)((int)DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  uVar10 = (unsigned short)param_1;
  switch (*(unsigned char *)((int)piVar2 + 0x52)) {
  case 0:
    bVar3 = FUN_004239e0(DAT_0044958c, uVar10);
    if (CONCAT31(extraout_var, bVar3) != 0) {
      return 1;
    }
    *(unsigned char *)(piVar2 + 0x12) = *(unsigned char *)(piVar2 + 0x12) | 4;
    uVar6 = sub_00425b40(this, param_1);
    if (uVar6 != 0xfffffffe) {
      if (uVar6 == 0xffffffff) {
        return 2;
      }
      (**(code **)(*piVar2 + 0x88))();
      (**(code **)(*piVar2 + 0x5c))(0, uVar6 * 2);
      *(unsigned char *)((int)piVar2 + 0x52) = 1;
      return 3;
    }
    return 5;
  case 1:
    bVar3 = FUN_004239e0(DAT_0044958c, uVar10);
    if (CONCAT31(extraout_var_00, bVar3) != 0) {
      return 1;
    }
    iVar5 = (**(code **)(*piVar2 + 0x4c))(0);
    iVar7 = (**(code **)(*piVar2 + 0x48))(0);
    if (iVar7 != iVar5) {
      return 3;
    }
    *(unsigned char *)(piVar2 + 0x12) = *(unsigned char *)(piVar2 + 0x12) | 4;
    uVar6 = sub_00425b40(this, param_1);
    if (uVar6 == 0xfffffffe) {
      *(unsigned char *)((int)piVar2 + 0x52) = 0;
      return 5;
    }
    if (uVar6 == 0xffffffff) {
      *(unsigned char *)((int)piVar2 + 0x52) = 0;
      return 2;
    }
    iVar5 = (**(code **)(*piVar2 + 0x48))(0);
    if (iVar5 >> 1 != uVar6) {
      (**(code **)(*piVar2 + 0x5c))(0, uVar6 * 2);
      return 3;
    }
    *(unsigned short *)((int)piVar2 + 0x5a) = *(unsigned short *)((int)piVar2 + 0x56);
    *(short *)(piVar2 + 0x16) = (short)piVar2[0x15];
    FUN_00426d50(param_1, uVar6);
    piVar2[0x10] = *(int *)((int)this + uVar6 * 0x24);
    iVar5 = (**(code **)(*piVar2 + 0x80))();
    pvVar1 = (void *)((int)this +
                     (iVar5 + (*(unsigned char *)(uVar6 * 9 + 0x100 + (int)this) + 5) * 0x10) * 4);
    piVar2[0x11] = (int)pvVar1;
    uVar10 = *(unsigned short *)((int)pvVar1 + 2);
    *(unsigned char *)((int)piVar2 + 0x52) = 2;
    *(unsigned short *)(piVar2 + 0x19) = uVar10 >> 1;
    return 3;
  case 2:
    if ((*(unsigned char *)(piVar2 + 0x12) & 8) == 0) {
      sVar4 = (**(code **)(*DAT_00449598 + 0x24))
                        (*(unsigned char *)(piVar2[1] + 0x4f8), (int)(short)piVar2[0x16],
                         (int)*(short *)((int)piVar2 + 0x5a));
      if (sVar4 == 0) {
        (**(code **)(*piVar2 + 0x3c))(0);
        uVar10 = *(unsigned short *)(piVar2 + 0x19);
        iVar5 = piVar2[0x10];
        *(unsigned char *)((int)piVar2 + 0x52) = 3;
        *(unsigned short *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
        uVar6 = (**(code **)(*piVar2 + 0x48))(0);
        uVar9 = (uint)(uVar10 >> 8);
        if (uVar9 < *(unsigned short *)(piVar2 + 0x19) >> 8) {
          iVar7 = (*(unsigned short *)(piVar2 + 0x19) >> 8) - uVar9;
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
        (**(code **)(*piVar2 + 0x58))(0, uVar6 & 0xf);
        (**(code **)(*piVar2 + 0x5c))(0, uVar6 & 0xf);
        return 3;
      }
      (**(code **)(*piVar2 + 0x38))(0);
      return 3;
    }
    *(unsigned char *)(piVar2 + 0x12) = *(unsigned char *)(piVar2 + 0x12) & 0xf7;
    uVar6 = (**(code **)(*piVar2 + 0x14))();
    if ((uVar6 & 2) == 0) {
      bVar3 = FUN_004239e0(DAT_0044958c, uVar10);
      return CONCAT31(extraout_var_01, bVar3) != 0;
    }
    *(unsigned char *)((int)piVar2 + 0x52) = 0;
    return 3;
  case 3:
    uVar10 = *(unsigned short *)(piVar2 + 0x19);
    iVar5 = piVar2[0x10];
    *(unsigned short *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
    uVar6 = (**(code **)(*piVar2 + 0x48))(0);
    uVar9 = (uint)(uVar10 >> 8);
    if (uVar9 < *(unsigned short *)(piVar2 + 0x19) >> 8) {
      iVar7 = (*(unsigned short *)(piVar2 + 0x19) >> 8) - uVar9;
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
    (**(code **)(*piVar2 + 0x58))(0, uVar6 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0, uVar6 & 0xf);
    if (*(unsigned short *)(piVar2[0x11] + 2) <= *(unsigned short *)(piVar2 + 0x19)) {
      *(unsigned char *)((int)piVar2 + 0x52) = 4;
      return 3;
    }
    break;
  case 4:
    FUN_00426e00(param_1);
    uVar6 = (**(code **)(*piVar2 + 0x14))();
    if ((uVar6 & 2) == 0) {
      iVar5 = (**(code **)(*piVar2 + 0x48))(0);
      *(short *)(piVar2 + 0x15) = (short)piVar2[0x16];
      *(unsigned char *)(piVar2 + 0x12) = *(unsigned char *)(piVar2 + 0x12) | 8;
      *(unsigned short *)((int)piVar2 + 0x56) = *(unsigned short *)((int)piVar2 + 0x5a);
      piVar2[0x10] = *(int *)((int)this + (iVar5 >> 1) * 0x24);
      iVar7 = (**(code **)(*piVar2 + 0x80))();
      bVar3 = *(unsigned char *)((iVar5 >> 1) * 9 + 0x100 + (int)this);
      *(unsigned char *)((int)piVar2 + 0x52) = 5;
      piVar2[0x11] = (int)((int)this + (iVar7 + (bVar3 + 5) * 0x10) * 4);
    } else {
      uVar6 = sub_00425b40(this, param_1);
      if ((uVar6 != 0xffffffff) && (uVar6 != 0xfffffffe)) {
        iVar5 = (**(code **)(*piVar2 + 0x48))(0);
        iVar5 = *(int *)((int)this + (uVar6 + (iVar5 >> 1) * 8) * 4);
        piVar2[0x10] = iVar5;
        if (iVar5 != 0) {
          FUN_00426d50(param_1, uVar6);
          iVar5 = (**(code **)(*piVar2 + 0x48))(0);
          bVar3 = *(unsigned char *)(uVar6 + 0x100 + (iVar5 >> 1) * 8 + (int)this);
          iVar5 = (**(code **)(*piVar2 + 0x80))();
          *(unsigned char *)((int)piVar2 + 0x52) = 5;
          piVar2[0x11] = (int)((int)this + ((bVar3 + 5) * 0x10 + iVar5) * 4);
          goto LAB_004259fd;
        }
      }
      iVar5 = (**(code **)(*piVar2 + 0x48))(0);
      *(unsigned short *)((int)piVar2 + 0x56) = *(unsigned short *)((int)piVar2 + 0x5a);
      *(short *)(piVar2 + 0x15) = (short)piVar2[0x16];
      piVar2[0x10] = *(int *)((int)this + (iVar5 >> 1) * 0x24);
      iVar7 = (**(code **)(*piVar2 + 0x80))();
      bVar3 = *(unsigned char *)((int)this + (iVar5 >> 1) * 9 + 0x100);
      *(unsigned char *)((int)piVar2 + 0x52) = 6;
      piVar2[0x11] = (int)((int)this + (iVar7 + (bVar3 + 5) * 0x10) * 4);
    }
LAB_004259fd:
    psVar8 = (short *)piVar2[0x10];
    *(unsigned short *)(piVar2 + 0x19) = *(unsigned short *)piVar2[0x11];
    uVar9 = (**(code **)(*piVar2 + 0x48))(0);
    for (uVar6 = (uint)(*(unsigned short *)(piVar2 + 0x19) >> 8); uVar6 != 0; uVar6 = uVar6 - 1) {
      *(short *)(piVar2 + 0xe) = (short)piVar2[0xe] + ((short)(*psVar8 << 10) >> 10);
      *(short *)((int)piVar2 + 0x3a) =
           *(short *)((int)piVar2 + 0x3a) + ((short)(*psVar8 << 4) >> 10);
      uVar9 = uVar9 + ((int)*psVar8 >> 0xc);
      psVar8 = psVar8 + 1;
    }
    (**(code **)(*piVar2 + 0x58))(0, uVar9 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0, uVar9 & 0xf);
    return 4;
  case 5:
  case 6:
    uVar10 = *(unsigned short *)(piVar2 + 0x19);
    iVar5 = piVar2[0x10];
    *(unsigned short *)(piVar2 + 0x19) = *(short *)piVar2[0x11] + uVar10;
    uVar6 = (**(code **)(*piVar2 + 0x48))(0);
    uVar9 = (uint)(uVar10 >> 8);
    if (uVar9 < *(unsigned short *)(piVar2 + 0x19) >> 8) {
      iVar7 = (*(unsigned short *)(piVar2 + 0x19) >> 8) - uVar9;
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
    (**(code **)(*piVar2 + 0x58))(0, uVar6 & 0xf);
    (**(code **)(*piVar2 + 0x5c))(0, uVar6 & 0xf);
    if (*(unsigned short *)(piVar2[0x11] + 2) >> 1 <= *(unsigned short *)(piVar2 + 0x19)) {
      *(unsigned char *)((int)piVar2 + 0x52) = (*(char *)((int)piVar2 + 0x52) != '\x05') - 1U & 2;
    }
  }
  return 3;
}

// ==== sub_00425b40 @ 00425b40 size=425
// Selects/advances a walkable path target for a slot; returns path index or sentinel.
uint __thiscall sub_00425b40(void *this, uint param_1)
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
  WaypointQueue_GetFrontCoords(this, param_1, (uint *)&local_4, &param_1);
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
    WaypointQueue_PopFront(this, uVar3, (uint *)&local_4, &param_1);
  }
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x5c)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5e))) {
    bVar2 = true;
  } else {
    bVar2 = false;
  }
  Move_FindNearestWalkableTile(uVar3, (int *)&local_4, (int *)&param_1);
  if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
     (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
    if ((bVar2) && (*(short *)(iVar1 + 0xe) == 0)) {
      *(unsigned short *)(iVar1 + 0x5c) = (unsigned short)(unsigned char)local_4;
      *(unsigned short *)(iVar1 + 0x5e) = (unsigned short)(unsigned char)param_1;
    }
    return 0xffffffff;
  }
  uVar4 = sub_00425cf0(this, uVar3, (int)local_4, param_1);
  if (uVar4 == 0xffffffff) {
    if ((0x800 < *(int *)((int)this + 0x306f0)) && (*(char *)(iVar1 + 0x52) == '\0')) {
      return 0xfffffffe;
    }
    iVar5 = sub_00425ec0(uVar3, local_4, param_1);
    if (*(int *)((int)this + 0x306e0) == 0) {
      return 0xffffffff;
    }
    if (iVar5 == 0) {
      local_4 = (void *)(int)*(short *)(iVar1 + 0x5c);
      param_1 = (uint)*(short *)(iVar1 + 0x5e);
      sub_004262c0(this, (int *)&local_4, (int *)&param_1, (int)*(short *)(iVar1 + 0x58),
                   (int)*(short *)(iVar1 + 0x5a));
      if ((local_4 == (void *)(int)*(short *)(iVar1 + 0x58)) &&
         (param_1 == (int)*(short *)(iVar1 + 0x5a))) {
        return 0xffffffff;
      }
      WaypointQueue_Clear(this, uVar3);
      WaypointQueue_Push(this, uVar3, (char)local_4, (char)param_1);
    }
    *(unsigned char *)(iVar1 + 0x48) = *(unsigned char *)(iVar1 + 0x48) | 4;
    uVar4 = Move_TraceLowestCostPath(this, uVar3, (int)local_4, param_1);
  }
  return uVar4;
}

// ==== sub_00425cf0 @ 00425cf0 size=462
// Bresenham-style tile traversal/path cost helper; returns direction or -1.
uint __thiscall sub_00425cf0(void *this, uint param_1, int param_2, int param_3)
{
  unsigned char bVar1;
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
  if ((*(unsigned char *)(iVar3 + 0x48) & 4) != 0) {
    iVar10 = 0;
    *(unsigned char *)(iVar3 + 0x48) = *(unsigned char *)(iVar3 + 0x48) & 0xfb;
    iVar4 = param_2 - *(short *)(iVar3 + 0x58);
    if (iVar4 < 1) {
      iVar4 = -iVar4;
    } else {
      iVar10 = 4;
    }
    iVar5 = param_3