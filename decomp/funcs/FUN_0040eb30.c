// ==== FUN_0040eb30 @ 0040eb30 size=1841


undefined4 FUN_0040eb30(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  int iVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_004410f1;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  puVar1 = FUN_00429480(&DAT_00449350,0x15e6c,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb3);
  local_4 = 0;
  if (puVar1 == (undefined4 *)0x0) {
    DAT_0044b9fc = (int *)0x0;
  }
  else {
    DAT_0044b9fc = FUN_0042d260(puVar1);
  }
  local_4 = 0xffffffff;
  if (DAT_0044b9fc != (int *)0x0) {
    puVar1 = FUN_00429480(&DAT_00449350,0x2806c,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb4);
    local_4 = 1;
    if (puVar1 == (undefined4 *)0x0) {
      DAT_00448fb0 = (undefined4 *)0x0;
    }
    else {
      DAT_00448fb0 = FUN_0042b6f0(puVar1);
    }
    local_4 = 0xffffffff;
    if (DAT_00448fb0 != (undefined4 *)0x0) {
      puVar1 = FUN_00429480(&DAT_00449350,0x340,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb5);
      local_4 = 2;
      if (puVar1 == (undefined4 *)0x0) {
        DAT_004495c4 = (undefined4 *)0x0;
      }
      else {
        DAT_004495c4 = FUN_00437d30(puVar1);
      }
      local_4 = 0xffffffff;
      if (DAT_004495c4 != (undefined4 *)0x0) {
        puVar1 = FUN_00429480(&DAT_00449350,0x3a0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb6);
        local_4 = 3;
        if (puVar1 == (undefined4 *)0x0) {
          DAT_00449594 = (undefined4 *)0x0;
        }
        else {
          DAT_00449594 = FUN_00437990(puVar1);
        }
        local_4 = 0xffffffff;
        if (DAT_00449594 != (undefined4 *)0x0) {
          puVar2 = FUN_00429480(&DAT_00449350,0x28,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb7);
          local_4 = 4;
          if (puVar2 == (uint *)0x0) {
            DAT_0044ba00 = (uint *)0x0;
          }
          else {
            DAT_0044ba00 = FUN_0042b5e0(puVar2);
          }
          local_4 = 0xffffffff;
          if (DAT_0044ba00 != (uint *)0x0) {
            puVar1 = FUN_00429480(&DAT_00449350,0x40fb0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xb8
                                 );
            local_4 = 5;
            if (puVar1 == (undefined4 *)0x0) {
              DAT_0044959c = (void *)0x0;
            }
            else {
              DAT_0044959c = (void *)FUN_00431630((int)puVar1);
            }
            local_4 = 0xffffffff;
            if (DAT_0044959c != (void *)0x0) {
              puVar1 = FUN_00429480(&DAT_00449350,0x142c,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,
                                    0xb9);
              local_4 = 6;
              if (puVar1 == (undefined4 *)0x0) {
                DAT_004495ac = (void *)0x0;
              }
              else {
                DAT_004495ac = FUN_00437860(puVar1);
              }
              local_4 = 0xffffffff;
              if (DAT_004495ac != (void *)0x0) {
                puVar1 = FUN_00429480(&DAT_00449350,8,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xba);
                local_4 = 7;
                if (puVar1 == (undefined4 *)0x0) {
                  DAT_004495c0 = 0;
                }
                else {
                  DAT_004495c0 = FUN_0042a040(puVar1);
                }
                local_4 = 0xffffffff;
                if (DAT_004495c0 != 0) {
                  puVar1 = FUN_00429480(&DAT_00449350,0x2224,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8
                                        ,0xbb);
                  local_4 = 8;
                  if (puVar1 == (undefined4 *)0x0) {
                    DAT_00449590 = (undefined4 *)0x0;
                  }
                  else {
                    DAT_00449590 = FUN_0042a210(puVar1);
                  }
                  local_4 = 0xffffffff;
                  if (DAT_00449590 != (undefined4 *)0x0) {
                    puVar1 = FUN_00429480(&DAT_00449350,0x14,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8
                                          ,0xbc);
                    local_4 = 9;
                    if (puVar1 == (undefined4 *)0x0) {
                      DAT_004495b4 = 0;
                    }
                    else {
                      DAT_004495b4 = FUN_0042b0a0(puVar1);
                    }
                    local_4 = 0xffffffff;
                    if (DAT_004495b4 != 0) {
                      puVar1 = FUN_00429480(&DAT_00449350,0x306f4,
                                            s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xbd);
                      local_4 = 10;
                      if (puVar1 == (undefined4 *)0x0) {
                        DAT_004495b8 = (undefined4 *)0x0;
                      }
                      else {
                        DAT_004495b8 = FUN_004251e0(puVar1);
                      }
                      local_4 = 0xffffffff;
                      if (DAT_004495b8 != (undefined4 *)0x0) {
                        puVar1 = FUN_00429480(&DAT_00449350,0x2001c,
                                              s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xbe);
                        local_4 = 0xb;
                        if (puVar1 == (undefined4 *)0x0) {
                          DAT_00449598 = 0;
                        }
                        else {
                          DAT_00449598 = FUN_00422ac0(puVar1);
                        }
                        local_4 = 0xffffffff;
                        if (DAT_00449598 != 0) {
                          puVar1 = FUN_00429480(&DAT_00449350,0x4c,
                                                s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xbf);
                          local_4 = 0xc;
                          if (puVar1 == (undefined4 *)0x0) {
                            DAT_0044958c = (undefined4 *)0x0;
                          }
                          else {
                            DAT_0044958c = FUN_004237a0(puVar1);
                          }
                          local_4 = 0xffffffff;
                          if (DAT_0044958c != (undefined4 *)0x0) {
                            puVar1 = FUN_00429480(&DAT_00449350,0x88,
                                                  s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc0);
                            local_4 = 0xd;
                            if (puVar1 == (undefined4 *)0x0) {
                              DAT_004495bc = (undefined4 *)0x0;
                            }
                            else {
                              DAT_004495bc = FUN_00401000(puVar1);
                            }
                            local_4 = 0xffffffff;
                            if (DAT_004495bc != (undefined4 *)0x0) {
                              puVar1 = FUN_00429480(&DAT_00449350,0x2e8,
                                                    s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc1);
                              local_4 = 0xe;
                              if (puVar1 == (undefined4 *)0x0) {
                                DAT_00448fb4 = (undefined4 *)0x0;
                              }
                              else {
                                DAT_00448fb4 = FUN_00422420(puVar1);
                              }
                              local_4 = 0xffffffff;
                              if (DAT_00448fb4 != (undefined4 *)0x0) {
                                puVar1 = FUN_00429480(&DAT_00449350,0x1064,
                                                      s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc2);
                                local_4 = 0xf;
                                if (puVar1 == (undefined4 *)0x0) {
                                  DAT_0044b9f8 = (undefined4 *)0x0;
                                }
                                else {
                                  DAT_0044b9f8 = FUN_00422360(puVar1);
                                }
                                local_4 = 0xffffffff;
                                if (DAT_0044b9f8 != (undefined4 *)0x0) {
                                  puVar1 = FUN_00429480(&DAT_00449350,0x3c8,
                                                        s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc3
                                                       );
                                  local_4 = 0x10;
                                  if (puVar1 == (undefined4 *)0x0) {
                                    DAT_004495a4 = (undefined4 *)0x0;
                                  }
                                  else {
                                    DAT_004495a4 = FUN_0040a2d0(puVar1);
                                  }
                                  local_4 = 0xffffffff;
                                  if (DAT_004495a4 != (undefined4 *)0x0) {
                                    puVar1 = FUN_00429480(&DAT_00449350,0xa18,
                                                          s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,
                                                          0xc4);
                                    local_4 = 0x11;
                                    if (puVar1 == (undefined4 *)0x0) {
                                      DAT_004495a0 = 0;
                                    }
                                    else {
                                      DAT_004495a0 = FUN_0040ffb0(puVar1);
                                    }
                                    local_4 = 0xffffffff;
                                    if (DAT_004495a0 != 0) {
                                      puVar1 = FUN_00429480(&DAT_00449350,0x18,
                                                            s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,
                                                            0xc5);
                                      local_4 = 0x12;
                                      if (puVar1 == (undefined4 *)0x0) {
                                        DAT_004495a8 = 0;
                                      }
                                      else {
                                        DAT_004495a8 = FUN_00416a50(puVar1);
                                      }
                                      local_4 = 0xffffffff;
                                      if (DAT_004495a8 != 0) {
                                        puVar1 = FUN_00429480(&DAT_00449350,0x454,
                                                                                                                            
                                                  s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc6);
                                        local_4 = 0x13;
                                        if (puVar1 == (undefined4 *)0x0) {
                                          DAT_00449588 = (undefined4 *)0x0;
                                        }
                                        else {
                                          DAT_00449588 = FUN_004365e0(puVar1);
                                        }
                                        local_4 = 0xffffffff;
                                        if (DAT_00449588 != (undefined4 *)0x0) {
                                          puVar1 = FUN_00429480(&DAT_00449350,0x38,
                                                                                                                                
                                                  s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,199);
                                          local_4 = 0x14;
                                          if (puVar1 == (undefined4 *)0x0) {
                                            DAT_004495b0 = (int *)0x0;
                                          }
                                          else {
                                            DAT_004495b0 = (int *)FUN_00403210(puVar1);
                                          }
                                          local_4 = 0xffffffff;
                                          if (DAT_004495b0 != (int *)0x0) {
                                            puVar1 = FUN_00429480(&DAT_00449350,0x10,
                                                                                                                                    
                                                  s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,200);
                                            local_4 = 0x15;
                                            if (puVar1 == (undefined4 *)0x0) {
                                              DAT_004495cc = 0;
                                            }
                                            else {
                                              DAT_004495cc = FUN_00421390(puVar1);
                                            }
                                            local_4 = 0xffffffff;
                                            if (DAT_004495cc != 0) {
                                              puVar1 = FUN_00429480(&DAT_00449350,0x104,
                                                                                                                                        
                                                  s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xc9);
                                              local_4 = 0x16;
                                              if (puVar1 == (undefined4 *)0x0) {
                                                DAT_004495c8 = (undefined1 *)0x0;
                                              }
                                              else {
                                                DAT_004495c8 = FUN_004216f0((undefined1 *)puVar1);
                                              }
                                              local_4 = 0xffffffff;
                                              if (DAT_004495c8 != (undefined1 *)0x0) {
                                                iVar3 = FUN_0042d2b0(DAT_0044b9fc);
                                                if (iVar3 != 0) {
                                                  iVar3 = FUN_0042d370(DAT_0044b9fc,0x280,0x1e0);
                                                  if (iVar3 != 0) {
                                                    FUN_0042ece0(DAT_0044b9fc,0,0);
                                                    FUN_00403240(DAT_004495b0);
                                                    iVar3 = FUN_00437d70(DAT_004495c4,DAT_004491bc);
                                                    if (iVar3 != 0) {
                                                      FUN_00437e40(DAT_004495c4,0x140,0xf0);
                                                      iVar3 = FUN_004379c0(DAT_00449594);
                                                      if (iVar3 != 0) {
                                                        FUN_00437c40(DAT_00449594,1,0);
                                                        iVar3 = FUN_004316c0(DAT_0044959c);
                                                        if (iVar3 != 0) {
                                                          DAT_004491e4 = 1;
                                                          DAT_004491ec = 0;
                                                          DAT_004491f0 = 0;
                                                          ExceptionList = local_c;
                                                          return 1;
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
  ExceptionList = local_c;
  return 0;
}


