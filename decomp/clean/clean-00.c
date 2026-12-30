/* clean-00: IA de combate herdada do Outlive - limpeza Beam retornou vazio 3x, mantido Ghidra cru */
// ==== FUN_00401000 @ 00401000 size=44

undefined4 * __fastcall FUN_00401000(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xd;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x1a;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x21] = 0;
  return param_1;
}


// ==== FUN_00401030 @ 00401030 size=127

undefined4 __fastcall FUN_00401030(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  int local_18 [6];
  
  FUN_004031e0(param_1);
  piVar3 = param_1 + 0xe;
  piVar4 = local_18;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  uVar5 = 1;
  do {
    if (uVar5 == (DAT_004491dc & 0xffff)) {
      *piVar3 = 0;
    }
    else {
      do {
        uVar1 = FUN_004378e0(DAT_004495ac,6);
      } while (2 < local_18[uVar1]);
      local_18[uVar1] = local_18[uVar1] + 1;
      *piVar3 = uVar1 + 1;
      uVar1 = FUN_004378e0(DAT_004495ac,5);
      piVar3[-0xd] = uVar1;
    }
    uVar5 = uVar5 + 1;
    piVar3 = piVar3 + 1;
  } while ((int)uVar5 < 0xd);
  return 1;
}


// ==== FUN_004010b0 @ 004010b0 size=262

void __thiscall FUN_004010b0(void *this,int param_1)

{
  uint uVar1;
  ushort uVar2;
  int *piVar3;
  uint uVar4;
  ushort *puVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  
  piVar3 = (int *)((int)this + 0x38);
  *(undefined4 *)((int)this + 0x84) = 0;
  uVar6 = 1;
  puVar5 = (ushort *)((int)this + 0x6a);
  do {
    if (((uVar6 != (DAT_004491dc & 0xffff)) && ((&DAT_004491cc)[uVar6] != '\0')) &&
       (iVar8 = *piVar3, iVar8 != 0)) {
      if (param_1 == 10) {
        if (iVar8 == 5) {
          iVar8 = 0xf4241;
          uVar4 = 0;
          uVar1 = 1;
          piVar7 = (int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (-0x34 - (int)this) +
                                   (int)piVar3) + 300);
          do {
            if ((uVar1 != uVar6) && (*piVar7 < iVar8)) {
              uVar4 = uVar1;
              iVar8 = *piVar7;
            }
            uVar1 = uVar1 + 1;
            piVar7 = piVar7 + 1;
          } while ((int)uVar1 < 0xd);
          if (((DAT_004491dc._2_2_ != uVar6) && (uVar2 = (ushort)uVar4, DAT_004491dc._2_2_ != uVar2)
              ) && (DAT_004491da != uVar2)) {
            *puVar5 = uVar2;
          }
        }
      }
      else if (param_1 == 0xe) {
        if (iVar8 == 5) {
          *puVar5 = 0;
        }
        else if (*puVar5 == DAT_004491e2) {
          *puVar5 = 0;
        }
      }
    }
    uVar6 = uVar6 + 1;
    puVar5 = puVar5 + 1;
    piVar3 = piVar3 + 1;
  } while ((int)uVar6 < 0xd);
  return;
}


// ==== FUN_004011c0 @ 004011c0 size=53

void __thiscall FUN_004011c0(void *this,ushort param_1,ushort param_2)

{
  if (*(int *)((int)this + (uint)param_1 * 4 + 0x34) == 2) {
    *(ushort *)((int)this + (uint)param_1 * 2 + 0x68) = param_2;
  }
  if (*(int *)((int)this + (uint)param_2 * 4 + 0x34) == 2) {
    *(ushort *)((int)this + (uint)param_2 * 2 + 0x68) = param_1;
  }
  return;
}


// ==== FUN_00401200 @ 00401200 size=458

