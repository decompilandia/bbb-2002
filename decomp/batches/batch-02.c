// ==== FUN_00404d30 @ 00404d30 size=215

bool FUN_00404d30(int *param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)FUN_00429480(&DAT_00449350,0x28,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                0x313);
  if (pcVar1 == (char *)0x0) {
    return false;
  }
  FUN_004049b0(param_1,pcVar1);
  FUN_00438791(pcVar1 + 4,4,1,param_1);
  FUN_00438791(pcVar1 + 8,4,1,param_1);
  FUN_00438791(pcVar1 + 0xc,4,1,param_1);
  FUN_00438791(pcVar1 + 0x10,4,1,param_1);
  FUN_00438791(pcVar1 + 0x14,4,1,param_1);
  FUN_00438791(pcVar1 + 0x18,4,1,param_1);
  FUN_00438791(pcVar1 + 0x1c,4,1,param_1);
  FUN_00438791(pcVar1 + 0x20,4,1,param_1);
  FUN_00438791(pcVar1 + 0x24,4,1,param_1);
  iVar2 = FUN_00423b90(DAT_0044958c,(int)pcVar1,param_2);
  return iVar2 != 0;
}


// ==== FUN_00404e10 @ 00404e10 size=155

bool FUN_00404e10(int *param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)FUN_00429480(&DAT_00449350,0x55c,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                0x332);
  if (pcVar1 == (char *)0x0) {
    return false;
  }
  FUN_004049b0(param_1,pcVar1);
  FUN_004049d0(param_1,(int)pcVar1);
  FUN_00404b90(param_1,(int)pcVar1);
  FUN_00438791(pcVar1 + 0x528,0x10,1,param_1);
  FUN_00438791(pcVar1 + 0x538,4,1,param_1);
  FUN_00438791(pcVar1 + 0x53c,0x20,1,param_1);
  iVar2 = FUN_00423b90(DAT_0044958c,(int)pcVar1,param_2);
  return iVar2 != 0;
}


// ==== FUN_00404eb0 @ 00404eb0 size=138

bool FUN_00404eb0(int *param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)FUN_00429480(&DAT_00449350,0x52c,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                0x351);
  if (pcVar1 == (char *)0x0) {
    return false;
  }
  FUN_004049b0(param_1,pcVar1);
  FUN_004049d0(param_1,(int)pcVar1);
  FUN_00404b90(param_1,(int)pcVar1);
  FUN_00438791(pcVar1 + 0x528,1,1,param_1);
  FUN_00438791(pcVar1 + 0x529,1,1,param_1);
  iVar2 = FUN_00423b90(DAT_0044958c,(int)pcVar1,param_2);
  return iVar2 != 0;
}


// ==== FUN_00404f40 @ 00404f40 size=5910

FILE * FUN_00404f40(int param_1)

