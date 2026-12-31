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