uint __fastcall FUN_00401200(void *param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  byte bStack_8;
  undefined1 uStack_7;
  undefined1 uStack_6;
  
  if (0 < *(int *)((int)param_1 + 0x84)) {
    *(int *)((int)param_1 + 0x84) = *(int *)((int)param_1 + 0x84) + -1;
  }
  uVar2 = FUN_004378e0(DAT_004495ac,0xc);
  iVar6 = 1;
  do {
    uVar3 = (int)(uVar2 + iVar6) / 0xc;
    iVar5 = (int)(uVar2 + iVar6) % 0xc;
    uVar7 = iVar5 + 1;
    if (((uVar7 != (DAT_004491dc & 0xffff)) &&
        (uVar3 = CONCAT31((int3)(uVar3 >> 8),(&DAT_004491cd)[iVar5]), (&DAT_004491cd)[iVar5] != '\0'
        )) && (uVar3 = *(uint *)((int)param_1 + uVar7 * 4 + 0x34), uVar3 != 0)) {
      iVar5 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + uVar7 * 4);
      sVar1 = *(short *)(iVar5 + 0xe);
      uVar3 = CONCAT22((short)((uint)DAT_0044958c >> 0x10),sVar1);
      if ((sVar1 == 0x35) || (sVar1 == 0x25)) {
        uVar3 = FUN_004013d0(uVar7);
      }
      if (*(short *)(iVar5 + 0xe) == 0) {
        iVar4 = (**(code **)(*DAT_00449598 + 0x38))
                          ((int)*(short *)(iVar5 + 0x5c),(int)*(short *)(iVar5 + 0x5e));
        if ((iVar4 == 0) || ((*(byte *)(iVar5 + 0x48) & 1) != 0)) {
          iVar5 = *(int *)((int)param_1 + uVar7 * 4);
          if (iVar5 < 1) {
            uVar3 = FUN_00401430(uVar7);
            if (uVar3 == 0) {
              uVar3 = FUN_00401570(param_1,uVar7);
              if (uVar3 == 0) {
                uVar3 = FUN_00401680(param_1,uVar7);
                if (uVar3 == 0) {
                  uVar3 = FUN_00401770(param_1,uVar7);
                  if (uVar3 == 0) {
                    uVar3 = FUN_00401b90(param_1,uVar7);
                    if (uVar3 == 0) {
                      uVar3 = FUN_004026a0((ushort)uVar7);
                      if (uVar3 == 0) {
                        uVar3 = FUN_004027a0();
                        if (uVar3 == 0) {
                          uVar3 = FUN_004378e0(DAT_004495ac,10);
                          goto LAB_004013b5;
                        }
                      }
                    }
                  }
                }
              }
            }
            goto LAB_004013b8;
          }
          uVar3 = iVar5 - 1;
        }
        else {
          bStack_8 = 10;
          do {
            uVar3 = FUN_004378e0(DAT_004495ac,DAT_00449598[0x8005]);
            uStack_7 = (undefined1)uVar3;
            uVar3 = FUN_004378e0(DAT_004495ac,DAT_00449598[0x8006]);
            uStack_6 = (undefined1)uVar3;
            iVar5 = (**(code **)(*DAT_00449598 + 4))(0,uStack_7,uVar3 & 0xff);
          } while (iVar5 == 0);
          FUN_004238a0(DAT_0044958c,(ushort)uVar7,&bStack_8,3);
          uVar3 = FUN_004378e0(DAT_004495ac,10);
          uVar3 = uVar3 + 10;
        }
LAB_004013b5:
        *(uint *)((int)param_1 + uVar7 * 4) = uVar3;
      }
    }
LAB_004013b8:
    iVar6 = iVar6 + 1;
    if (0xc < iVar6) {
      return uVar3;
    }
  } while( true );
}


// ==== FUN_004013d0 @ 004013d0 size=96

void FUN_004013d0(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1;
  iVar1 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  if (((900000 < *(int *)(iVar1 + 0x1fc)) && (*(short *)(iVar1 + 0xe) == 0x35)) ||
     ((500000 < *(int *)(iVar1 + 0x1fc) && (*(short *)(iVar1 + 0xe) == 0x25)))) {
    param_1 = (uint)CONCAT12(param_1._3_1_,
                             CONCAT11(*(undefined1 *)(iVar1 + 0x56),*(undefined1 *)(iVar1 + 0x54)))
              << 8;
    FUN_004238a0(DAT_0044958c,(ushort)uVar2,(byte *)&param_1,3);
  }
  return;
}


// ==== FUN_00401430 @ 00401430 size=311