{
  undefined *puVar1;
  int iVar2;
  FILE *pFVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  int local_1c;
  int local_18;
  undefined4 local_14;
  undefined4 local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00440e36;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pFVar3 = FUN_0042a170(0x4490b8,(byte *)s__MAPS__0044413c);
  if (pFVar3 != (FILE *)0x0) {
    FUN_00438791((char *)&local_1c,4,1,(int *)pFVar3);
    if (param_1 < local_1c) {
      FUN_00438925((int *)pFVar3,param_1 * 4,1);
      FUN_00438791((char *)&local_18,4,1,(int *)pFVar3);
      FUN_00438925((int *)pFVar3,local_18 + -4 + (local_1c - param_1) * 4,1);
      FUN_00438791((char *)&local_10,4,1,(int *)pFVar3);
      FUN_00438791((char *)&local_14,4,1,(int *)pFVar3);
      iVar4 = (**(code **)(*DAT_00449598 + 0x3c))(1,0,local_10,local_14);
      if (iVar4 == 0) {
        FUN_004388a8(pFVar3);
        pFVar3 = (FILE *)0x0;
      }
      else {
        iVar4 = (**(code **)(*DAT_00449598 + 0x40))(pFVar3);
        if (iVar4 == 0) {
          FUN_004388a8(pFVar3);
          pFVar3 = (FILE *)0x0;
        }
        else {
          FUN_004388a8(pFVar3);
          FUN_00426ff0(DAT_004495b8);
          uVar5 = FUN_004378e0(DAT_004495ac,0xc);
          uVar8 = 1;
          do {
            puVar6 = FUN_00429480(&DAT_00449350,0x264,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                  0x39f);
            uStack_4 = 0;
            if (puVar6 == (undefined4 *)0x0) {
              puVar6 = (undefined4 *)0x0;
            }
            else {
              iVar4 = ((int)(uVar8 + uVar5) % 0xc) * 2;
              puVar6 = FUN_00417220(puVar6,(ushort)uVar8,(ushort)(byte)(&DAT_004440fc)[iVar4],
                                    (ushort)(byte)(&DAT_004440fd)[iVar4]);
            }
            uStack_4 = 0xffffffff;
            if (puVar6 == (undefined4 *)0x0) goto LAB_004065c1;
            uVar7 = FUN_00423bc0(DAT_0044958c,(int)puVar6,uVar8,0);
            if ((short)uVar7 == 0) goto LAB_004065c1;
            puVar1 = &DAT_004491cc + uVar8;
            uVar8 = uVar8 + 1;
            *puVar1 = 1;
          } while ((int)uVar8 < 0xd);
          puVar6 = FUN_00429480(&DAT_00449350,0x130,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                0x3a7);
          uStack_4 = 1;
          if (puVar6 == (undefined4 *)0x0) {
            pFVar3 = (FILE *)0x0;
          }
          else {
            pFVar3 = (FILE *)FUN_00416e80(puVar6,0xd);
          }
          uStack_4 = 0xffffffff;
          if (pFVar3 != (FILE *)0x0) {
            uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0xd,0);
            if ((short)uVar5 == 0) {
              pFVar3 = (FILE *)0x0;
            }
            else {
              puVar6 = FUN_00429480(&DAT_00449350,0x5c,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                    0x3ad);
              uStack_4 = 2;
              if (puVar6 == (undefined4 *)0x0) {
                pFVar3 = (FILE *)0x0;
              }
              else {
                pFVar3 = (FILE *)FUN_00421150(puVar6,0x15,0x17,0x14);
              }
              uStack_4 = 0xffffffff;
              if (pFVar3 != (FILE *)0x0) {
                uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x15,0);
                if ((short)uVar5 == 0) {
                  pFVar3 = (FILE *)0x0;
                }
                else {
                  puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                        s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b1);
                  uStack_4 = 3;
                  if (puVar6 == (undefined4 *)0x0) {
                    pFVar3 = (FILE *)0x0;
                  }
                  else {
                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x33,3,0x1f);
                  }
                  uStack_4 = 0xffffffff;
                  if (pFVar3 != (FILE *)0x0) {
                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x33,0);
                    if ((short)uVar5 == 0) {
                      pFVar3 = (FILE *)0x0;
                    }
                    else {
                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                            s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b5);
                      uStack_4 = 4;
                      if (puVar6 == (undefined4 *)0x0) {
                        pFVar3 = (FILE *)0x0;
                      }
                      else {
                        pFVar3 = (FILE *)FUN_00421150(puVar6,0x30,0x1b,0x10);
                      }
                      uStack_4 = 0xffffffff;
                      if (pFVar3 != (FILE *)0x0) {
                        uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x30,0);
                        if ((short)uVar5 == 0) {
                          pFVar3 = (FILE *)0x0;
                        }
                        else {
                          puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3b9);
                          uStack_4 = 5;
                          if (puVar6 == (undefined4 *)0x0) {
                            pFVar3 = (FILE *)0x0;
                          }
                          else {
                            pFVar3 = (FILE *)FUN_00421150(puVar6,0x32,0x23,0x17);
                          }
                          uStack_4 = 0xffffffff;
                          if (pFVar3 != (FILE *)0x0) {
                            uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x32,0);
                            if ((short)uVar5 == 0) {
                              pFVar3 = (FILE *)0x0;
                            }
                            else {
                              puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                    s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                                    0x3bd);
                              uStack_4 = 6;
                              if (puVar6 == (undefined4 *)0x0) {
                                pFVar3 = (FILE *)0x0;
                              }
                              else {
                                pFVar3 = (FILE *)FUN_00421150(puVar6,0x36,8,0x18);
                              }
                              uStack_4 = 0xffffffff;
                              if (pFVar3 != (FILE *)0x0) {
                                uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x36,0);
                                if ((short)uVar5 == 0) {
                                  pFVar3 = (FILE *)0x0;
                                }
                                else {
                                  puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                        s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1
                                                        ,0x3c1);
                                  uStack_4 = 7;
                                  if (puVar6 == (undefined4 *)0x0) {
                                    pFVar3 = (FILE *)0x0;
                                  }
                                  else {
                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x39,0x12,9);
                                  }
                                  uStack_4 = 0xffffffff;
                                  if (pFVar3 != (FILE *)0x0) {
                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x39,0);
                                    if ((short)uVar5 == 0) {
                                      pFVar3 = (FILE *)0x0;
                                    }
                                    else {
                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                            s__E__WORK_VSS_APP_BBB_game_cpp_00444113
                                                            + 1,0x3c5);
                                      uStack_4 = 8;
                                      if (puVar6 == (undefined4 *)0x0) {
                                        pFVar3 = (FILE *)0x0;
                                      }
                                      else {
                                        pFVar3 = (FILE *)FUN_00421150(puVar6,0x3a,0x13,4);
                                      }
                                      uStack_4 = 0xffffffff;
                                      if (pFVar3 != (FILE *)0x0) {
                                        uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x3a,0);
                                        if ((short)uVar5 == 0) {
                                          pFVar3 = (FILE *)0x0;
                                        }
                                        else {
                                          puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3c9
                                                  );
                                          uStack_4 = 9;
                                          if (puVar6 == (undefined4 *)0x0) {
                                            pFVar3 = (FILE *)0x0;
                                          }
                                          else {
                                            pFVar3 = (FILE *)FUN_00421150(puVar6,0x31,8,0x23);
                                          }
                                          uStack_4 = 0xffffffff;
                                          if (pFVar3 != (FILE *)0x0) {
                                            uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x31,0);
                                            if ((short)uVar5 == 0) {
                                              pFVar3 = (FILE *)0x0;
                                            }
                                            else {
                                              puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3cd
                                                  );
                                              uStack_4 = 10;
                                              if (puVar6 == (undefined4 *)0x0) {
                                                pFVar3 = (FILE *)0x0;
                                              }
                                              else {
                                                pFVar3 = (FILE *)FUN_00421150(puVar6,0x38,0x27,0x2a)
                                                ;
                                              }
                                              uStack_4 = 0xffffffff;
                                              if (pFVar3 != (FILE *)0x0) {
                                                uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0x38,0
                                                                    );
                                                if ((short)uVar5 == 0) {
                                                  pFVar3 = (FILE *)0x0;
                                                }
                                                else {
                                                  puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3d1
                                                  );
                                                  uStack_4 = 0xb;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x3c,0x12,
                                                                                  0x47);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,
                                                                         0x3c,0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3d7
                                                  );
                                                  uStack_4 = 0xc;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x14,0x16,
                                                                                  0x10);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3db
                                                  );
                                                  uStack_4 = 0xd;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x14,0x14,
                                                                                  0x13);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3df
                                                  );
                                                  uStack_4 = 0xe;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x14,0x19,
                                                                                  0x17);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3e3
                                                  );
                                                  uStack_4 = 0xf;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x14,0x17,
                                                                                  0x19);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,999);
                                                  uStack_4 = 0x10;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x14,0x1a,
                                                                                  0x1a);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3eb
                                                  );
                                                  uStack_4 = 0x11;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x16,0x1c,
                                                                                  0x16);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3ef
                                                  );
                                                  uStack_4 = 0x12;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x17,4,0x21
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3f3
                                                  );
                                                  uStack_4 = 0x13;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x18,6,0x20
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3f7
                                                  );
                                                  uStack_4 = 0x14;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x19,6,0x16
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3fb
                                                  );
                                                  uStack_4 = 0x15;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1a,9,0x17
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x3ff
                                                  );
                                                  uStack_4 = 0x16;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1b,7,0x14
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x403
                                                  );
                                                  uStack_4 = 0x17;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1c,0xb,
                                                                                  0x13);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x407
                                                  );
                                                  uStack_4 = 0x18;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1d,0xd,
                                                                                  0x15);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x40b
                                                  );
                                                  uStack_4 = 0x19;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1e,0xf,
                                                                                  0x13);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x40f
                                                  );
                                                  uStack_4 = 0x1a;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x1f,0xe,
                                                                                  0x11);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x413
                                                  );
                                                  uStack_4 = 0x1b;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x20,0xc,
                                                                                  0xe);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x417
                                                  );
                                                  uStack_4 = 0x1c;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x21,0x1f,
                                                                                  0x2f);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x41b
                                                  );
                                                  uStack_4 = 0x1d;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x21,0x1e,
                                                                                  0x27);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x41f
                                                  );
                                                  uStack_4 = 0x1e;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x21,0x25,
                                                                                  0x1f);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x423
                                                  );
                                                  uStack_4 = 0x1f;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x22,0x1a,
                                                                                  0x27);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x427
                                                  );
                                                  uStack_4 = 0x20;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x22,0x27,
                                                                                  0x22);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x42b
                                                  );
                                                  uStack_4 = 0x21;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x23,0x1e,
                                                                                  0x2a);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x42f
                                                  );
                                                  uStack_4 = 0x22;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x23,0x21,
                                                                                  0x1e);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x433
                                                  );
                                                  uStack_4 = 0x23;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x24,0x12,
                                                                                  0x29);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x437
                                                  );
                                                  uStack_4 = 0x24;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x24,0x16,
                                                                                  0x25);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x43b
                                                  );
                                                  uStack_4 = 0x25;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x24,0x19,
                                                                                  0x23);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x43f
                                                  );
                                                  uStack_4 = 0x26;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x25,0x13,
                                                                                  0x27);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x443
                                                  );
                                                  uStack_4 = 0x27;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x26,0x14,
                                                                                  0x26);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x447
                                                  );
                                                  uStack_4 = 0x28;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x27,0x10,
                                                                                  0x14);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,1099)
                                                  ;
                                                  uStack_4 = 0x29;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x28,0x11,
                                                                                  0x20);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x44f
                                                  );
                                                  uStack_4 = 0x2a;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x29,0x11,
                                                                                  0x21);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x453
                                                  );
                                                  uStack_4 = 0x2b;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2a,0x12,
                                                                                  0x23);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x457
                                                  );
                                                  uStack_4 = 0x2c;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2b,0x11,
                                                                                  0x24);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x45b
                                                  );
                                                  uStack_4 = 0x2d;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2c,0x10,
                                                                                  0x25);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x45f
                                                  );
                                                  uStack_4 = 0x2e;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2d,0xc,
                                                                                  0x23);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x463
                                                  );
                                                  uStack_4 = 0x2f;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2e,0xd,
                                                                                  0x24);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x467
                                                  );
                                                  uStack_4 = 0x30;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x2f,0xe,
                                                                                  0x25);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x46b
                                                  );
                                                  uStack_4 = 0x31;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x34,0xb,
                                                                                  0x11);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x46f
                                                  );
                                                  uStack_4 = 0x32;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x35,0x11,
                                                                                  0xd);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x473
                                                  );
                                                  uStack_4 = 0x33;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x37,0x29,
                                                                                  0x1c);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x477
                                                  );
                                                  uStack_4 = 0x34;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x37,0x2e,
                                                                                  0x21);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x47b
                                                  );
                                                  uStack_4 = 0x35;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x3b,0x21,
                                                                                  0x28);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x47f
                                                  );
                                                  uStack_4 = 0x36;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x3d,7,0x38
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x483
                                                  );
                                                  uStack_4 = 0x37;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x3e,3,0x3b
                                                                                 );
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      puVar6 = FUN_00429480(&DAT_00449350,0x5c,
                                                                                                                                                        
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x487
                                                  );
                                                  uStack_4 = 0x38;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    pFVar3 = (FILE *)0x0;
                                                  }
                                                  else {
                                                    pFVar3 = (FILE *)FUN_00421150(puVar6,0x24,0x31,
                                                                                  0x26);
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (pFVar3 != (FILE *)0x0) {
                                                    uVar5 = FUN_00423bc0(DAT_0044958c,(int)pFVar3,0,
                                                                         0);
                                                    if ((short)uVar5 == 0) {
LAB_004065c1:
                                                      pFVar3 = (FILE *)0x0;
                                                    }
                                                    else {
                                                      iVar4 = 0x50;
                                                      do {
                                                        iVar2 = *(int *)(*(int *)((int)DAT_0044958c
                                                                                 + 0x44) + iVar4 * 4
                                                                        );
                                                        puVar6 = FUN_00429480(&DAT_00449350,0x44,
                                                                                                                                                            
                                                  s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x490
                                                  );
                                                  uStack_4 = 0x39;
                                                  if (puVar6 == (undefined4 *)0x0) {
                                                    puVar6 = (undefined4 *)0x0;
                                                  }
                                                  else {
                                                    puVar6 = FUN_00421120(puVar6,(ushort)iVar4,
                                                                          (ushort)*(byte *)(iVar2 + 
                                                  0x528),(ushort)*(byte *)(iVar2 + 0x529));
                                                  }
                                                  uStack_4 = 0xffffffff;
                                                  if (puVar6 == (undefined4 *)0x0)
                                                  goto LAB_004065c1;
                                                  uVar5 = FUN_00423bc0(DAT_0044958c,(int)puVar6,0,0)
                                                  ;
                                                  if ((short)uVar5 == 0) goto LAB_004065c1;
                                                  iVar4 = iVar4 + 1;
                                                  } while (iVar4 < 0xeb);
                                                  pFVar3 = (FILE *)0x1;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    else {
      pFVar3 = (FILE *)0x0;
    }
  }
  ExceptionList = local_c;
  return pFVar3;
}


// ==== FUN_00406660 @ 00406660 size=12

int __fastcall FUN_00406660(int param_1)

{
  FUN_00406670(param_1);
  return param_1;
}


// ==== FUN_00406670 @ 00406670 size=97

void __fastcall FUN_00406670(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  longlong lVar3;
  
  *(undefined4 *)(param_1 + 3000) = 6;
  *(undefined4 *)(param_1 + 0xbb0) = 0;
  *(undefined4 *)(param_1 + 0xbb4) = 0;
  lVar3 = FUN_0042b660(DAT_0044ba00);
  *(longlong *)(param_1 + 0xba8) = lVar3;
  puVar1 = (undefined4 *)(param_1 + 0x50);
  for (iVar2 = 0x2d6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  puVar1 = (undefined4 *)(param_1 + 0xc);
  iVar2 = 5;
  do {
    puVar1[-1] = 0;
    puVar1[-3] = 0;
    puVar1[-2] = 0;
    *puVar1 = 7;
    puVar1 = puVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}


// ==== FUN_004066e0 @ 004066e0 size=298

void __thiscall FUN_004066e0(void *this,char *param_1,int param_2,undefined1 param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = *(int *)((int)this + 0xbb0) + -1;
  if (iVar2 == -1) {
    iVar2 = 10;
  }
  if ((*(int *)((int)this + 0xbb0) != *(int *)((int)this + 0xbb4)) &&
     (iVar2 = _strncmp((char *)((int)this + iVar2 * 0x108 + 0x50),param_1,0xfe), iVar2 == 0)) {
    if (param_2 == -1) {
      return;
    }
    FUN_004035b0(DAT_004495b0,param_2,100);
    return;
  }
  uVar3 = -(uint)(*(int *)((int)this + 0xbb0) != 10) & *(int *)((int)this + 0xbb0) + 1U;
  uVar1 = *(uint *)((int)this + 0xbb4);
  if (uVar3 == uVar1) {
    if (*(char *)((int)this + uVar1 * 0x108 + 0x154) == '\0') {
      return;
    }
  }
  else if ((*(int *)((int)this + 0x48) == 0) ||
          (*(char *)((int)this + uVar1 * 0x108 + 0x154) == '\0')) goto LAB_00406799;
  FUN_00406810((int)this);
LAB_00406799:
  _strncpy((char *)((int)this + *(int *)((int)this + 0xbb0) * 0x108 + 0x50),param_1,0xfe);
  *(undefined1 *)((int)this + *(int *)((int)this + 0xbb0) * 0x108 + 0x14e) = 0;
  *(int *)((int)this + *(int *)((int)this + 0xbb0) * 0x108 + 0x150) = param_2;
  *(undefined1 *)((int)this + *(int *)((int)this + 0xbb0) * 0x108 + 0x154) = param_3;
  *(uint *)((int)this + 0xbb0) = uVar3;
  return;
}


// ==== FUN_00406810 @ 00406810 size=81

void __fastcall FUN_00406810(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 4;
  *(uint *)(param_1 + 0xbb4) =
       -(uint)(*(int *)(param_1 + 0xbb4) != 10) & *(int *)(param_1 + 0xbb4) + 1U;
  puVar1 = (undefined4 *)(param_1 + 0x10);
  do {
    iVar2 = iVar2 + -1;
    puVar1[-4] = *puVar1;
    puVar1[-3] = puVar1[1];
    puVar1[-2] = puVar1[2];
    puVar1[-1] = puVar1[3];
    puVar1 = puVar1 + 4;
  } while (iVar2 != 0);
  *(undefined4 *)(param_1 + 0x48) = 0;
  return;
}


// ==== FUN_00406870 @ 00406870 size=384

void __fastcall FUN_00406870(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  bool bVar5;
  longlong lVar6;
  
  lVar6 = FUN_0042b660(DAT_0044ba00);
  iVar3 = (int)((ulonglong)lVar6 >> 0x20);
  uVar2 = (uint)((uint)lVar6 < param_1[0x2ea]);
  uVar1 = iVar3 - param_1[0x2eb];
  bVar5 = (int)(uVar1 - uVar2) < 0;
  if ((!bVar5) &&
     ((uVar1 != uVar2 && (SBORROW4(iVar3,param_1[0x2eb]) != SBORROW4(uVar1,uVar2)) == bVar5 ||
      (0xa2c2a < (uint)lVar6 - param_1[0x2ea])))) {
    *(longlong *)(param_1 + 0x2ea) = lVar6;
    bVar5 = true;
    iVar3 = 0;
    puVar4 = param_1;
    do {
      uVar2 = (int)(param_1[0x2ed] + iVar3) % 0xb;
      if (uVar2 == param_1[0x2ec]) {
        bVar5 = false;
      }
      switch(puVar4[2]) {
      case 0:
        if (bVar5) {
          puVar4[2] = 1;
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4[3] = 7;
          if (param_1[uVar2 * 0x42 + 0x54] != 0xffffffff) {
            FUN_004035b0(DAT_004495b0,param_1[uVar2 * 0x42 + 0x54],100);
          }
        }
        break;
      case 1:
        uVar2 = *puVar4;
        *puVar4 = uVar2 + 1;
        uVar2 = puVar4[1] + (uint)(0xfffffffe < uVar2);
        puVar4[1] = uVar2;
        if ((-1 < (int)uVar2) && ((0 < (int)uVar2 || (*puVar4 != 0)))) {
          *puVar4 = 0;
          puVar4[1] = 0;
          uVar2 = puVar4[3];
          puVar4[3] = uVar2 - 1;
          if (uVar2 - 1 == 0) {
            puVar4[2] = 2;
          }
        }
        break;
      case 2:
        uVar2 = *puVar4;
        *puVar4 = uVar2 + 1;
        uVar2 = puVar4[1] + (uint)(0xfffffffe < uVar2);
        puVar4[1] = uVar2;
        if ((-1 < (int)uVar2) && ((0 < (int)uVar2 || (0x4a < *puVar4)))) {
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4[2] = 3;
        }
        break;
      case 3:
        uVar2 = *puVar4;
        *puVar4 = uVar2 + 1;
        uVar2 = puVar4[1] + (uint)(0xfffffffe < uVar2);
        puVar4[1] = uVar2;
        if ((-1 < (int)uVar2) && ((0 < (int)uVar2 || (*puVar4 != 0)))) {
          *puVar4 = 0;
          puVar4[1] = 0;
          uVar2 = puVar4[3];
          puVar4[3] = uVar2 + 1;
          if (uVar2 + 1 == 8) {
            FUN_00406810((int)param_1);
            iVar3 = iVar3 + -1;
            puVar4 = puVar4 + -4;
          }
        }
      }
      iVar3 = iVar3 + 1;
      puVar4 = puVar4 + 4;
    } while (iVar3 < 5);
  }
  return;
}


// ==== FUN_00406a00 @ 00406a00 size=252

void __fastcall FUN_00406a00(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  
  sVar1 = *(short *)(*DAT_004495c0 + 0x328);
  iVar2 = *(int *)(DAT_00448fb4 + 0x2c0);
  iVar3 = *(int *)(DAT_00448fb4 + 0x2b8);
  iVar4 = FUN_0042d140(DAT_00448fb0,*(int *)(param_1 + 3000),3);
  piVar5 = (int *)(param_1 + 0x4c);
  iVar6 = 4;
  uVar7 = (((int)*(short *)(*DAT_004495c0 + 0x32a) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18 +
           *(int *)(DAT_00448fb4 + 700)) - iVar4) - 4;
  do {
    if (piVar5[-1] != 0) {
      FUN_0042bb30(DAT_00448fb0,*(int *)(param_1 + 3000),
                   (byte *)(param_1 + 0x50 + ((*(int *)(param_1 + 0xbb4) + iVar6) % 0xb) * 0x108),
                   (int)sVar1 + iVar2 * -0x30 + iVar3,uVar7,(int)*(short *)(*DAT_004495c0 + 0x32c),
                   0x26,*piVar5);
      iVar4 = FUN_0042d140(DAT_00448fb0,*(int *)(param_1 + 3000),3);
      uVar7 = uVar7 - iVar4;
    }
    iVar6 = iVar6 + -1;
    piVar5 = piVar5 + -4;
  } while (-1 < iVar6);
  return;
}


// ==== FUN_00406b00 @ 00406b00 size=68

int * __fastcall FUN_00406b00(int *param_1)

{
  *param_1 = 0;
  FUN_00406b50((int)param_1);
  FUN_00406ba0();
  if (DAT_00449224 == 0) {
    FUN_00404370();
  }
  FUN_00403530(DAT_004495b0,DAT_0044924c);
  FUN_00408840(param_1);
  return param_1;
}


// ==== FUN_00406b50 @ 00406b50 size=68

void __fastcall FUN_00406b50(int param_1)

{
  *(undefined4 *)(param_1 + 8) = 5;
  *(undefined4 *)(param_1 + 0xc) = 5;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 0x10) = 4;
  *(undefined4 *)(param_1 + 0x14) = 3;
  *(undefined4 *)(param_1 + 0x18) = 3;
  *(undefined4 *)(param_1 + 0x1c) = 4;
  *(undefined4 *)(param_1 + 0x20) = 4;
  *(undefined4 *)(param_1 + 0x24) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined4 *)(param_1 + 0x28) = DAT_004491e4;
  *(undefined4 *)(param_1 + 0x2c) = DAT_004491e4;
  return;
}


// ==== FUN_00406ba0 @ 00406ba0 size=386

void FUN_00406ba0(void)

{
  char cVar1;
  LSTATUS LVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  DWORD DStack_14;
  HKEY local_10;
  int local_c;
  DWORD aDStack_8 [2];
  
  local_c = 1;
  LVar2 = RegOpenKeyExA((HKEY)0x80000001,s_SOFTWARE_Continuum_Entertainment_00444204,0,0x20019,
                        &local_10);
  if (LVar2 == 0) {
    uVar3 = 0xffffffff;
    pcVar5 = s_dayTicks_004441f8;
    do {
      pcVar7 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar7 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar7;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar7 + -uVar3;
    pcVar7 = &DAT_00448528;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar7 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar7 = pcVar7 + 1;
    }
    DStack_14 = 4;
    LVar2 = RegQueryValueExA(local_10,&DAT_00448528,(LPDWORD)0x0,aDStack_8,(LPBYTE)&DAT_00449214,
                             &DStack_14);
    if (LVar2 != 0) {
      local_c = 0;
    }
    uVar3 = 0xffffffff;
    pcVar5 = s_soundVol_004441ec;
    do {
      pcVar7 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar7 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar7;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    DStack_14 = 4;
    pcVar5 = pcVar7 + -uVar3;
    pcVar7 = &DAT_00448528;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar7 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar7 = pcVar7 + 1;
    }
    LVar2 = RegQueryValueExA(local_10,&DAT_00448528,(LPDWORD)0x0,aDStack_8,(LPBYTE)&DAT_0044924c,
                             &DStack_14);
    if (LVar2 != 0) {
      local_c = 0;
    }
    uVar3 = 0xffffffff;
    DStack_14 = 4;
    pcVar5 = s_flagShowWall_004441dc;
    do {
      pcVar7 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar7 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar7;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar7 + -uVar3;
    pcVar7 = &DAT_00448528;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar7 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar7 = pcVar7 + 1;
    }
    LVar2 = RegQueryValueExA(local_10,&DAT_00448528,(LPDWORD)0x0,aDStack_8,(LPBYTE)&DAT_00449224,
                             &DStack_14);
    iVar6 = local_c;
    if (LVar2 != 0) {
      iVar6 = 0;
    }
    RegCloseKey(local_10);
    FUN_00406e40();
    if (iVar6 != 0) {
      return;
    }
  }
  DAT_00449214 = 900;
  DAT_0044924c = 100;
  DAT_00449224 = 1;
  FUN_00406d30();
  return;
}


// ==== FUN_00406d30 @ 00406d30 size=267

void FUN_00406d30(void)

{
  char cVar1;
  LSTATUS LVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  HKEY local_4;
  
  LVar2 = RegCreateKeyExA((HKEY)0x80000001,s_SOFTWARE_Continuum_Entertainment_00444204,0,
                          &DAT_00448fa8,0,0xf003f,(LPSECURITY_ATTRIBUTES)0x0,&local_4,(LPDWORD)0x0);
  if (LVar2 == 0) {
    FUN_00406e40();
    uVar3 = 0xffffffff;
    pcVar5 = s_dayTicks_004441f8;
    do {
      pcVar6 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar6 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar6;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar6 + -uVar3;
    pcVar6 = &DAT_00448474;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar6 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    }
    RegSetValueExA(local_4,&DAT_00448474,0,0,(BYTE *)&DAT_00449214,4);
    uVar3 = 0xffffffff;
    pcVar5 = s_soundVol_004441ec;
    do {
      pcVar6 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar6 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar6;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar6 + -uVar3;
    pcVar6 = &DAT_00448474;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar6 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    }
    RegSetValueExA(local_4,&DAT_00448474,0,0,(BYTE *)&DAT_0044924c,4);
    uVar3 = 0xffffffff;
    pcVar5 = s_flagShowWall_004441dc;
    do {
      pcVar6 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar6 = pcVar5 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar6;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar6 + -uVar3;
    pcVar6 = &DAT_00448474;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar6 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    }
    RegSetValueExA(local_4,&DAT_00448474,0,0,(BYTE *)&DAT_00449224,4);
    RegFlushKey(local_4);
    RegCloseKey(local_4);
  }
  return;
}


// ==== FUN_00406e40 @ 00406e40 size=78

void FUN_00406e40(void)

{
  if ((((DAT_00449214 < 900) || (3000 < DAT_00449214)) || (DAT_0044924c < 0)) ||
     (((100 < DAT_0044924c || (DAT_00449224 < 0)) || (1 < DAT_00449224)))) {
    DAT_00449214 = 900;
    DAT_0044924c = 100;
    DAT_00449224 = 1;
  }
  return;
}


// ==== FUN_00406e90 @ 00406e90 size=86

void __thiscall FUN_00406e90(void *this,undefined4 param_1)

{
  if (*(int *)((int)this + 0x30) == 0) {
    *(undefined4 *)((int)this + 0x30) = 1;
    FUN_0042adf0(DAT_00449590,0x25,5,1);
    FUN_0042adf0(DAT_00449590,0x26,5,1);
    FUN_0042adf0(DAT_00449590,0x27,5,1);
    *(undefined4 *)((int)this + 4) = param_1;
    FUN_004071a0((int)this);
  }
  return;
}


// ==== FUN_00406ef0 @ 00406ef0 size=84

void __fastcall FUN_00406ef0(int param_1)

{
  if (*(int *)(param_1 + 0x30) != 0) {
    *(undefined4 *)(param_1 + 0x30) = 0;
    FUN_0042adf0(DAT_00449590,0x25,5,0);
    FUN_0042adf0(DAT_00449590,0x26,5,0);
    FUN_0042adf0(DAT_00449590,0x27,5,0);
    FUN_00407100(param_1);
    *(undefined4 *)(param_1 + 4) = 0;
  }
  return;
}


// ==== FUN_00406f50 @ 00406f50 size=234

void FUN_00406f50(int *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_40;
  int local_19;
  int local_11;
  
  if (param_2 == 0x3d) {
    iVar1 = DAT_00449214 + 300;
  }
  else {
    if (param_2 == 0x3e) {
      iVar1 = DAT_00449214 + -300;
      if (iVar1 < 900) {
LAB_00407002:
        FUN_00404430(900);
        return;
      }
      goto LAB_00407029;
    }
    iVar1 = DAT_00449214;
    if (param_2 != 0x3f) goto LAB_00407029;
    puVar2 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + 0xf81);
    puVar3 = &local_40;
    for (iVar1 = 0xf; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    *(undefined2 *)puVar3 = *(undefined2 *)puVar2;
    iVar1 = *param_1;
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)puVar2 + 2);
    iVar1 = ((((iVar1 - local_11) * 0x834) / (local_19 + -2) + 900) / 300) * 300;
    if (iVar1 < 900) goto LAB_00407002;
  }
  if (3000 < iVar1) {
    iVar1 = 3000;
  }
