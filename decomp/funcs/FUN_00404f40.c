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