undefined4 FUN_00401430(uint param_1)

{
  void *this;
  uint uVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  uint uVar5;
  byte *pbVar6;
  uint uVar7;
  byte local_c;
  ushort local_b;
  void *local_8;
  uint local_4;
  
  uVar5 = param_1 & 0xffff;
  this = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + uVar5 * 4);
  local_4 = uVar5;
  uVar1 = FUN_004378e0(DAT_004495ac,0xc);
  iVar2 = 1;
  while( true ) {
    iVar3 = (int)(iVar2 + uVar1) % 0xc;
    uVar7 = iVar3 + 1;
    if ((((&DAT_004491cd)[iVar3] != '\0') && (uVar7 != uVar5)) &&
       (*(char *)(iVar3 + 0x1c5 + (int)this) != '\0')) break;
    iVar2 = iVar2 + 1;
    if (0xc < iVar2) {
      return 0;
    }
  }
  if ((*(int *)((int)this + 500) == 0) || (*(int *)((int)this + uVar7 * 4 + 0x128) < 800000)) {
    bVar4 = 0x17;
  }
  else {
    uVar1 = FUN_004378e0(DAT_004495ac,100);
    bVar4 = (-(uVar1 < 0x32) & 2U) + 0x15;
  }
  iVar2 = FUN_004202a0(this,(ushort)uVar7,&DAT_00448218);
  iVar3 = 0;
  if (0 < iVar2) {
    pbVar6 = &DAT_00448218;
    do {
      if (*pbVar6 == bVar4) break;
      iVar3 = iVar3 + 1;
      pbVar6 = pbVar6 + 2;
    } while (iVar3 < iVar2);
  }
  if (iVar3 == iVar2) {
    return 0;
  }
  iVar2 = FUN_004027b0(local_8,param_1,(int)(&DAT_00448218 + iVar3 * 2));
  if (iVar2 != 0) {
    local_c = bVar4;
    local_b = (ushort)uVar7;
    FUN_004238a0(DAT_0044958c,(ushort)param_1,&local_c,3);
    *(undefined4 *)((int)local_8 + local_4 * 4) = 0;
    return 1;
  }
  return 1;
}


// ==== FUN_00401570 @ 00401570 size=262

undefined4 __thiscall FUN_00401570(void *this,uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  iVar5 = -1;
  iVar2 = *(int *)(iVar1 + 4);
  iVar3 = *(int *)(iVar1 + 0x20c);
  iVar4 = 0xf4241;
  if ((iVar3 < (int)((*(byte *)(iVar2 + 0x549) + 1) * 100000)) && (iVar3 < 0xf4241)) {
    iVar5 = 0;
    iVar4 = iVar3;
  }
  iVar3 = *(int *)(iVar1 + 0x208);
  if ((iVar3 < (int)((*(byte *)(iVar2 + 0x54a) + 1) * 100000)) && (iVar3 < iVar4)) {
    iVar5 = 1;
    iVar4 = iVar3;
  }
  iVar3 = *(int *)(iVar1 + 0x1fc);
  if ((iVar3 < 200000) && (iVar3 < iVar4)) {
    iVar5 = 2;
    iVar4 = iVar3;
  }
  iVar3 = *(int *)(iVar1 + 0x200);
  if ((iVar3 < 200000) && (iVar3 < iVar4)) {
    iVar5 = 3;
    iVar4 = iVar3;
  }
  if ((*(int *)(iVar1 + 0x204) < (int)((*(byte *)(iVar2 + 0x54f) + 1) * 100000)) &&
     (*(int *)(iVar1 + 0x204) < iVar4)) {
    iVar5 = 4;
  }
  else if (iVar5 == -1) {
    return 0;
  }
  FUN_00402880(this,param_1,iVar5);
  return 1;
}


// ==== FUN_00401680 @ 00401680 size=240

undefined4 __thiscall FUN_00401680(void *this,uint param_1)