LAB_00407029:
  FUN_00404430(iVar1);
  return;
}


// ==== FUN_00407040 @ 00407040 size=153

void FUN_00407040(int *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 local_40;
  int local_19;
  int local_11;
  
  if (param_2 == 0x40) {
    DAT_0044924c = DAT_0044924c + 1;
  }
  else {
    if (param_2 == 0x41) {
      DAT_0044924c = DAT_0044924c - 1 & ((int)(DAT_0044924c - 1) < 0) - 1;
      goto LAB_004070c2;
    }
    if (param_2 != 0x42) goto LAB_004070c2;
    puVar3 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + 0x103e);
    puVar4 = &local_40;
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
    iVar2 = *param_1;
    *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
    uVar1 = ((iVar2 - local_11) * 100) / (local_19 + -2);
    DAT_0044924c = uVar1 & ((int)uVar1 < 0) - 1;
  }
  if (100 < (int)DAT_0044924c) {
    DAT_0044924c = 100;
  }
LAB_004070c2:
  FUN_00403530(DAT_004495b0,DAT_0044924c);
  return;
}


// ==== FUN_004070e0 @ 004070e0 size=26

void __thiscall FUN_004070e0(void *this,undefined4 param_1)

{
  FUN_00407100((int)this);
  *(undefined4 *)((int)this + 4) = param_1;
  FUN_004071a0((int)this);
  return;
}


