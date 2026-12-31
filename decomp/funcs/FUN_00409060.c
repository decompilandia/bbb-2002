// ==== FUN_00409060 @ 00409060 size=2494


void __thiscall FUN_00409060(void *this,int param_1,ushort param_2,int param_3,int param_4)

{
  char cVar1;
  void *pvVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  short *psVar9;
  byte *pbVar10;
  byte *pbVar11;
  int *piVar12;
  char *pcVar13;
  char *pcVar14;
  byte *pbVar15;
  int iVar16;
  undefined4 uVar17;
  
  *(int *)((int)this + 0x234) = param_1;
  if (param_2 == 0) {
    param_2 = *(ushort *)((int)this + 0x22c);
  }
  *(ushort *)((int)this + 0x22c) = param_2;
  if (param_3 == -1) {
    param_3 = *(int *)((int)this + 0x20);
  }
  *(int *)((int)this + 0x20) = param_3;
  if (param_4 == -1) {
    param_4 = *(int *)((int)this + 0x24);
  }
  *(int *)((int)this + 0x24) = param_4;
  if ((ushort)DAT_004491dc == param_2) {
    FUN_00409a60((int)this);
    return;
  }
  if (((param_1 != 2) ||
      (*(short *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)param_2 * 4) + 0x44) == 0)) ||
     (param_2 == 0x15)) {
    *(undefined4 *)((int)this + 0x230) = 1;
    if (param_1 == 0) {
      pvVar2 = *(void **)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
      uVar6 = 0xffffffff;
      pcVar5 = (char *)(*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)param_2 * 4) + 4) +
                       0x508);
      do {
        pcVar14 = pcVar5;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar14 = pcVar5 + 1;
        cVar1 = *pcVar5;
        pcVar5 = pcVar14;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar5 = pcVar14 + -uVar6;
      pcVar14 = (char *)this;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar14 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar14 = pcVar14 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar14 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar14 = pcVar14 + 1;
      }
      iVar3 = FUN_004202a0(pvVar2,*(ushort *)((int)this + 0x22c),(char *)&DAT_00448e04);
      *(int *)((int)this + 0x228) = iVar3;
      param_1 = 0;
      if (0 < iVar3) {
        _param_2 = (int *)&DAT_00448e04;
        pbVar10 = (byte *)((int)this + 0x48);
        do {
          *(undefined2 *)pbVar10 = *(undefined2 *)_param_2;
          *(int *)(pbVar10 + 0x24) = param_1 + 0x29;
          pbVar10[0x22] = 0;
          pbVar10[0x23] = 0;
          iVar3 = *pbVar10 + 0x171;
          if (iVar3 < DAT_004495b4[4]) {
            pcVar5 = *(char **)(*DAT_004495b4 + iVar3 * 8);
          }
          else {
            pcVar5 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                          0x4a,0xa412,iVar3);
          }
          uVar6 = 0xffffffff;
          do {
            pcVar14 = pcVar5;
            if (uVar6 == 0) break;
            uVar6 = uVar6 - 1;
            pcVar14 = pcVar5 + 1;
            cVar1 = *pcVar5;
            pcVar5 = pcVar14;
          } while (cVar1 != '\0');
          uVar6 = ~uVar6;
          pbVar11 = (byte *)(pcVar14 + -uVar6);
          pbVar15 = pbVar10 + 2;
          for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *(undefined4 *)pbVar15 = *(undefined4 *)pbVar11;
            pbVar11 = pbVar11 + 4;
            pbVar15 = pbVar15 + 4;
          }
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *pbVar15 = *pbVar11;
            pbVar11 = pbVar11 + 1;
            pbVar15 = pbVar15 + 1;
          }
          if (*pbVar10 == 0x11) {
            uVar6 = FUN_0041c4f0(pvVar2,*(ushort *)((int)this + 0x22c),0);
            if ((short)uVar6 != 0) {
              if (DAT_004495b4[4] < 0x18a) {
                FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                             0x189);
              }
              if (DAT_004495b4[4] < 0x183) {
                FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                             0x182);
              }
              FUN_004381e5(pbVar10 + 2,(byte *)s__s___s__s__004442cc);
            }
          }
          else if (*pbVar10 == 0x14) {
            iVar3 = 0;
            if (0 < *(int *)((int)pvVar2 + 0x1f0)) {
              psVar9 = (short *)((int)pvVar2 + 0x6a);
              do {
                if (*psVar9 == *(short *)((int)this + 0x22c)) break;
                iVar3 = iVar3 + 1;
                psVar9 = psVar9 + 4;
              } while (iVar3 < *(int *)((int)pvVar2 + 0x1f0));
            }
            iVar3 = *(ushort *)((int)pvVar2 + iVar3 * 8 + 0x68) + 0x18a;
            if (DAT_004495b4[4] <= iVar3) {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar3);
            }
            if (DAT_004495b4[4] < 0x186) {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           0x185);
            }
            FUN_004381e5(pbVar10 + 2,(byte *)s__s___s__004442d8);
          }
          param_1 = param_1 + 1;
          _param_2 = (int *)((int)_param_2 + 2);
          pbVar10 = pbVar10 + 0x28;
        } while (param_1 < *(int *)((int)this + 0x228));
      }
    }
    else if (param_1 == 1) {
      if (DAT_004495b4[4] < 0x18b) {
        pcVar5 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a
                                      ,0xa412,0x18a);
      }
      else {
        pcVar5 = *(char **)(*DAT_004495b4 + 0xc50);
      }
      uVar6 = 0xffffffff;
      uVar7 = 1;
      do {
        pcVar14 = pcVar5;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar14 = pcVar5 + 1;
        cVar1 = *pcVar5;
        pcVar5 = pcVar14;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar5 = pcVar14 + -uVar6;
      pcVar14 = (char *)this;
      for (uVar8 = uVar6 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined4 *)pcVar14 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar14 = pcVar14 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar14 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar14 = pcVar14 + 1;
      }
      *(undefined4 *)((int)this + 0x228) = 0;
      do {
        if (((uVar7 != (DAT_004491dc & 0xffff)) && (uVar7 != *(ushort *)((int)this + 0x22c))) &&
           ((uVar7 != DAT_004491da &&
            ((uVar7 != DAT_004491dc >> 0x10 && ((&DAT_004491cc)[uVar7] != '\0')))))) {
          *(undefined1 *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x48) = 0x13;
          *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) =
               *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) | 1;
          *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) =
               *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) | 2;
          *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) =
               *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) | 4;
          *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) =
               *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) | 8;
          *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) =
               *(byte *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x49) | 0x10;
          iVar3 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + uVar7 * 4) + 4);
          *(int *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x6c) =
               *(int *)((int)this + 0x228) + 0x29;
          *(short *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x6a) = (short)uVar7;
          uVar6 = 0xffffffff;
          pcVar5 = (char *)(iVar3 + 0x508);
          do {
            pcVar14 = pcVar5;
            if (uVar6 == 0) break;
            uVar6 = uVar6 - 1;
            pcVar14 = pcVar5 + 1;
            cVar1 = *pcVar5;
            pcVar5 = pcVar14;
          } while (cVar1 != '\0');
          uVar6 = ~uVar6;
          pcVar5 = pcVar14 + -uVar6;
          pcVar14 = (char *)((int)this + *(int *)((int)this + 0x228) * 0x28 + 0x4a);
          for (uVar8 = uVar6 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
            *(undefined4 *)pcVar14 = *(undefined4 *)pcVar5;
            pcVar5 = pcVar5 + 4;
            pcVar14 = pcVar14 + 4;
          }
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *pcVar14 = *pcVar5;
            pcVar5 = pcVar5 + 1;
            pcVar14 = pcVar14 + 1;
          }
          *(int *)((int)this + 0x228) = *(int *)((int)this + 0x228) + 1;
        }
        uVar7 = uVar7 + 1;
      } while ((int)uVar7 < 0xd);
    }
    else if (param_1 == 2) {
      pvVar2 = *(void **)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
      uVar6 = 0xffffffff;
      pcVar5 = (char *)(*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)param_2 * 4) + 4) +
                       0x528);
      do {
        pcVar14 = pcVar5;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar14 = pcVar5 + 1;
        cVar1 = *pcVar5;
        pcVar5 = pcVar14;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar5 = pcVar14 + -uVar6;
      pcVar14 = (char *)this;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar14 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar14 = pcVar14 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar14 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar14 = pcVar14 + 1;
      }
      iVar3 = FUN_004202a0(pvVar2,*(ushort *)((int)this + 0x22c),(char *)&DAT_00448e04);
      *(int *)((int)this + 0x228) = iVar3;
      if (iVar3 != 0) {
        if ((char)DAT_00448e04 == '\"') {
          _param_2 = (int *)((int)this + 0x6c);
          *(undefined4 *)((int)this + 0x228) = 5;
          param_1 = 0xc90;
          iVar3 = 0x192;
          do {
            *(undefined2 *)(_param_2 + -9) = DAT_00448e04;
            *_param_2 = iVar3 + -0x169;
            iVar16 = FUN_00437960(DAT_004495ac,0,2);
            *(short *)((int)_param_2 + -2) = (short)iVar16 + -0x4b6 + (short)iVar3 * 3;
            if (iVar3 < DAT_004495b4[4]) {
              pcVar5 = *(char **)(param_1 + *DAT_004495b4);
            }
            else {
              pcVar5 = (char *)FUN_00429e30(&DAT_004495d0,
                                            s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                                            iVar3);
            }
            uVar6 = 0xffffffff;
            do {
              pcVar14 = pcVar5;
              if (uVar6 == 0) break;
              uVar6 = uVar6 - 1;
              pcVar14 = pcVar5 + 1;
              cVar1 = *pcVar5;
              pcVar5 = pcVar14;
            } while (cVar1 != '\0');
            uVar6 = ~uVar6;
            pcVar5 = pcVar14 + -uVar6;
            pcVar14 = (char *)((int)_param_2 + -0x22);
            for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
              *(undefined4 *)pcVar14 = *(undefined4 *)pcVar5;
              pcVar5 = pcVar5 + 4;
              pcVar14 = pcVar14 + 4;
            }
            _param_2 = _param_2 + 10;
            for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
              *pcVar14 = *pcVar5;
              pcVar5 = pcVar5 + 1;
              pcVar14 = pcVar14 + 1;
            }
            param_1 = param_1 + 8;
            iVar16 = iVar3 + -0x191;
            iVar3 = iVar3 + 1;
          } while (iVar16 < *(int *)((int)this + 0x228));
        }
        else {
          param_1 = 0;
          if (0 < iVar3) {
            _param_2 = (int *)&DAT_00448e04;
            pcVar5 = (char *)((int)this + 0x4a);
            do {
              *(undefined2 *)(pcVar5 + -2) = *(undefined2 *)_param_2;
              *(int *)(pcVar5 + 0x22) = param_1 + 0x29;
              pcVar5[0x20] = '\0';
              pcVar5[0x21] = '\0';
              pcVar14 = pcVar5;
              switch(pcVar5[-2]) {
              case '\x19':
                if (DAT_004495b4[4] < 0x19c) {
                  uVar17 = 0x19b;
LAB_00409375:
                  pcVar4 = (char *)FUN_00429e30(&DAT_004495d0,
                                                s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                                0xa412,uVar17);
                }
                else {
                  pcVar4 = *(char **)(*DAT_004495b4 + 0xcd8);
                }
                break;
              default:
                goto switchD_004091bf_caseD_1a;
              case '\x1b':
                if (DAT_004495b4[4] < 0x19a) {
                  uVar17 = 0x199;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xcc8);
                break;
              case '\x1c':
                if (DAT_004495b4[4] < 0x19b) {
                  uVar17 = 0x19a;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xcd0);
                break;
              case '\x1d':
                if (DAT_004495b4[4] < 0x199) {
                  uVar17 = 0x198;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xcc0);
                break;
              case '\x1e':
                if (DAT_004495b4[4] < 0x19d) {
                  uVar17 = 0x19c;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xce0);
                break;
              case '!':
                if (DAT_004495b4[4] < 0x19f) {
                  uVar17 = 0x19e;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xcf0);
                break;
              case '$':
                if (DAT_004495b4[4] < 0x19e) {
                  uVar17 = 0x19d;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xce8);
                break;
              case '%':
                if (DAT_004495b4[4] < 0x198) {
                  uVar17 = 0x197;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xcb8);
                break;
              case '&':
                if (*(short *)((int)this + 0x22c) == 0x38) {
                  if (DAT_004495b4[4] < 0x1a0) {
                    uVar17 = 0x19f;
                    goto LAB_00409375;
                  }
                  pcVar4 = *(char **)(*DAT_004495b4 + 0xcf8);
                }
                else {
                  if (DAT_004495b4[4] < 0x1a1) {
                    uVar17 = 0x1a0;
                    goto LAB_00409375;
                  }
                  pcVar4 = *(char **)(*DAT_004495b4 + 0xd00);
                }
                break;
              case '\'':
                if (DAT_004495b4[4] < 400) {
                  pcVar4 = (char *)FUN_00429e30(&DAT_004495d0,
                                                s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,
                                                0xa412,399);
                }
                else {
                  pcVar4 = *(char **)(*DAT_004495b4 + 0xc78);
                }
                uVar6 = 0xffffffff;
                do {
                  pcVar13 = pcVar4;
                  if (uVar6 == 0) break;
                  uVar6 = uVar6 - 1;
                  pcVar13 = pcVar4 + 1;
                  cVar1 = *pcVar4;
                  pcVar4 = pcVar13;
                } while (cVar1 != '\0');
                uVar6 = ~uVar6;
                pcVar4 = pcVar13 + -uVar6;
                for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
                  *(undefined4 *)pcVar14 = *(undefined4 *)pcVar4;
                  pcVar4 = pcVar4 + 4;
                  pcVar14 = pcVar14 + 4;
                }
                goto LAB_004093c8;
              case '(':
                if (DAT_004495b4[4] < 0x191) {
                  uVar17 = 400;
                  goto LAB_00409375;
                }
                pcVar4 = *(char **)(*DAT_004495b4 + 0xc80);
              }
              uVar6 = 0xffffffff;
              do {
                pcVar13 = pcVar4;
                if (uVar6 == 0) break;
                uVar6 = uVar6 - 1;
                pcVar13 = pcVar4 + 1;
                cVar1 = *pcVar4;
                pcVar4 = pcVar13;
              } while (cVar1 != '\0');
              uVar6 = ~uVar6;
              pcVar4 = pcVar13 + -uVar6;
              for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
                *(undefined4 *)pcVar14 = *(undefined4 *)pcVar4;
                pcVar4 = pcVar4 + 4;
                pcVar14 = pcVar14 + 4;
              }
LAB_004093c8:
              for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
                *pcVar14 = *pcVar4;
                pcVar4 = pcVar4 + 1;
                pcVar14 = pcVar14 + 1;
              }