{
  void *this_00;
  uint uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  undefined4 local_4;
  
  iVar5 = (param_1 & 0xffff) * 4;
  this_00 = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + iVar5);
  if (0 < *(int *)((int)this_00 + 0x1f0)) {
    iVar2 = *(int *)(*DAT_004495c0 + 0xe10);
    local_4 = this;
    uVar1 = FUN_004378e0(DAT_004495ac,1000);
    if ((int)uVar1 < iVar2) {
      iVar2 = FUN_004202a0(this_00,*(ushort *)((int)this_00 + 0x6a),&DAT_00448288);
      iVar3 = 0;
      if (0 < iVar2) {
        pcVar4 = &DAT_00448288;
        do {
          if (*pcVar4 == '\x14') break;
          iVar3 = iVar3 + 1;
          pcVar4 = pcVar4 + 2;
        } while (iVar3 < iVar2);
      }
      if (iVar3 != iVar2) {
        iVar2 = FUN_004027b0(this,param_1,(int)(&DAT_00448288 + iVar3 * 2));
        if (iVar2 == 0) {
          return 1;
        }
        local_4._0_3_ = CONCAT21(*(undefined2 *)((int)this_00 + 0x6a),0x14);
        FUN_004238a0(DAT_0044958c,(ushort)param_1,(byte *)&local_4,3);
        uVar1 = FUN_004378e0(DAT_004495ac,5);
        *(uint *)(iVar5 + (int)this) = uVar1 + 5;
        return 1;
      }
    }
  }
  return 0;
}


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


// ==== FUN_00401b90 @ 00401b90 size=2671

undefined4 __thiscall FUN_00401b90(void *this,uint param_1)