// ==== FUN_00407100 @ 00407100 size=121

void __fastcall FUN_00407100(int param_1)

{
  int iVar1;
  
  iVar1 = param_1;
  switch(*(undefined4 *)(param_1 + 4)) {
  case 0:
    param_1 = 0x35;
    iVar1 = 0x38;
    break;
  case 1:
    param_1 = 0x3d;
    iVar1 = 0x44;
    break;
  case 2:
    param_1 = 0x39;
    iVar1 = 0x3a;
    break;
  case 3:
    param_1 = 0x3b;
    iVar1 = 0x3c;
    break;
  case 4:
    param_1 = 0x45;
    iVar1 = 0x45;
    break;
  case 5:
    param_1 = 0x46;
    iVar1 = 0x46;
  }
  for (; param_1 <= iVar1; param_1 = param_1 + 1) {
    FUN_0042adf0(DAT_00449590,param_1,4,1);
  }
  return;
}


// ==== FUN_004071a0 @ 004071a0 size=159

void __fastcall FUN_004071a0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1;
  iVar2 = param_1;
  switch(*(undefined4 *)(param_1 + 4)) {
  case 0:
    iVar1 = 0x35;
    iVar2 = 0x38;
    break;
  case 1:
    iVar1 = 0x3d;
    iVar2 = 0x44;
    break;
  case 2:
    iVar1 = 0x39;
    iVar2 = 0x3a;
    break;
  case 3:
    iVar1 = 0x3b;
    iVar2 = 0x3c;
    break;
  case 4:
    iVar1 = 0x45;
    iVar2 = 0x45;
    break;
  case 5:
    iVar1 = 0x46;
    iVar2 = 0x46;
  }
  for (; iVar1 <= iVar2; iVar1 = iVar1 + 1) {
    FUN_0042adf0(DAT_00449590,iVar1,4,0);
  }
  if ((*(int *)(param_1 + 4) == 1) && (DAT_00449224 != 0)) {
    FUN_0042adf0(DAT_00449590,0x43,3,2);
  }
  return;
}


