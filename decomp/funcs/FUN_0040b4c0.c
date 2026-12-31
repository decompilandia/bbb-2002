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