switchD_004091bf_caseD_1a:
              param_1 = param_1 + 1;
              _param_2 = (int *)((int)_param_2 + 2);
              pcVar5 = pcVar5 + 0x28;
            } while (param_1 < *(int *)((int)this + 0x228));
          }
        }
      }
    }
    if (*(int *)((int)this + 0x228) == 0) {
      FUN_00409a60((int)this);
      return;
    }
    uVar6 = FUN_0042abc0(DAT_00449590,0x29,0x11);
    *(uint *)((int)this + 0x30) = uVar6 + 4;
    uVar6 = FUN_0042abc0(DAT_00449590,0x29,0x12);
    *(uint *)((int)this + 0x34) = uVar6 * (*(int *)((int)this + 0x228) + 1) + 4;
    FUN_00409ac0((int)this);
    FUN_0042adf0(DAT_00449590,0x28,4,0);
    uVar6 = FUN_0042abc0(DAT_00449590,0x28,0x11);
    iVar3 = *(int *)((int)this + 0x2c);
    FUN_0042adf0(DAT_00449590,0x28,0xf,
                 (*(int *)((int)this + 0x28) - uVar6) + -2 + *(int *)((int)this + 0x30));
    FUN_0042adf0(DAT_00449590,0x28,0x10,iVar3 + 2);
    iVar3 = *(int *)((int)this + 0x28);
    iVar16 = *(int *)((int)this + 0x2c) + 2;
    param_1 = 0;
    if (0 < *(int *)((int)this + 0x228)) {
      piVar12 = (int *)((int)this + 0x6c);
      do {
        FUN_0042adf0(DAT_00449590,*piVar12,4,0);
        uVar6 = FUN_0042abc0(DAT_00449590,*piVar12,0x12);
        iVar16 = iVar16 + uVar6;
        FUN_0042adf0(DAT_00449590,*piVar12,0xf,iVar3 + 2);
        FUN_0042adf0(DAT_00449590,*piVar12,0x10,iVar16);
        param_1 = param_1 + 1;
        piVar12 = piVar12 + 10;
      } while (param_1 < *(int *)((int)this + 0x228));
    }
  }
  return;
}