// ==== FUN_00407260 @ 00407260 size=172

undefined4 __thiscall FUN_00407260(void *this,int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  
  if (*(int *)((int)this + 0x30) != 0) {
    piVar2 = param_1;
    piVar4 = param_1;
    switch(*(undefined4 *)((int)this + 4)) {
    case 0:
      piVar2 = (int *)0xd1;
      piVar4 = (int *)0xd2;
      break;
    case 1:
      piVar2 = (int *)0xdb;
      piVar4 = (int *)0xdc;
      break;
    case 2:
    case 3:
      piVar2 = (int *)0xd6;
      piVar4 = (int *)0xd7;
      break;
    case 4:
      piVar2 = (int *)0xe1;
      piVar4 = (int *)0xe2;
      break;
    case 5:
      piVar2 = (int *)0xe6;
      piVar4 = (int *)0xe7;
    }
    iVar1 = *DAT_004495c0;
    iVar3 = (int)*(short *)(iVar1 + (int)piVar2 * 4);
    if ((iVar3 <= *param_1) && (*param_1 <= *(short *)(iVar1 + (int)piVar4 * 4) + iVar3)) {
      iVar3 = (int)*(short *)(iVar1 + 2 + (int)piVar2 * 4);
      if ((iVar3 <= param_1[1]) && (param_1[1] <= *(short *)(iVar1 + 2 + (int)piVar4 * 4) + iVar3))
      {
        return 1;
      }
    }
  }
  return 0;
}


// ==== FUN_00407330 @ 00407330 size=146

undefined4 __fastcall FUN_00407330(int param_1)

{
  int iVar1;
  
  *(undefined4 *)(param_1 + 0x28) = DAT_004491e4;
  switch(DAT_00449208) {
  case 0:
    iVar1 = (-(uint)(DAT_0044920c != 0x3e) & 0xfffffffe) + 0xc;
    goto LAB_004073ab;
  case 1:
    *(uint *)(param_1 + 0x28) = (-(uint)(DAT_0044920c != 0x3f) & 0xfffffffe) + 0xe;
    break;
  case 3:
    iVar1 = (-(uint)(DAT_0044920c != 2) & 6) + 8;
LAB_004073ab:
    *(int *)(param_1 + 0x28) = iVar1;
    break;
  case 5:
    if (DAT_0044920c != 4) {
      *(undefined4 *)(param_1 + 0x28) = 8;
    }
    break;
  case 6:
    if (DAT_0044920c == 0x3d) {
      *(undefined4 *)(param_1 + 0x28) = 10;
    }
  }
  if (*(int *)(param_1 + 0x28) != 7) {
    *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x28);
    return 1;
  }
  return 0;
}


// ==== FUN_004073e0 @ 004073e0 size=5114

void __fastcall FUN_004073e0(int *param_1)

