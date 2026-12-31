// ==== FUN_00401770 @ 00401770 size=1044


undefined4 __thiscall FUN_00401770(void *this,uint param_1)

{
  void *this_00;
  short sVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  byte *pbVar9;
  int local_14;
  byte local_10;
  undefined4 local_f;
  byte local_8;
  undefined1 local_7;
  undefined1 uStack_6;
  
  uVar8 = param_1 & 0xffff;
  iVar4 = *(int *)((int)this + uVar8 * 4 + 0x34);
  this_00 = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + uVar8 * 4);
  if (iVar4 == 2) {
    iVar4 = *(int *)(*DAT_004495c0 + 0xe18);
    uVar2 = FUN_004378e0(DAT_004495ac,1000);
    if ((int)uVar2 < iVar4) {
      if ((*(short *)((int)this + uVar8 * 2 + 0x68) == 0) ||
         (iVar4 = *(int *)(*DAT_004495c0 + 0xe1c), uVar2 = FUN_004378e0(DAT_004495ac,1000),
         (int)uVar2 < iVar4)) {
        *(undefined2 *)((int)this + uVar8 * 2 + 0x68) = 0;
        local_14 = 0;
        uVar2 = 1;
        piVar5 = (int *)((int)this_00 + 300);
        do {
          if (((((&DAT_004491cc)[uVar2] != '\0') && (uVar2 != uVar8)) && (*piVar5 < 800000)) &&
             (uVar2 != (DAT_004491dc & 0xffff))) {
            if ((ushort)param_1 < 7) {
              if (6 < (int)uVar2) {
LAB_004018e7:
                uVar3 = 1;
                piVar7 = (int *)(*(int *)(*(int *)((int)DAT_0044958c + 0x40) +
                                          (-0x128 - (int)this_00) + (int)piVar5) + 300);
                do {
                  if ((((&DAT_004491cc)[uVar3] != '\0') && (uVar3 != uVar2)) && (799999 < *piVar7))
                  {
                    if (((int)uVar3 < 0xd) && (local_14 < *piVar5)) {
                      *(short *)((int)this + uVar8 * 2 + 0x68) = (short)uVar2;
                      local_14 = *piVar5;
                    }
                    break;
                  }
                  uVar3 = uVar3 + 1;
                  piVar7 = piVar7 + 1;
                } while ((int)uVar3 < 0xd);
              }
            }
            else if ((int)uVar2 < 7) goto LAB_004018e7;
          }
          uVar2 = uVar2 + 1;
          piVar5 = piVar5 + 1;
        } while ((int)uVar2 < 0xd);
      }
      else {
        *(undefined2 *)((int)this + uVar8 * 2 + 0x68) = 0;
      }
    }
  }
  else if ((iVar4 == 6) &&
          (iVar4 = *(int *)(*DAT_004495c0 + 0xe20), uVar2 = FUN_004378e0(DAT_004495ac,1000),
          (int)uVar2 < iVar4)) {
    iVar4 = *(int *)(*DAT_004495c0 + 0xe24);
    uVar2 = FUN_004378e0(DAT_004495ac,1000);
    if ((int)uVar2 < iVar4) {
      uVar2 = FUN_004378e0(DAT_004495ac,0xc);
      iVar4 = 1;
      do {
        iVar6 = iVar4 + uVar2;
        iVar4 = iVar4 + 1;
        *(short *)((int)this + uVar8 * 2 + 0x68) = (short)(iVar6 % 0xc) + 1;
      } while (iVar4 < 0xd);
    }
    else {
      *(undefined2 *)((int)this + uVar8 * 2 + 0x68) = 0;
    }
  }
  iVar4 = FUN_00402620(param_1);
  if (iVar4 < 5) {
    iVar4 = *(int *)(*DAT_004495c0 + 0xe30);
  }
  else {
    iVar4 = *(int *)(*DAT_004495c0 + 0xe2c);
  }
  uVar2 = FUN_004378e0(DAT_004495ac,1000);
  if ((int)uVar2 < iVar4) {
    local_8 = 10;
    do {
      uVar2 = FUN_004378e0(DAT_004495ac,DAT_00449598[0x8005]);
      local_7 = (undefined1)uVar2;
      uVar2 = FUN_004378e0(DAT_004495ac,DAT_00449598[0x8006]);
      uStack_6 = (undefined1)uVar2;
      iVar4 = (**(code **)(*DAT_00449598 + 4))(0,local_7,uVar2 & 0xff);
    } while (iVar4 == 0);
    FUN_004238a0(DAT_0044958c,(ushort)param_1,&local_8,3);
    uVar2 = FUN_004378e0(DAT_004495ac,10);
    *(uint *)((int)this + uVar8 * 4) = uVar2 + 10;
    return 1;
  }
  iVar4 = *(int *)(*DAT_004495c0 + 0xe34);
  uVar2 = FUN_004378e0(DAT_004495ac,1000);
  if ((int)uVar2 < iVar4) {
    iVar4 = *(int *)(*DAT_004495c0 + 0xe38);
    uVar2 = FUN_004378e0(DAT_004495ac,1000);
    if (((int)uVar2 < iVar4) || ((ushort)param_1 == DAT_004491da)) {
      sVar1 = 0;
      local_10 = 0x11;
      local_f = (uint)local_f._2_2_ << 0x10;
      iVar4 = 0;
      uVar2 = 1;
      piVar5 = (int *)((int)this_00 + 300);
      do {
        if (((((&DAT_004491cc)[uVar2] != '\0') && (uVar2 != uVar8)) && (*piVar5 < 800000)) &&
           (uVar2 != (DAT_004491dc & 0xffff))) {
          if ((ushort)param_1 < 7) {
            if (6 < (int)uVar2) {
LAB_00401add:
              if (iVar4 < *piVar5) {
                sVar1 = (short)uVar2;
                local_f = CONCAT22(local_f._2_2_,sVar1);
                iVar4 = *piVar5;
              }
            }
          }
          else if ((int)uVar2 < 7) goto LAB_00401add;
        }
        uVar2 = uVar2 + 1;
        piVar5 = piVar5 + 1;
      } while ((int)uVar2 < 0xd);
      if (sVar1 == 0) {
        return 0;
      }
    }
    else {
      local_10 = 0x21;
      local_f = CONCAT22(local_f._2_2_,0x33);
    }
    iVar4 = FUN_004202a0(this_00,(ushort)local_f,&DAT_004481e0);
    iVar6 = 0;
    if (0 < iVar4) {
      pbVar9 = &DAT_004481e0;
      do {
        if (*pbVar9 == local_10) break;
        iVar6 = iVar6 + 1;
        pbVar9 = pbVar9 + 2;
      } while (iVar6 < iVar4);
    }
    if (iVar6 != iVar4) {
      iVar4 = FUN_004027b0(this,param_1,(int)(&DAT_004481e0 + iVar6 * 2));
      if (iVar4 == 0) {
        return 1;
      }
      FUN_004238a0(DAT_0044958c,(ushort)param_1,&local_10,3);
      return 1;
    }
  }
  return 0;
}