{
  byte bVar1;
  short sVar2;
  void *this_00;
  ushort uVar3;
  uint uVar4;
  undefined2 *puVar5;
  ushort *puVar6;
  int *extraout_ECX;
  int *piVar7;
  int *piVar8;
  void *this_01;
  ushort *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  byte *pbVar13;
  byte local_34;
  undefined2 local_33;
  int local_30;
  int *local_2c;
  uint local_28;
  ushort *local_24;
  uint local_20;
  void *local_1c;
  void *local_18;
  int *local_14;
  int local_10;
  int local_c;
  byte local_8;
  undefined2 local_7;
  undefined2 local_5;
  
  iVar11 = *(int *)(*DAT_004495c0 + 0xe14);
  local_1c = this;
  uVar4 = FUN_004378e0(DAT_004495ac,1000);
  if ((int)uVar4 < iVar11) {
    iVar11 = 0;
    local_28 = param_1 & 0xffff;
    local_30 = 0;
    this_01 = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + local_28 * 4);
    local_20 = 0;
    switch(*(undefined4 *)((int)this + local_28 * 4 + 0x34)) {
    case 1:
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      puVar5 = &DAT_00448200;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if (*local_14 < 750000) {
            local_30 = iVar11 + 1;
            puVar5 = puVar5 + 1;
            if (0 < iVar11) {
              puVar6 = &DAT_004481fe + iVar11;
              do {
                if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) <= *local_14) break;
                puVar6[1] = *puVar6;
                iVar11 = iVar11 + -1;
                puVar6 = puVar6 + -1;
              } while (0 < iVar11);
            }
            (&DAT_00448200)[iVar11] = (short)uVar4;
            iVar11 = local_30;
          }
          if ((799999 < *local_14) && (*local_14 < 900000)) {
            iVar11 = iVar11 + 1;
            *puVar5 = (short)uVar4;
            puVar5 = puVar5 + 1;
            local_30 = iVar11;
            local_20 = uVar4;
          }
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 2:
      piVar7 = (int *)((int)this_01 + 300);
      local_2c = (int *)0x1;
      do {
        if (((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) {
          if ((ushort)param_1 < 7) {
            if (6 < (int)local_2c) {
LAB_00401d01:
              iVar10 = iVar11;
              if (*piVar7 < 750000) {
                iVar10 = iVar11 + 1;
                if (0 < iVar11) {
                  puVar6 = &DAT_004481fe + iVar11;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar11 = iVar11 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar11);
                }
                (&DAT_00448200)[iVar11] = (short)local_2c;
                local_30 = iVar10;
              }
              iVar11 = iVar10;
              if ((799999 < *piVar7) && (*piVar7 < 900000)) {
                iVar11 = iVar10 + 1;
                if (0 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)local_2c;
                local_30 = iVar11;
                local_20 = (uint)local_2c;
              }
            }
          }
          else if ((int)local_2c < 7) goto LAB_00401d01;
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
      } while ((int)local_2c < 0xd);
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if ((int)uVar4 < 7) {
LAB_00401df3:
              if (*local_14 < 400000) {
                local_30 = iVar10 + 1;
                if (iVar11 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*local_14 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (iVar11 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)uVar4;
                iVar10 = local_30;
              }
            }
          }
          else if (6 < (int)uVar4) goto LAB_00401df3;
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 3:
      local_2c = (int *)0x1;
      piVar7 = (int *)((int)this_01 + 300);
      iVar11 = 0;
      do {
        iVar10 = iVar11;
        if (((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) {
          iVar10 = iVar11 + 1;
          if (0 < iVar11) {
            puVar6 = &DAT_004482a6 + iVar11;
            do {
              if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
              puVar6[1] = *puVar6;
              iVar11 = iVar11 + -1;
              puVar6 = puVar6 + -1;
            } while (0 < iVar11);
          }
          (&DAT_004482a8)[iVar11] = (short)local_2c;
          if (799999 < *piVar7) {
            local_20 = (uint)local_2c;
          }
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
        iVar11 = iVar10;
      } while ((int)local_2c < 0xd);
      iVar11 = iVar10 / 3;
      iVar12 = 0;
      if (0 < iVar11) {
        puVar9 = &DAT_00448200;
        puVar6 = &DAT_004482a8;
        local_10 = iVar11;
        do {
          if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) < 750000) {
            *puVar9 = *puVar6;
            local_30 = local_30 + 1;
            puVar9 = puVar9 + 1;
          }
          puVar6 = puVar6 + 1;
          local_10 = local_10 + -1;
          iVar12 = iVar11;
        } while (local_10 != 0);
      }
      if (iVar12 < iVar10) {
        puVar6 = &DAT_004482a8 + iVar12;
        iVar10 = iVar10 - iVar12;
        puVar9 = &DAT_00448200 + local_30;
        do {
          if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) < 400000) {
            *puVar9 = *puVar6;
            local_30 = local_30 + 1;
            puVar9 = puVar9 + 1;
          }
          puVar6 = puVar6 + 1;
          iVar10 = iVar10 + -1;
        } while (iVar10 != 0);
      }
      if (((ushort)local_20 != 0) &&
         (*(int *)((int)this_01 + (local_20 & 0xffff) * 4 + 0x128) < 900000)) {
        (&DAT_00448200)[local_30] = (ushort)local_20;
        local_30 = local_30 + 1;
      }
      break;
    case 4:
      piVar7 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if ((int)uVar4 < 7) {
LAB_00401ff9:
              if (*piVar7 < 750000) {
                local_30 = iVar11 + 1;
                if (0 < iVar11) {
                  puVar6 = &DAT_004481fe + iVar11;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar11 = iVar11 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar11);
                }
                (&DAT_00448200)[iVar11] = (short)uVar4;
                iVar11 = local_30;
              }
            }
          }
          else if (6 < (int)uVar4) goto LAB_00401ff9;
        }
        uVar4 = uVar4 + 1;
        piVar7 = piVar7 + 1;
      } while ((int)uVar4 < 0xd);
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if (6 < (int)uVar4) {
LAB_00402095:
              if (*local_14 < 400000) {
                local_30 = iVar10 + 1;
                if (iVar11 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*local_14 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (iVar11 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)uVar4;
                iVar10 = local_30;
              }
            }
          }
          else if ((int)uVar4 < 7) goto LAB_00402095;
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 5:
      if (((DAT_004491da != 0) && (DAT_004491da != (ushort)param_1)) &&
         ((DAT_004491dc._2_2_ == 0 &&
          ((DAT_004491e2 == 0 && (*(int *)((int)this_01 + (uint)DAT_004491da * 4 + 0x128) < 750000))
          )))) {
        iVar11 = 1;
        DAT_00448200 = DAT_004491da;
        local_30 = 1;
      }
      local_2c = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      uVar3 = DAT_004491da;
      do {
        iVar12 = iVar10;
        if (((((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) && (uVar4 != uVar3)) &&
           ((uVar4 != *(ushort *)((int)this + local_28 * 2 + 0x68) && (*local_2c < 750000)))) {
          iVar12 = iVar10 + 1;
          if (iVar11 < iVar10) {
            puVar6 = &DAT_004481fe + iVar10;
            do {
              uVar3 = DAT_004491da;
              if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) <= *local_2c) break;
              puVar6[1] = *puVar6;
              iVar10 = iVar10 + -1;
              puVar6 = puVar6 + -1;
              uVar3 = DAT_004491da;
            } while (iVar11 < iVar10);
          }
          (&DAT_00448200)[iVar10] = (short)uVar4;
          this = local_1c;
          local_30 = iVar12;
        }
        uVar4 = uVar4 + 1;
        local_2c = local_2c + 1;
        iVar10 = iVar12;
      } while ((int)uVar4 < 0xd);
      break;
    case 6:
      uVar3 = *(ushort *)((int)this + local_28 * 2 + 0x68);
      if (((uVar3 != 0) && (100000 < *(int *)((int)this_01 + (uint)uVar3 * 4 + 0x128))) &&
         (*(int *)((int)this_01 + 0xd8) == 1000)) {
        iVar11 = 1;
        local_30 = 1;
        DAT_00448200 = uVar3;
      }
      local_2c = (int *)0x1;
      piVar7 = (int *)((int)this_01 + 300);
      iVar10 = iVar11;
      do {
        iVar12 = iVar10;
        if ((((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) &&
           ((local_2c != (int *)(uint)*(ushort *)((int)this + local_28 * 2 + 0x68) &&
            (*piVar7 < 500000)))) {
          iVar12 = iVar10 + 1;
          if (iVar11 < iVar10) {
            puVar6 = &DAT_004481fe + iVar10;
            do {
              if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
              puVar6[1] = *puVar6;
              iVar10 = iVar10 + -1;
              puVar6 = puVar6 + -1;
            } while (iVar11 < iVar10);
          }
          (&DAT_00448200)[iVar10] = (short)local_2c;
          this = local_1c;
          local_30 = iVar12;
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
        iVar10 = iVar12;
      } while ((int)local_2c < 0xd);
    }
    local_2c = (int *)0x0;
    if (0 < local_30) {
      local_24 = &DAT_00448200;
      local_18 = this_01;
      do {
        uVar3 = *local_24;
        local_10 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + (uint)uVar3 * 4);
        sVar2 = *(short *)(local_10 + 0xe);
        if (((((sVar2 == 0) || (sVar2 == 10)) || (sVar2 == 0x23)) &&
            (*(int *)(local_10 + 0xd8) < 0x3e9)) &&
           (((*(int *)((int)local_1c + 0x84) < 1 || (uVar3 != (ushort)DAT_004491dc)) ||
            ((sVar2 == 0x22 || (sVar2 == 0x20)))))) {
          local_c = FUN_004202a0(this_01,uVar3,&DAT_004482c0);
          this_00 = local_1c;
          local_14 = (int *)0x0;
          piVar7 = extraout_ECX;
          do {
            iVar11 = 0;
            if (0 < local_c) {
              piVar7 = (int *)&DAT_004482c0;
              do {
                if ((char)*piVar7 == (char)local_14[0x111014]) break;
                iVar11 = iVar11 + 1;
                piVar7 = (int *)((int)piVar7 + 2);
              } while (iVar11 < local_c);
            }
            if (iVar11 != local_c) {
              bVar1 = (&DAT_004482c0)[iVar11 * 2];
              piVar8 = (int *)CONCAT31((int3)((uint)piVar7 >> 8),bVar1);
              iVar10 = bVar1 - 0xb;
              if ((((((bVar1 == 0xc) || (bVar1 == 0xf)) || ((bVar1 == 0x10 || (bVar1 == 0x16)))) &&
                   ((*(int *)((int)this_01 + iVar10 * 4 + 0xa8) == 1000 &&
                    (*(int *)(local_10 + 0xa8 + iVar10 * 4) == 1000)))) ||
                  (((bVar1 == 0x11 || (bVar1 == 0x12)) && (*local_24 == (ushort)local_20)))) ||
                 (((((bVar1 == 0xb || (bVar1 == 0xd)) ||
                    ((iVar12 = *(int *)((int)local_1c + local_28 * 4 + 0x34), iVar12 == 6 &&
                     ((bVar1 == 0x17 &&
                      (this_01 = local_18,
                      *local_24 == *(ushort *)((int)local_1c + local_28 * 2 + 0x68))))))) ||
                   ((iVar12 == 5 &&
                    (((bVar1 == 0x13 &&
                      (uVar3 = *(ushort *)((int)local_1c + local_28 * 2 + 0x68), this_01 = local_18,
                      DAT_004491dc._2_2_ != uVar3)) &&
                     (*(int *)(local_10 + 0x128 + (uint)uVar3 * 4) < 500000)))))) ||
                  ((((bVar1 == 0x11 && ((ushort)local_20 == 0)) &&
                    (*(int *)((int)this_01 + iVar10 * 4 + 0xa8) == 1000)) ||
                   (((iVar12 == 2 && (bVar1 == 0x15)) &&
                    ((piVar8 = (int *)CONCAT22((short)((uint)piVar7 >> 0x10),(ushort)local_20),
                     *local_24 == (ushort)local_20 &&
                     ((ushort)local_20 != *(ushort *)((int)local_1c + local_28 * 2 + 0x68)))))))))))
              break;
            }
            piVar8 = (int *)((int)local_14 + 1);
            piVar7 = piVar8;
            local_14 = piVar8;
          } while (piVar8 < (int *)0xa);
          if ((local_14 != (int *)0xa) &&
             (iVar10 = FUN_00402620(CONCAT22((short)((uint)piVar8 >> 0x10),*local_24)), iVar10 < 5))
          {
            iVar10 = FUN_004027b0(this_00,param_1,(int)(&DAT_004482c0 + iVar11 * 2));
            piVar7 = local_2c;
            if (iVar10 != 0) {
              bVar1 = (&DAT_004482c0)[iVar11 * 2];
              if (bVar1 == 0x13) {
                uVar4 = 5;
                local_8 = 0x13;
                local_7 = (&DAT_00448200)[(int)local_2c];
                local_5 = *(undefined2 *)((int)this_00 + local_28 * 2 + 0x68);
                pbVar13 = &local_8;
              }
              else {
                pbVar13 = &local_34;
                uVar4 = 3;
                local_33 = (&DAT_00448200)[(int)local_2c];
                local_34 = bVar1;
              }
              FUN_004238a0(DAT_0044958c,(ushort)param_1,pbVar13,uVar4);
              uVar4 = FUN_004378e0(DAT_004495ac,5);
              *(uint *)((int)this_00 + local_28 * 4) = uVar4 + 5;
              if ((&DAT_00448200)[(int)piVar7] == (ushort)DAT_004491dc) {
                *(int *)((int)this_00 + 0x84) =
                     *(int *)((int)this_00 + 0x84) + *(int *)(*DAT_004495c0 + 0xe28);
              }
              return 1;
            }
            return 1;
          }
        }
        local_2c = (int *)((int)local_2c + 1);
        local_24 = local_24 + 1;
      } while ((int)local_2c < local_30);
    }
  }
  return 0;
}


// ==== FUN_00402620 @ 00402620 size=121

int FUN_00402620(uint param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  
  piVar6 = *(int **)(DAT_0044958c + 0x40);
  uVar4 = param_1 & 0xffff;
  piVar1 = piVar6 + uVar4;
  param_1 = 0;
  uVar5 = 1;
  do {
    piVar6 = piVar6 + 1;
    if (((((&DAT_004491cc)[uVar5] != '\0') && (uVar5 != uVar4)) &&
        (uVar2 = (int)*(short *)(*piVar1 + 0x54) - (int)*(short *)(*piVar6 + 0x54),
        uVar3 = (int)uVar2 >> 0x1f, (int)((uVar2 ^ uVar3) - uVar3) < 7)) &&
       (uVar2 = (int)*(short *)(*piVar1 + 0x56) - (int)*(short *)(*piVar6 + 0x56),
       uVar3 = (int)uVar2 >> 0x1f, (int)((uVar2 ^ uVar3) - uVar3) < 7)) {
      param_1 = param_1 + 1;
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 0xd);
  return param_1;
}