{
  short sVar1;
  short sVar2;
  undefined3 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  undefined4 *puVar11;
  int *piVar12;
  undefined4 *puVar13;
  bool bVar14;
  int *piVar15;
  byte in_stack_ffffff81;
  char in_stack_ffffff82;
  undefined4 uVar16;
  int in_stack_ffffffa4;
  int iVar17;
  char *pcVar18;
  undefined1 in_stack_ffffffa8;
  undefined1 uVar19;
  undefined2 in_stack_ffffffa9;
  int in_stack_ffffffab;
  int iStack_51;
  int iStack_4d;
  undefined1 uStack_49;
  undefined4 local_40;
  int iStack_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int aiStack_29 [4];
  int local_19;
  int local_15;
  int local_11;
  int local_d;
  
  if (param_1[0xc] == 0) {
switchD_004073ef_default:
    return;
  }
  switch(param_1[1]) {
  case 0:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x34c),*(short *)(iVar6 + 0x344) + iVar9,
                 *(short *)(iVar6 + 0x346) + iVar8,0x20);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x149) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x148);
    }
    FUN_004381e5(&DAT_00448b7c,(byte *)s_<C_5>_s_0044423c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x354);
    sVar2 = *(short *)(iVar6 + 0x350);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[2],3);
    FUN_0042bb30(DAT_00448fb0,param_1[2],&DAT_00448b7c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x352) + 1 + iVar8 + (*(short *)(iVar6 + 0x356) - iVar4) / 2,
                 (int)*(short *)(iVar6 + 0x348),0x84,0);
    iStack_4d._1_3_ = 0xd0b;
    uStack_49 = 0;
    iVar6 = 0x149;
    do {
      puVar11 = (undefined4 *)
                (*(int *)((int)DAT_00449590 + 0x220c) + CONCAT13(uStack_49,iStack_4d._1_3_));
      puVar13 = &local_40;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((char)(local_40 >> 0x10) == '\0') {
        cVar7 = (char)(local_40 >> 8);
        if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff]
                       ,local_11 + iVar9,local_d + iVar8,0);
        }
        if (cVar7 == '\0') {
          if (iVar6 < *(int *)(DAT_004495b4 + 0x10)) {
            pcVar18 = s_<C_6>_s_00444234;
          }
          else {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar6
                        );
            pcVar18 = s_<C_6>_s_00444234;
          }
        }
        else {
          if (*(int *)(DAT_004495b4 + 0x10) <= iVar6) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar6
                        );
          }
          pcVar18 = s_<C_7>_s_0044422c;
        }
        FUN_004381e5(&DAT_00448b7c,(byte *)pcVar18);
        iVar4 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
        FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_00448b7c,
                     local_19 / 2 + local_11 + (uint)(cVar7 == '\x02') + iVar9,
                     (local_15 - iVar4) / 2 + local_d + (uint)(cVar7 == '\x02') + iVar8,local_19,
                     0x84,0);
      }
      iVar4 = CONCAT13(uStack_49,iStack_4d._1_3_) + 0x3f;
      iStack_4d._1_3_ = (undefined3)iVar4;
      uStack_49 = (undefined1)((uint)iVar4 >> 0x18);
      iVar4 = iVar6 + -0x113;
      iVar6 = iVar6 + 1;
    } while (iVar4 < 0x39);
    return;
  case 1:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x374),*(short *)(iVar6 + 0x36c) + iVar9,
                 *(short *)(iVar6 + 0x36e) + iVar8,0x20);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x152) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x151);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_5>_s_0044423c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x37c);
    sVar2 = *(short *)(iVar6 + 0x378);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[3],3);
    FUN_0042bb30(DAT_00448fb0,param_1[3],&DAT_00448e1c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x37a) + 1 + iVar8 + (*(short *)(iVar6 + 0x37e) - iVar4) / 2,
                 (int)*(short *)(iVar6 + 0x370),0x84,0);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x153) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x152);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    piVar10 = param_1;
    iVar6 = FUN_0042d140(DAT_00448fb0,param_1[8],3);
    FUN_0042bb30(DAT_00448fb0,param_1[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,((iStack_4d + iVar8) - iVar6) - 1,
                 (int)*(short *)(*DAT_004495c0 + 0x370),0x84,0);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x154) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x153);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_d_s_00444280);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    iVar6 = *DAT_004495c0;
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    sVar1 = *(short *)(iVar6 + 0x370);
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    FUN_0042bb30(DAT_00448fb0,piVar10[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,in_stack_ffffffab + iStack_4d + 1 + iVar8,(int)sVar1,0x84,0);
    iVar6 = 0xf03;
    do {
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
      puVar13 = (undefined4 *)&stack0xffffff80;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((in_stack_ffffff82 == '\0') && ((in_stack_ffffff81 == 1 || (in_stack_ffffff81 == 2)))) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(&stack0xffffff97 +
                             (CONCAT11(in_stack_ffffff82,in_stack_ffffff81) & 0xff) * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      iVar6 = iVar6 + 0x3f;
    } while (iVar6 < 0xf43);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    local_40 = iStack_51 + 1 + iVar9;
    iStack_3c = iStack_4d + 1 + iVar8;
    local_34 = iStack_3c + -2 + in_stack_ffffffab;
    local_38 = ((DAT_00449214 + -900) *
               (CONCAT22(in_stack_ffffffa9,
                         CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) + -2))
               / 0x834 + local_40;
    if (local_38 != local_40 && -1 < (int)(local_38 - local_40)) {
      FUN_0042ece0(DAT_0044b9fc,0x651d,&local_40);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x155) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x154);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    piVar15 = piVar10;
    iVar6 = FUN_0042d140(DAT_00448fb0,piVar10[8],3);
    FUN_0042bb30(DAT_00448fb0,piVar10[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,((iStack_4d + iVar8) - iVar6) - 1,
                 (int)*(short *)(*DAT_004495c0 + 0x370),0x84,0);
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_d___00444274);
    iVar6 = *DAT_004495c0;
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    sVar1 = *(short *)(iVar6 + 0x370);
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    FUN_0042bb30(DAT_00448fb0,piVar15[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,in_stack_ffffffab + iStack_4d + 1 + iVar8,(int)sVar1,0x84,0);
    iVar6 = 0xfc0;
    do {
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
      puVar13 = (undefined4 *)&stack0xffffff80;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((in_stack_ffffff82 == '\0') && ((in_stack_ffffff81 == 1 || (in_stack_ffffff81 == 2)))) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(&stack0xffffff97 +
                             (CONCAT11(in_stack_ffffff82,in_stack_ffffff81) & 0xff) * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      iVar6 = iVar6 + 0x3f;
    } while (iVar6 < 0x1000);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    local_40 = iStack_51 + 1 + iVar9;
    iStack_3c = iStack_4d + 1 + iVar8;
    local_34 = iStack_3c + -2 + in_stack_ffffffab;
    local_38 = ((CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) + -2)
               * DAT_0044924c) / 100 + local_40;
    if (local_38 != local_40 && -1 < (int)(local_38 - local_40)) {
      FUN_0042ece0(DAT_0044b9fc,0x651d,&local_40);
    }
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x107d);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    if (in_stack_ffffff82 == '\0') {
      piVar10 = (int *)(DAT_004495c4 + 0x300);
      piVar12 = &local_30;
      for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
        *piVar12 = *piVar10;
        piVar10 = piVar10 + 1;
        piVar12 = piVar12 + 1;
      }
      iVar6 = FUN_0042ab60(DAT_00449590,local_30,local_2c);
      if (in_stack_ffffff81 == 2) {
        if (iVar6 != 0x43) {
          iVar6 = *(int *)(*DAT_004495c0 + 0x380) + 1;
        }
        else {
          iVar6 = *(int *)(*DAT_004495c0 + 0x380) + 2;
        }
      }
      else {
        if (iVar6 != 0x43) goto LAB_00407db5;
        iVar6 = *(int *)(*DAT_004495c0 + 0x380);
      }
      if (iVar6 != -1) {
        FUN_0042f020(DAT_0044b9fc,iVar6,iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
    }
LAB_00407db5:
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x107d);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    iVar6 = CONCAT22(in_stack_ffffffa9,
                     CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18)));
    if (*(int *)(DAT_004495b4 + 0x10) < 0x156) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x155);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    FUN_0042bb30(DAT_00448fb0,piVar15[8],&DAT_00448e1c,iVar6 + iStack_51 + 2 + iVar9,
                 iStack_4d + 2 + iVar8,(int)*(short *)(*DAT_004495c0 + 0x370),0x24,0);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x10bc);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18), iVar6 != 0;
        iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    if (in_stack_ffffff82 == '\0') {
      bVar14 = in_stack_ffffff81 == 2;
      if ((in_stack_ffffff81 == 1) || (in_stack_ffffff81 == 2)) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(&stack0xffffff97 + (uint)in_stack_ffffff81 * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      if (in_stack_ffffff81 == 0) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0x157) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x156);
          pcVar18 = s_<C_6>_s_00444234;
        }
        else {
          pcVar18 = s_<C_6>_s_00444234;
        }
      }
      else {
        if (*(int *)(DAT_004495b4 + 0x10) < 0x157) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x156);
        }
        pcVar18 = s_<C_7>_s_0044422c;
      }
      FUN_004381e5(&DAT_00448e1c,(byte *)pcVar18);
      iVar4 = FUN_0042d140(DAT_00448fb0,piVar15[7],3);
      iVar6 = CONCAT22(in_stack_ffffffa9,CONCAT11(in_stack_ffffffa8,uVar19));
      FUN_0042bb30(DAT_00448fb0,piVar15[7],&DAT_00448e1c,
                   iVar6 / 2 + (uint)bVar14 + iStack_51 + iVar9,
                   (in_stack_ffffffab - iVar4) / 2 + (uint)bVar14 + iStack_4d + iVar8,iVar6,0x84,0);
    }
    return;
  case 2:
  case 3:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x360),*(short *)(iVar6 + 0x358) + iVar9,
                 *(short *)(iVar6 + 0x35a) + iVar8,0x20);
    if (param_1[1] == 2) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x14e) {
        uVar16 = 0x14d;
LAB_0040806a:
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar16);
      }
    }
    else {
      if (param_1[1] != 3) goto LAB_0040809d;
      if (*(int *)(DAT_004495b4 + 0x10) < 0x14f) {
        uVar16 = 0x14e;
        goto LAB_0040806a;
      }
    }
    FUN_004381e5(&DAT_00448b3c,(byte *)s_<C_5>_s_0044423c);
LAB_0040809d:
    sVar1 = *(short *)(*DAT_004495c0 + 0x368);
    sVar2 = *(short *)(*DAT_004495c0 + 0x364);
    iVar6 = *DAT_004495c0;
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[4],3);
    FUN_0042bb30(DAT_00448fb0,param_1[4],&DAT_00448b3c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x366) + 1 +
                 iVar8 + ((int)*(short *)(iVar6 + 0x36a) + iVar4 * -2) / 2,
                 *(short *)(iVar6 + 0x368) + -0xc,0x84,0);
    if (param_1[1] == 2) {
      in_stack_ffffffa4 = 0x39;
      iStack_4d = 0x3a00;
      uStack_49 = 0;
    }
    else if (param_1[1] == 3) {
      iStack_4d = 0x3c00;
      uStack_49 = 0;
      in_stack_ffffffa4 = 0x3b;
    }
    uVar3 = (undefined3)in_stack_ffffffa4;
    uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18);
    if (in_stack_ffffffa4 <= CONCAT13(uStack_49,iStack_4d._1_3_)) {
      iVar6 = in_stack_ffffffa4 * 0x3f;
      iStack_51._1_3_ = (undefined3)iVar6;
      iStack_4d._0_1_ = (undefined1)((uint)iVar6 >> 0x18);
      iVar4 = in_stack_ffffffa4;
      iVar17 = in_stack_ffffffa4;
      do {
        puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
        puVar13 = &local_40;
        for (iVar5 = 0xf; iVar5 != 0; iVar5 = iVar5 + -1) {
          *puVar13 = *puVar11;
          puVar11 = puVar11 + 1;
          puVar13 = puVar13 + 1;
        }
        *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
        *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
        if ((char)(local_40 >> 0x10) == '\0') {
          cVar7 = (char)(local_40 >> 8);
          if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
            iVar4 = iVar17;
            FUN_0042f020(DAT_0044b9fc,
                         ((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff],
                         local_11 + iVar9,local_d + iVar8,0x20);
            in_stack_ffffffa4 = CONCAT13(uVar19,uVar3);
            iVar17 = iVar4;
          }
          if (cVar7 == '\0') {
            iVar6 = (in_stack_ffffffa4 - iVar4) + 0x14f;
            if (iVar6 < *(int *)(DAT_004495b4 + 0x10)) {
              pcVar18 = s_<C_6>_s_00444234;
              iVar4 = iVar17;
            }
            else {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar6);
              pcVar18 = s_<C_6>_s_00444234;
              iVar4 = iVar17;
            }
          }
          else {
            iVar6 = (in_stack_ffffffa4 - iVar4) + 0x14f;
            iVar4 = iVar17;
            if (*(int *)(DAT_004495b4 + 0x10) <= iVar6) {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar6);
              iVar4 = iVar17;
            }
            pcVar18 = s_<C_7>_s_0044422c;
          }
          FUN_004381e5(&DAT_00448b3c,(byte *)pcVar18);
          iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
          FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_00448b3c,
                       local_19 / 2 + local_11 + (uint)(cVar7 == '\x02') + iVar9,
                       (local_15 - iVar6) / 2 + local_d + (uint)(cVar7 == '\x02') + iVar8,local_19,
                       0x84,0);
          in_stack_ffffffa4 = CONCAT13(uVar19,uVar3);
          iVar17 = iVar4;
        }
        in_stack_ffffffa4 = in_stack_ffffffa4 + 1;
        iVar6 = CONCAT13((undefined1)iStack_4d,iStack_51._1_3_) + 0x3f;
        uVar3 = (undefined3)in_stack_ffffffa4;
        uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18);
        iStack_51._1_3_ = (undefined3)iVar6;
        iStack_4d._0_1_ = (undefined1)((uint)iVar6 >> 0x18);
      } while (in_stack_ffffffa4 <= CONCAT13(uStack_49,iStack_4d._1_3_));
    }
    return;
  case 4:
    break;
  case 5:
    if (*param_1 != 0) {
      iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
      iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
      FUN_0042ee50(DAT_0044b9fc,*param_1,(int *)0x0,*(short *)(*DAT_004495c0 + 0x398) + iVar9,
                   *(short *)(*DAT_004495c0 + 0x39a) + iVar8,0x20);
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x113a);
      puVar13 = &local_40;
      for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      cVar7 = (char)(local_40 >> 8);
      if ((char)(local_40 >> 0x10) == '\0') {
        bVar14 = cVar7 == '\x02';
        if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff]
                       ,local_11 + iVar9,local_d + iVar8,0x20);
          cVar7 = (char)(local_40 >> 8);
        }
        if (cVar7 == '\0') {
          if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176
                        );
            pcVar18 = s_<C_6>_s_00444234;
          }
          else {
            pcVar18 = s_<C_6>_s_00444234;
          }
        }
        else {
          if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176
                        );
          }
          pcVar18 = s_<C_7>_s_0044422c;
        }
        FUN_004381e5(&DAT_004489fc,(byte *)pcVar18);
        iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
        FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004489fc,
                     local_19 / 2 + local_11 + (uint)bVar14 + iVar9,
                     (local_15 - iVar6) / 2 + local_d + (uint)bVar14 + iVar8,local_19,0x84,0);
      }
    }
    return;
  default:
    goto switchD_004073ef_default;
  }
  iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
  iVar6 = *DAT_004495c0;
  iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
  FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x38c),*(short *)(iVar6 + 900) + iVar9,
               *(short *)(iVar6 + 0x386) + iVar8,0x20);
  switch(param_1[10]) {
  case 8:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x158) {
      uVar19 = 0x57;
LAB_0040842e:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                   (uint)CONCAT21(1,uVar19));
    }
    break;
  default:
    goto switchD_004083a8_caseD_9;
  case 10:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x159) {
      uVar19 = 0x58;
      goto LAB_0040842e;
    }
    break;
  case 0xc:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x15a) {
      uVar19 = 0x59;
      goto LAB_0040842e;
    }
    break;
  case 0xe:
    if (DAT_0044920c == 0x41) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15c) {
        uVar19 = 0x5b;
        goto LAB_0040842e;
      }
    }
    else if (*(int *)(DAT_004495b4 + 0x10) < 0x15b) {
      uVar19 = 0x5a;
      goto LAB_0040842e;
    }
  }
  FUN_004381e5(&DAT_004489bc,(byte *)s_<C_5>_s_0044423c);
switchD_004083a8_caseD_9:
  iVar6 = *DAT_004495c0;
  sVar1 = *(short *)(*DAT_004495c0 + 0x394);
  sVar2 = *(short *)(*DAT_004495c0 + 0x390);
  iVar4 = FUN_0042d140(DAT_00448fb0,param_1[4],3);
  FUN_0042bb30(DAT_00448fb0,param_1[4],&DAT_004489bc,(int)sVar2 + iVar9 + (int)sVar1 / 2,
               *(short *)(iVar6 + 0x392) + 1 +
               iVar8 + ((int)*(short *)(iVar6 + 0x396) + iVar4 * -2) / 2,
               *(short *)(iVar6 + 0x394) + -0xc,0x84,0);
  puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x10fb);
  puVar13 = &local_40;
  for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar13 = *puVar11;
    puVar11 = puVar11 + 1;
    puVar13 = puVar13 + 1;
  }
  *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
  *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
  cVar7 = (char)(local_40 >> 8);
  if ((char)(local_40 >> 0x10) == '\0') {
    bVar14 = cVar7 == '\x02';
    if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
      FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff],
                   local_11 + iVar9,local_d + iVar8,0x20);
      cVar7 = (char)(local_40 >> 8);
    }
    if (cVar7 == '\0') {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15d) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15c);
        pcVar18 = s_<C_6>_s_00444234;
      }
      else {
        pcVar18 = s_<C_6>_s_00444234;
      }
    }
    else {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15d) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15c);
      }
      pcVar18 = s_<C_7>_s_0044422c;
    }
    FUN_004381e5(&DAT_004489bc,(byte *)pcVar18);
    iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
    FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004489bc,
                 local_19 / 2 + local_11 + (uint)bVar14 + iVar9,
                 (local_15 - iVar6) / 2 + local_d + (uint)bVar14 + iVar8,local_19,0x84,0);
  }
  return;
}


// ==== FUN_00408840 @ 00408840 size=1953

undefined4 __fastcall FUN_00408840(int *param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  int local_7c;
  int local_74;
  undefined4 local_58 [4];
  int local_48;
  undefined4 local_40;
  int local_19;
  int local_15;
  int local_11;
  int local_d;
  
  if (*param_1 != 0) {
    return 1;
  }
  iVar3 = FUN_0042d6e0(DAT_0044b9fc,(int)*(short *)(*DAT_004495c0 + 0x39c),
                       (int)*(short *)(*DAT_004495c0 + 0x39e),1,-1);
  *param_1 = iVar3;
  if (iVar3 != 0) {
    FUN_0042d8c0(DAT_0044b9fc,iVar3);
    iVar6 = -(int)*(short *)(*DAT_004495c0 + 0x398);
    iVar3 = -(int)*(short *)(*DAT_004495c0 + 0x39a);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[9],3);
    iVar5 = FUN_0042d140(DAT_00448fb0,param_1[6],3);
    iVar8 = 0;
    do {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x3a0) + iVar8,
                   ((int)*(short *)(*DAT_004495c0 + 0x39c) / 3) * iVar8,0,0);
      iVar8 = iVar8 + 1;
    } while (iVar8 < 3);
    iVar8 = *DAT_004495c0;
    iVar11 = *(short *)(iVar8 + 0x3a4) + iVar6;
    uVar9 = *(short *)(iVar8 + 0x3a6) + iVar3;
    sVar1 = *(short *)(iVar8 + 0x3ac);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x160) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15f);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar11,uVar9,(int)sVar1,0x24,0);
    local_74 = 0;
    local_7c = 0xb18;
    sVar2 = *(short *)(*DAT_004495c0 + 0x3dc);
    iVar8 = iVar4 / 2;
    uVar9 = uVar9 + ((iVar5 - iVar8) - iVar4);
    iVar7 = (int)sVar1 + (-2 - sVar2);
    iVar12 = 0x163;
    do {
      FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar7);
      FUN_0042cf40(DAT_00448fb0,local_58);
      uVar9 = uVar9 + local_48 * iVar4 + iVar8;
      FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x3e0) + local_74,iVar11,uVar9 + 2,0x20);
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar12 + 1) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                     iVar12 + 1);
      }
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar12) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar12);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_<C_13>_s_004442ac);
      FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar11 + 2 + (int)sVar2,uVar9,iVar7,0x124,0
                  );
      local_7c = local_7c + 0x10;
      local_74 = local_74 + 1;
      iVar12 = iVar12 + 2;
    } while (local_7c < 0xb68);
    iVar11 = *DAT_004495c0;
    iVar12 = (int)*(short *)(iVar11 + 0x3b0);
    iVar7 = *(short *)(iVar11 + 0x3a8) + iVar6;
    uVar9 = *(short *)(iVar11 + 0x3aa) + iVar3;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x161) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x160);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + iVar5;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x16f) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16e);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x16e) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16d);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s__s_004442a0);
    FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
    FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
    FUN_0042cf40(DAT_00448fb0,local_58);
    uVar9 = uVar9 + local_48 * iVar4 + iVar8;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x162) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x161);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + iVar5;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x171) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x170);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x170) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16f);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s__s_004442a0);
    FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
    FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
    FUN_0042cf40(DAT_00448fb0,local_58);
    uVar9 = uVar9 + local_48 * iVar4 + iVar8;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x163) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x162);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + (iVar5 - iVar4);
    iVar5 = 0x171;
    do {
      FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
      FUN_0042cf40(DAT_00448fb0,local_58);
      uVar9 = uVar9 + local_48 * iVar4;
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar5) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar5);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s_00444294);
      FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
      iVar8 = iVar5 + -0x170;
      iVar5 = iVar5 + 1;
    } while (iVar8 < 4);
    puVar10 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + 0x113a);
    puVar13 = &local_40;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar13 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar10;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar10 + 2);
    if (local_40._2_1_ == '\0') {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_6>_s_00444234);
      iVar4 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
      FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004485bc,local_19 / 2 + local_11 + iVar6,
                   (local_15 - iVar4) / 2 + local_d + iVar3,local_19,0x84,0);
    }
    return 1;
  }
  return 0;
}


// ==== FUN_00408ff0 @ 00408ff0 size=16

void * __fastcall FUN_00408ff0(void *param_1)

{
  FUN_00409000(param_1,0,0);
  return param_1;
}


// ==== FUN_00409000 @ 00409000 size=83

void __thiscall FUN_00409000(void *this,undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)this;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)((int)this + 0x48);
  for (iVar1 = 0x78; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined4 *)((int)this + 0x228) = 0;
  *(undefined4 *)((int)this + 0x40) = param_1;
  *(undefined4 *)((int)this + 0x28) = 0;
  *(undefined4 *)((int)this + 0x2c) = 0;
  *(undefined4 *)((int)this + 0x30) = 0;
  *(undefined4 *)((int)this + 0x34) = 0;
  *(undefined4 *)((int)this + 0x38) = 0;
  *(undefined4 *)((int)this + 0x3c) = 4;
  *(undefined4 *)((int)this + 0x44) = param_2;
  *(undefined2 *)((int)this + 0x22c) = 0;
  *(undefined4 *)((int)this + 0x230) = 0;
  return;
}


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


// ==== FUN_00409a60 @ 00409a60 size=85

void __fastcall FUN_00409a60(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (*(int *)(param_1 + 0x230) != 0) {
    *(undefined4 *)(param_1 + 0x230) = 0;
    FUN_0042adf0(DAT_00449590,0x28,4,1);
    if (0 < *(int *)(param_1 + 0x228)) {
      piVar1 = (int *)(param_1 + 0x6c);
      do {
        FUN_0042adf0(DAT_00449590,*piVar1,4,1);
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 10;
      } while (iVar2 < *(int *)(param_1 + 0x228));
    }
  }
  return;
}


