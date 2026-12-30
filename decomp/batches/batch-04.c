// ==== FUN_0040e7b0 @ 0040e7b0 size=16

void FUN_0040e7b0(void)

{
  FUN_00429400(&DAT_00449350,0x800000);
  return;
}


// ==== FUN_0040e7c0 @ 0040e7c0 size=12

void FUN_0040e7c0(void)

{
  FUN_00438bbd(0x40e7d0);
  return;
}


// ==== FUN_0040e7f0 @ 0040e7f0 size=10

void FUN_0040e7f0(void)

{
  FUN_00429e00((LPCRITICAL_SECTION)&DAT_004495d0);
  return;
}


// ==== FUN_0040e800 @ 0040e800 size=12

void FUN_0040e800(void)

{
  FUN_00438bbd(0x40e810);
  return;
}


// ==== FUN_0040e830 @ 0040e830 size=10

void FUN_0040e830(void)

{
  FUN_0040e8a0(&DAT_00449250);
  return;
}


// ==== FUN_0040e840 @ 0040e840 size=12

void FUN_0040e840(void)

{
  FUN_00438bbd(0x40e850);
  return;
}


// ==== FUN_0040e860 @ 0040e860 size=54

undefined4 FUN_0040e860(undefined4 param_1)

{
  uint uVar1;
  
  uVar1 = FUN_0040e8c0(&DAT_00449250,param_1,s_Big_Brother_Brasil_00444398,
                       s_Big_Brother_Brasil_00444398);
  if (uVar1 != 0) {
    FUN_0040f270();
  }
  FUN_0040fa10();
  return 0;
}


// ==== FUN_0040e8a0 @ 0040e8a0 size=21

undefined4 __fastcall FUN_0040e8a0(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_00448fb8;
  for (iVar1 = 0xa6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return param_1;
}


// ==== FUN_0040e8c0 @ 0040e8c0 size=322

uint __thiscall FUN_0040e8c0(void *this,undefined4 param_1,char *param_2,char *param_3)

{
  char cVar1;
  DWORD DVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  
  DAT_004491b8 = param_1;
  uVar3 = 0xffffffff;
  do {
    pcVar6 = param_2;
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar6 = param_2 + 1;
    cVar1 = *param_2;
    param_2 = pcVar6;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  pcVar6 = pcVar6 + -uVar3;
  pcVar7 = (char *)this;
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar3 = 0xffffffff;
  do {
    pcVar6 = param_3;
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar6 = param_3 + 1;
    cVar1 = *param_3;
    param_3 = pcVar6;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  pcVar6 = pcVar6 + -uVar3;
  pcVar7 = (char *)((int)this + 0x80);
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  DVar2 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)&DAT_00448fb8,0x100);
  if (DVar2 == 0) {
    DVar2 = GetLastError();
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x62,4,DVar2);
    return uVar3;
  }
  uVar3 = 0xffffffff;
  pcVar6 = (char *)&DAT_00448fb8;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  for (iVar5 = ~uVar3 - 2; (0 < iVar5 && (*(char *)((int)&DAT_00448fb8 + iVar5) != '\\'));
      iVar5 = iVar5 + -1) {
  }
  *(undefined1 *)((int)&DAT_00448fb8 + iVar5) = 0;
  FUN_004381e5(&DAT_004490b8,(byte *)s__s_BBB_DAT_004443ac);
  iVar5 = FUN_00423fe0();
  if (iVar5 == 0) {
    return 0;
  }
  iVar5 = FUN_0040ea10();
  if (iVar5 == 0) {
    return 0;
  }
  iVar5 = FUN_0040ead0((LPCSTR)this);
  if (iVar5 == 0) {
    return 0;
  }
  SetFocus(DAT_004491bc);
  ShowWindow(DAT_004491bc,1);
  UpdateWindow(DAT_004491bc);
  ShowCursor(0);
  iVar5 = FUN_0040eb30();
  return (uint)(iVar5 != 0);
}


// ==== FUN_0040ea10 @ 0040ea10 size=181

undefined4 FUN_0040ea10(void)

{
  ATOM AVar1;
  DWORD DVar2;
  undefined4 uVar3;
  int iVar4;
  WNDCLASSEXA *pWVar5;
  WNDCLASSEXA local_30;
  
  pWVar5 = &local_30;
  for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
    pWVar5->cbSize = 0;
    pWVar5 = (WNDCLASSEXA *)&pWVar5->style;
  }
  local_30.cbSize = 0x30;
  local_30.style = 3;
  local_30.lpfnWndProc = FUN_0040fe50;
  local_30.hInstance = DAT_004491b8;
  local_30.hIcon = LoadIconA(DAT_004491b8,(LPCSTR)0x96);
  local_30.hIconSm = LoadIconA(DAT_004491b8,(LPCSTR)0x97);
  local_30.hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);
  local_30.hbrBackground = (HBRUSH)GetStockObject(5);
  AVar1 = RegisterClassExA(&local_30);
  if (AVar1 == 0) {
    DVar2 = GetLastError();
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x9a,1,DVar2);
    return uVar3;
  }
  return 1;
}


// ==== FUN_0040ead0 @ 0040ead0 size=85

undefined4 __fastcall FUN_0040ead0(LPCSTR param_1)

{
  DWORD DVar1;
  undefined4 uVar2;
  
  DAT_004491bc = CreateWindowExA(8,param_1,param_1 + 0x80,0x90000000,0,0,0,0,(HWND)0x0,(HMENU)0x0,
                                 DAT_004491b8,param_1);
  if (DAT_004491bc == (HWND)0x0) {
    DVar1 = GetLastError();
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0xa9,2,DVar1);
    return uVar2;
  }
  return 1;
}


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


// ==== FUN_0040f270 @ 0040f270 size=88

void FUN_0040f270(void)

{
  BOOL BVar1;
  tagMSG local_1c;
  
  do {
    while (BVar1 = PeekMessageA(&local_1c,(HWND)0x0,0,0,1), BVar1 == 0) {
      FUN_0040f2d0();
    }
    TranslateMessage(&local_1c);
    DispatchMessageA(&local_1c);
  } while (local_1c.message != 0x12);
  return;
}


// ==== FUN_0040f2d0 @ 0040f2d0 size=303

void FUN_0040f2d0(void)

{
  int iVar1;
  
  switch(DAT_004491e4) {
  case 1:
    FUN_0040f440();
    return;
  case 2:
    iVar1 = FUN_0040f5b0();
    if (iVar1 != 0) {
      return;
    }
    break;
  case 3:
    FUN_0040ffc0((int)DAT_004495a0);
    DAT_004491e4 = 4;
    return;
  case 4:
    FUN_004109a0(DAT_004495a0);
    return;
  case 5:
    iVar1 = FUN_00403b90();
    if (iVar1 != 0) {
      DAT_004491e4 = 7;
      return;
    }
    break;
  case 6:
    iVar1 = FUN_00403e40();
    if (iVar1 != 0) {
      DAT_004491e4 = 7;
      return;
    }
    break;
  case 7:
    FUN_004040f0();
    return;
  case 8:
    FUN_00410050(DAT_004495a0);
    DAT_004491e4 = 9;
    return;
  case 9:
    FUN_00410a40(DAT_004495a0);
    return;
  case 10:
    FUN_00410360((int)DAT_004495a0);
    DAT_004491e4 = 0xb;
    return;
  case 0xb:
    FUN_00410ea0(DAT_004495a0);
    return;
  case 0xc:
    FUN_00410410((int)DAT_004495a0);
    DAT_004491e4 = 0xd;
    return;
  case 0xd:
    FUN_00411270(DAT_004495a0);
    return;
  case 0xe:
    FUN_00410530((int)DAT_004495a0);
    DAT_004491e4 = 0xf;
    return;
  case 0xf:
    FUN_004117a0(DAT_004495a0);
  default:
    return;
  }
  FUN_0040fe30();
  DAT_004491e4 = 0x10;
  return;
}


// ==== FUN_0040f440 @ 0040f440 size=362

void FUN_0040f440(void)

{
  int iVar1;
  char local_38 [8];
  undefined4 local_30 [2];
  int local_28;
  int local_20;
  
  if (DAT_004491ec == 0) {
    FUN_004381e5(&DAT_0044b7f4,(byte *)s__s_BBBINTRO_PAF_004443d8);
    DAT_004491f0 = (ushort *)FUN_004317a0(DAT_0044959c,&DAT_0044b7f4,0,-1);
    if (DAT_004491f0 == (ushort *)0x0) {
      DAT_004491e4 = 2;
      return;
    }
    iVar1 = FUN_00431d60(DAT_0044959c,(int)DAT_004491f0,1);
    DAT_004491ec = 2 - (uint)(iVar1 != 0);
  }
  else if (DAT_004491ec == 1) {
    FUN_00432400(DAT_0044959c,DAT_004491f0);
    if (DAT_004491c4 != 0) {
      FUN_00432150(DAT_0044959c,(int)DAT_004491f0,0,0x40,0x54);
    }
    iVar1 = FUN_004320a0(DAT_0044959c,(int)DAT_004491f0);
    if (iVar1 == 0) {
      DAT_004491ec = 2;
    }
    FUN_00437ea0(DAT_004495c4,local_30);
    if ((local_28 != 0) || (local_20 != 0)) {
      DAT_004491ec = 2;
    }
    FUN_00437cb0(DAT_00449594,0,(undefined4 *)local_38);
    if (local_38[0] != '\0') {
      DAT_004491ec = 2;
      return;
    }
  }
  else if (DAT_004491ec == 2) {
    if (DAT_004491f0 != (ushort *)0x0) {
      FUN_004320d0(DAT_0044959c,(int)DAT_004491f0,0);
      FUN_00431fd0(DAT_0044959c,(int)DAT_004491f0);
      FUN_00431ba0(DAT_0044959c);
      DAT_004491f0 = (ushort *)0x0;
    }
    DAT_004491e4 = 2;
    return;
  }
  return;
}


// ==== FUN_0040f5b0 @ 0040f5b0 size=1111

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0040f5b0(void)

{
  int *piVar1;
  char cVar2;
  void *pvVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  char *pcVar8;
  uint *puVar9;
  char *pcVar10;
  uint local_18c [69];
  char local_78 [32];
  char local_58 [32];
  char local_38 [32];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar4 = FUN_0042dc10(DAT_0044b9fc,&DAT_004490b8,(byte *)s__GRAPH_LOAD__00444444);
  if (iVar4 == 0) {
    return 0;
  }
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH_LOAD__00444444);
  pvVar3 = DAT_0044b9fc;
  uVar5 = 0xffff;
  if (*(short *)((int)DAT_0044b9fc + 0x15e6a) != -1) {
    piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
    *(undefined2 *)((int)DAT_0044b9fc + 0x15e6a) = 0xffff;
    if (*piVar1 != 0) {
      uVar5 = (-(uint)(*(int *)((int)pvVar3 + 0x15c64) != 6) & 0xffffffe0) + 0x3f <<
              ((byte)*(undefined4 *)((int)pvVar3 + 0x15c5c) & 0x1f) |
              0x1f << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c60) & 0x1f) |
              0x1f << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c58) & 0x1f);
    }
    _DAT_0044eab4 = uVar5 & 0xffff;
    _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
    _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
    _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
    _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
    _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
    _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
    _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
  }
  FUN_0042e9a0(DAT_0044b9fc,0xf81f);
  FUN_0042d8c0(DAT_0044b9fc,0);
  FUN_0042f020(DAT_0044b9fc,0,0,0,0);
  iVar4 = FUN_0042dc10(DAT_0044b9fc,&DAT_004490b8,(byte *)s__GRAPH__0044443c);
  if (iVar4 == 0) {
    return 0;
  }
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  DAT_004491c0 = FUN_0042d6e0(DAT_0044b9fc,0x280,0x1e0,1,-1);
  if (DAT_004491c0 == 0) {
    return 0;
  }
  iVar4 = FUN_0042b730(DAT_00448fb0,0x4490b8,(byte *)s__FONT__00444434);
  if (iVar4 == 0) {
    return 0;
  }
  FUN_00437e40(DAT_004495c4,0x140,0xf0);
  FUN_00437c40(DAT_00449594,1,0);
  iVar4 = FUN_0042a050(DAT_004495c0,0x4490b8,(byte *)s__CONST__0044442c);
  if (iVar4 == 0) {
    return 0;
  }
  iVar4 = FUN_0042a260(DAT_00449590,0x4490b8,(byte *)s__HOTSPOT__00444420);
  if (iVar4 == 0) {
    return 0;
  }
  iVar4 = FUN_0042b0c0(DAT_004495b4,0x4490b8,(byte *)s__STRINGS__00444414);
  if (iVar4 == 0) {
    return 0;
  }
  iVar4 = FUN_004213a0(DAT_004495cc,0x4490b8,(byte *)s__TALK__0044440c);
  if (iVar4 == 0) {
    return 0;
  }
  local_18c[1] = 0x400;
  local_18c[3] = 0x200;
  local_18c[2] = 0x40;
  local_18c[0] = 7;
  local_18c[4] = 0x100;
  iVar4 = FUN_00425270(DAT_004495b8,1,0x400,0x200,0xc00,0x4490b8,(byte *)s__MOVE__00444404);
  if (iVar4 == 0) {
    return 0;
  }
  iVar4 = FUN_004237c0(DAT_0044958c,local_18c);
  if (iVar4 == 0) {
    return 0;
  }
  FUN_00404890();
  uVar5 = 0xffffffff;
  pcVar8 = &DAT_004490b8;
  do {
    pcVar10 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar10 = pcVar8 + 1;
    cVar2 = *pcVar8;
    pcVar8 = pcVar10;
  } while (cVar2 != '\0');
  uVar5 = ~uVar5;
  puVar7 = (uint *)(pcVar10 + -uVar5);
  puVar9 = local_18c + 5;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *puVar9 = *puVar7;
    puVar7 = puVar7 + 1;
    puVar9 = puVar9 + 1;
  }
  DAT_0044b7f0 = DAT_00448fb4;
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(char *)puVar9 = (char)*puVar7;
    puVar7 = (uint *)((int)puVar7 + 1);
    puVar9 = (uint *)((int)puVar9 + 1);
  }
  uVar5 = 0xffffffff;
  pcVar8 = s__TERRAIN__004443f8;
  do {
    pcVar10 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar10 = pcVar8 + 1;
    cVar2 = *pcVar8;
    pcVar8 = pcVar10;
  } while (cVar2 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar10 + -uVar5;
  pcVar10 = local_78;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar10 = pcVar10 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar10 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar10 = pcVar10 + 1;
  }
  uVar5 = 0xffffffff;
  pcVar8 = s__GRAPH__0044443c;
  do {
    pcVar10 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar10 = pcVar8 + 1;
    cVar2 = *pcVar8;
    pcVar8 = pcVar10;
  } while (cVar2 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar10 + -uVar5;
  pcVar10 = local_58;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar10 = pcVar10 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar10 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar10 = pcVar10 + 1;
  }
  uVar5 = 0xffffffff;
  pcVar8 = s__GRAPH__0044443c;
  do {
    pcVar10 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar10 = pcVar8 + 1;
    cVar2 = *pcVar8;
    pcVar8 = pcVar10;
  } while (cVar2 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar10 + -uVar5;
  pcVar10 = local_38;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar10 = pcVar10 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar10 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar10 = pcVar10 + 1;
  }
  local_18 = 0x280;
  local_14 = 0x1e0;
  local_10 = 0x80;
  local_c = *(undefined4 *)(*DAT_004495c0 + 0x260);
  local_8 = 6;
  local_4 = 0x200;
  iVar4 = (**(code **)(*DAT_00448fb4 + 0x24))(local_18c + 5);
  if (iVar4 == 0) {
    return 0;
  }
  DAT_004491e4 = 3;
  DAT_004491dc._0_2_ = 1;
  FUN_00416a60(DAT_004495a8,(int)(local_18c + 4),(byte *)s__CREDITS_INFO__004443e8);
  FUN_00403750(DAT_004495b0,0);
  FUN_0042e210(DAT_0044b9fc,(byte *)s__GRAPH_LOAD__00444444);
  return 1;
}


// ==== FUN_0040fa10 @ 0040fa10 size=79

void FUN_0040fa10(void)

{
  HANDLE pvVar1;
  
  FUN_0040fa60();
  FUN_00411bb0();
  ShowCursor(1);
  pvVar1 = FUN_00429ef0(&DAT_004495d0,(undefined4 *)0x0);
  if (pvVar1 != (HANDLE)0x0) {
    FUN_004381e5(&DAT_0044b8f8,(byte *)s__s_error_log_00444454);
    FUN_00429f30(&DAT_0044b8f8);
  }
  return;
}


// ==== FUN_0040fa60 @ 0040fa60 size=971

void FUN_0040fa60(void)

{
  FUN_004366f0(DAT_00449588);
  FUN_00416e30(DAT_004495a8);
  FUN_00411bb0();
  FUN_0040e670(DAT_004495a4);
  FUN_00421690(DAT_004495cc);
  (**(code **)(*DAT_0044b9f8 + 0x34))();
  (**(code **)(*DAT_00448fb4 + 0x2c))();
  FUN_004031e0(DAT_004495bc);
  FUN_00427240(DAT_004495b8);
  (**(code **)(*DAT_00449598 + 0x5c))();
  FUN_00423dd0(DAT_0044958c,1);
  FUN_00431710(DAT_0044959c);
  FUN_00403460(DAT_004495b0);
  FUN_0042d340(DAT_0044b9fc);
  FUN_00437e00(DAT_004495c4);
  FUN_004379f0(DAT_00449594);
  FUN_0042a110(DAT_004495c0);
  FUN_0042a470(DAT_00449590);
  FUN_0042b210(DAT_004495b4);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495b0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x246);
  FUN_00429a40(&DAT_00449350,(int)DAT_00449588,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x247);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495a8,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x248);
  FUN_00429a40(&DAT_00449350,DAT_004495a0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x249);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495a4,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24a);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495cc,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24b);
  FUN_00429a40(&DAT_00449350,(int)DAT_0044b9f8,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24c);
  FUN_00429a40(&DAT_00449350,(int)DAT_00448fb4,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24d);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495bc,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24e);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495b8,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x24f);
  FUN_00429a40(&DAT_00449350,(int)DAT_00449598,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x250);
  FUN_00429a40(&DAT_00449350,(int)DAT_0044958c,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x251);
  FUN_00429a40(&DAT_00449350,DAT_00448fb0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x252);
  FUN_00429a40(&DAT_00449350,(int)DAT_0044b9fc,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x253);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495c4,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x254);
  FUN_00429a40(&DAT_00449350,(int)DAT_00449594,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x255);
  FUN_00429a40(&DAT_00449350,DAT_0044ba00,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x256);
  FUN_00429a40(&DAT_00449350,(int)DAT_0044959c,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,599);
  FUN_00429a40(&DAT_00449350,DAT_004495ac,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,600);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495c0,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x259);
  FUN_00429a40(&DAT_00449350,(int)DAT_00449590,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x25a);
  FUN_00429a40(&DAT_00449350,(int)DAT_004495b4,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x25b);
  if (DAT_004491c8 != 0) {
    FUN_00429a40(&DAT_00449350,DAT_004491c8,s_E__WORK_VSS_APP_BBB_main_cpp_004443b8,0x25d);
  }
  DAT_00449588 = (undefined4 *)0x0;
  DAT_004495a8 = (int *)0x0;
  DAT_004495a0 = 0;
  DAT_004495a4 = (int *)0x0;
  DAT_004495cc = (int *)0x0;
  DAT_0044b9f8 = (int *)0x0;
  DAT_00448fb4 = (int *)0x0;
  DAT_004495bc = (undefined4 *)0x0;
  DAT_004495b8 = (undefined4 *)0x0;
  DAT_00449598 = (int *)0x0;
  DAT_0044958c = (void *)0x0;
  DAT_00448fb0 = 0;
  DAT_0044959c = (void *)0x0;
  DAT_004495b0 = (int *)0x0;
  DAT_0044b9fc = (int *)0x0;
  DAT_004495c4 = (undefined4 *)0x0;
  DAT_00449594 = (undefined4 *)0x0;
  DAT_0044ba00 = 0;
  DAT_004495ac = 0;
  DAT_004495c0 = (int *)0x0;
  DAT_00449590 = (undefined4 *)0x0;
  DAT_004495b4 = (int *)0x0;
  DAT_004491c8 = 0;
  return;
}


// ==== FUN_0040fe30 @ 0040fe30 size=19

void FUN_0040fe30(void)

{
  PostMessageA(DAT_004491bc,0x10,0,0);
  return;
}


// ==== FUN_0040fe50 @ 0040fe50 size=318

LRESULT FUN_0040fe50(HWND param_1,uint param_2,WPARAM param_3,LPARAM param_4)

{
  LRESULT LVar1;
  
  if (0x106 < param_2) {
    switch(param_2) {
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x204:
    case 0x205:
    case 0x207:
    case 0x208:
      if (DAT_004495c4 != (void *)0x0) {
        FUN_00437fb0(DAT_004495c4,param_2,param_3,param_4);
      }
    }
    goto switchD_0040ff61_caseD_203;
  }
  if (param_2 < 0x104) {
    if (param_2 < 0x1d) {
      if (param_2 == 0x1c) {
        DAT_004491c4 = param_3;
        if (param_3 != 0) {
          if (DAT_00448fb4 != (int *)0x0) {
            (**(code **)(*DAT_00448fb4 + 0x30))(0,0x160,0x280,0x80);
          }
          if (DAT_004495a0 != (void *)0x0) {
            FUN_00412290(DAT_004495a0,0,0,0x280,0x1e0);
            LVar1 = DefWindowProcA(param_1,0x1c,param_3,param_4);
            return LVar1;
          }
        }
      }
      else {
        if (param_2 == 2) {
          PostQuitMessage(0);
          return 0;
        }
        if (param_2 == 0x10) {
          DestroyWindow(param_1);
          return 0;
        }
      }
      goto switchD_0040ff61_caseD_203;
    }
    if ((param_2 < 0x100) || (0x102 < param_2)) goto switchD_0040ff61_caseD_203;
  }
  if (DAT_00449594 != (void *)0x0) {
    FUN_00437a20(DAT_00449594,param_2,(byte)param_3);
    LVar1 = DefWindowProcA(param_1,param_2,param_3,param_4);
    return LVar1;
  }
switchD_0040ff61_caseD_203:
  LVar1 = DefWindowProcA(param_1,param_2,param_3,param_4);
  return LVar1;
}


// ==== FUN_0040ffb0 @ 0040ffb0 size=3

undefined4 __fastcall FUN_0040ffb0(undefined4 param_1)

{
  return param_1;
}


// ==== FUN_0040ffc0 @ 0040ffc0 size=139

void __fastcall FUN_0040ffc0(int param_1)

{
  *(undefined4 *)(param_1 + 0x9fc) = 0xff;
  *(undefined4 *)(param_1 + 0xa00) = 0;
  DAT_004491dc._0_2_ = 1;
  FUN_00411bc0();
  FUN_00436670(DAT_00449588,DAT_004491c0,0);
  FUN_00436a70(DAT_00449588,0,0,0x27f,0x1df);
  *(undefined4 *)(param_1 + 0xa04) = 0;
  *(undefined4 *)(param_1 + 0xa08) = 0;
  *(int *)(param_1 + 0xa0c) = (int)*(short *)(*DAT_004495c0 + 0x6c);
  *(int *)(param_1 + 0xa10) = (int)*(short *)(*DAT_004495c0 + 0x6e);
  return;
}


// ==== FUN_00410050 @ 00410050 size=234

void __fastcall FUN_00410050(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  FUN_00411bc0();
  puVar1 = param_1 + 0x234;
  for (iVar2 = 0x4b; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0x1010101;
    puVar1 = puVar1 + 1;
  }
  puVar1 = param_1;
  for (iVar2 = 0x42; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  do {
    iVar2 = FUN_00437960(DAT_004495ac,0,8);
    param_1[0xd] = iVar2;
  } while ((&DAT_00449228)[iVar2] != 0);
  (&DAT_00449228)[iVar2] = 1;
  iVar2 = 1;
  do {
    if ((&DAT_004491cc)[iVar2] != '\0') {
      param_1[5] = param_1[5] + 1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xd);
  param_1[4] = DAT_004491dc & 0xffff;
  FUN_00410140((int)param_1);
  puVar1 = param_1 + 0x27;
  iVar2 = 0xc;
  do {
    puVar1[0xd] = 0xffffffff;
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  iVar2 = 0;
  do {
    if (iVar2 < (int)param_1[5]) {
      FUN_0042adf0(DAT_00449590,iVar2 + 0x18,4,0);
      FUN_0042adf0(DAT_00449590,iVar2 + 0x18,3,0);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xc);
  FUN_0042adf0(DAT_00449590,0x14,4,0);
  FUN_0042adf0(DAT_00449590,0x14,3,3);
  return;
}


// ==== FUN_00410140 @ 00410140 size=471

void __fastcall FUN_00410140(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int local_34 [13];
  
  piVar3 = (int *)(param_1 + 0x38);
  piVar4 = local_34;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  iVar2 = 0;
  do {
    if (iVar2 < *(int *)(param_1 + 0x14)) {
      switch(*(undefined4 *)(param_1 + 0x34)) {
      case 0:
      case 1:
      case 2:
        piVar3[0xc] = iVar2;
        *piVar3 = iVar2;
        break;
      case 3:
      case 4:
        do {
          iVar1 = FUN_00437960(DAT_004495ac,1,0xc);
        } while (local_34[iVar1] != 0);
        piVar3[0xc] = iVar1;
        local_34[iVar1] = 1;
        *piVar3 = 0;
        break;
      case 5:
      case 6:
        piVar3[0xc] = 2;
        *piVar3 = 0;
        break;
      case 7:
        piVar3[0xc] = 1;
        *piVar3 = 0;
        break;
      case 8:
        piVar3[0xc] = 4;
        *piVar3 = 0;
      }
    }
    else {
      piVar3[0xc] = -1;
      *piVar3 = -1;
    }
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar2 < 0xc);
  switch(*(undefined4 *)(param_1 + 0x34)) {
  case 0:
  case 1:
  case 2:
    iVar2 = FUN_00437960(DAT_004495ac,0,*(int *)(param_1 + 0x14) + -1);
    *(int *)(param_1 + 0x18) = iVar2;
    return;
  case 3:
    iVar2 = FUN_00437960(DAT_004495ac,0,*(int *)(param_1 + 0x14) + -1);
    *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(param_1 + 0x68 + iVar2 * 4);
    return;
  case 4:
    iVar2 = FUN_00437960(DAT_004495ac,0,1);
    *(int *)(param_1 + 0x100) = iVar2;
    if (iVar2 == 0) {
      iVar2 = *(int *)(param_1 + 0x14);
      *(undefined4 *)(param_1 + 0x18) = 0x14;
      if (0 < iVar2) {
        piVar3 = (int *)(param_1 + 0x68);
        do {
          if (*piVar3 < *(int *)(param_1 + 0x18)) {
            *(int *)(param_1 + 0x18) = *piVar3;
          }
          piVar3 = piVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        return;
      }
    }
    else {
      iVar2 = *(int *)(param_1 + 0x14);
      *(undefined4 *)(param_1 + 0x18) = 0;
      if (0 < iVar2) {
        piVar3 = (int *)(param_1 + 0x68);
        do {
          if (*(int *)(param_1 + 0x18) < *piVar3) {
            *(int *)(param_1 + 0x18) = *piVar3;
          }
          piVar3 = piVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        return;
      }
    }
    break;
  case 5:
  case 6:
    iVar2 = FUN_00437960(DAT_004495ac,0,*(int *)(param_1 + 0x14) + -1);
    *(undefined4 *)(param_1 + 0x68 + iVar2 * 4) = 1;
    *(undefined4 *)(param_1 + 0x18) = 1;
    return;
  case 7:
    iVar2 = FUN_00437960(DAT_004495ac,0,*(int *)(param_1 + 0x14) + -1);
    *(undefined4 *)(param_1 + 0x68 + iVar2 * 4) = 6;
    *(undefined4 *)(param_1 + 0x18) = 6;
    return;
  case 8:
    iVar2 = FUN_00437960(DAT_004495ac,0,*(int *)(param_1 + 0x14) + -1);
    *(undefined4 *)(param_1 + 0x68 + iVar2 * 4) = 9;
    *(undefined4 *)(param_1 + 0x18) = 9;
  }
  return;
}


// ==== FUN_00410360 @ 00410360 size=175

void __fastcall FUN_00410360(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  
  FUN_00411bc0();
  puVar2 = (undefined4 *)(param_1 + 0x8d0);
  for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x1010101;
    puVar2 = puVar2 + 1;
  }
  DAT_004491dc._2_2_ = 0;
  puVar2 = (undefined4 *)(param_1 + 0x108);
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  iVar1 = 6;
  uVar3 = 1;
  do {
    FUN_0042adf0(DAT_00449590,iVar1,4,0);
    if (((DAT_004491da == (ushort)DAT_004491dc) && ((&DAT_004491cc)[uVar3] != '\0')) &&
       (DAT_004491da != uVar3)) {
      iVar4 = 0;
    }
    else {
      iVar4 = 3;
    }
    FUN_0042adf0(DAT_00449590,iVar1,3,iVar4);
    iVar1 = iVar1 + 1;
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 0xd);
  FUN_0042adf0(DAT_00449590,0x15,4,0);
  FUN_0042adf0(DAT_00449590,0x15,3,3);
  return;
}


// ==== FUN_00410410 @ 00410410 size=280

void __fastcall FUN_00410410(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  
  FUN_00411bc0();
  puVar2 = (undefined4 *)(param_1 + 0x8d0);
  for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x1010101;
    puVar2 = puVar2 + 1;
  }
  DAT_004491e0 = 0;
  puVar2 = (undefined4 *)(param_1 + 0x120);
  for (iVar1 = 0x16; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  uVar3 = 1;
  iVar1 = 1;
  do {
    if ((&DAT_004491cc)[iVar1] != '\0') {
      *(int *)(param_1 + 0x164) = *(int *)(param_1 + 0x164) + 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xd);
  *(int *)(param_1 + 0x164) = *(int *)(param_1 + 0x164) + -1;
  iVar1 = FUN_00437960(DAT_004495ac,1,0xc);
  *(int *)(param_1 + 0x168) = iVar1;
  if (DAT_004491da == (ushort)DAT_004491dc) {
    *(undefined4 *)(param_1 + 0x170) = 1;
  }
  iVar1 = 6;
  do {
    FUN_0042adf0(DAT_00449590,iVar1,4,0);
    if ((((DAT_004491da == (ushort)DAT_004491dc) || ((&DAT_004491cc)[uVar3] == '\0')) ||
        (DAT_004491da == uVar3)) ||
       ((DAT_004491dc >> 0x10 == uVar3 || ((DAT_004491dc & 0xffff) == uVar3)))) {
      iVar4 = 3;
    }
    else {
      iVar4 = 0;
    }
    FUN_0042adf0(DAT_00449590,iVar1,3,iVar4);
    iVar1 = iVar1 + 1;
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 0xd);
  FUN_0042adf0(DAT_00449590,0x16,4,0);
  FUN_0042adf0(DAT_00449590,0x16,3,3);
  return;
}


// ==== FUN_00410530 @ 00410530 size=1122

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00410530(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  longlong lVar9;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  FUN_00411bc0();
  puVar7 = (undefined4 *)(param_1 + 0x8d0);
  for (iVar3 = 0x4b; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0x1010101;
    puVar7 = puVar7 + 1;
  }
  FUN_0042adf0(DAT_00449590,0x17,4,0);
  FUN_0042adf0(DAT_00449590,0x17,3,3);
  _DAT_004491e0 = _DAT_004491e0 & 0xffff;
  puVar7 = (undefined4 *)(param_1 + 0x178);
  for (iVar3 = 0x1d6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  lVar9 = FUN_0042b660(DAT_0044ba00);
  *(undefined4 *)(param_1 + 0x178) = (int)lVar9;
  *(undefined4 *)(param_1 + 0x180) = 2000000;
  *(int *)(param_1 + 0x17c) = (int)((ulonglong)lVar9 >> 0x20);
  *(undefined4 *)(param_1 + 0x184) = 0;
  iVar3 = 1;
  iVar4 = 0;
  do {
    if ((&DAT_004491cc)[iVar3] != '\0') {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xd);
  if (iVar4 == 3) {
    *(undefined4 *)(param_1 + 0x188) = 3;
    iVar3 = 1;
    piVar5 = (int *)(param_1 + 0x19c);
    do {
      if ((&DAT_004491cc)[iVar3] != '\0') {
        *piVar5 = iVar3;
        piVar5 = piVar5 + 1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xd);
  }
  else {
    *(undefined4 *)(param_1 + 0x188) = 2;
    *(uint *)(param_1 + 0x19c) = (uint)DAT_004491dc._2_2_;
    *(uint *)(param_1 + 0x1a0) = _DAT_004491e0 & 0xffff;
  }
  FUN_00411a40(param_1);
  iVar3 = *(int *)(param_1 + 0x188);
  iVar1 = 0;
  iVar4 = 0;
  if (0 < iVar3) {
    piVar5 = (int *)(param_1 + 0x1a8);
    do {
      if (iVar4 < *piVar5) {
        *(int *)(param_1 + 0x18c) = iVar1;
        iVar4 = *piVar5;
      }
      iVar1 = iVar1 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar1 < iVar3);
  }
  iVar4 = *(int *)(param_1 + 0x18c);
  *(undefined4 *)(param_1 + 0x194) = *(undefined4 *)(param_1 + 0x1a8 + iVar4 * 4);
  if (iVar4 == 0) {
    *(uint *)(param_1 + 400) = (*(int *)(param_1 + 0x1ac) <= *(int *)(param_1 + 0x1b0)) + 1;
  }
  else if (iVar4 == 1) {
    *(uint *)(param_1 + 400) =
         ((*(int *)(param_1 + 0x1a8) <= *(int *)(param_1 + 0x1b0)) - 1 & 0xfffffffe) + 2;
  }
  else {
    *(uint *)(param_1 + 400) = (uint)(*(int *)(param_1 + 0x1a8) <= *(int *)(param_1 + 0x1ac));
  }
  local_8 = 0;
  if (0 < iVar3) {
    local_c = 0x6f;
    piVar5 = (int *)(param_1 + 0x1a8);
    piVar2 = (int *)(param_1 + 0x1c0);
    do {
      iVar3 = 0;
      piVar8 = piVar2;
      do {
        iVar1 = *piVar5;
        iVar4 = iVar3 + 1;
        if (local_8 == *(int *)(param_1 + 0x18c)) {
          iVar6 = (int)((ulonglong)((longlong)iVar1 * -0x51eb851f) >> 0x20);
          local_4 = FUN_00437960(DAT_004495ac,(iVar6 >> 4) - (iVar6 >> 0x1f),(iVar1 * 2) / 0x32);
          iVar1 = (*piVar5 / 0x32) * iVar4 - local_4;
          *piVar8 = iVar1;
          if (iVar1 < 0) {
            *piVar8 = 0;
          }
          if ((0 < iVar3) && (iVar1 = *(int *)(param_1 + (local_c + iVar3) * 4), *piVar8 < iVar1)) {
            *piVar8 = iVar1;
          }
          if ((iVar3 == 0x31) || (*piVar5 < *piVar8)) {
            *piVar8 = *piVar5;
          }
        }
        else {
          iVar6 = (int)((ulonglong)((longlong)iVar1 * -0x51eb851f) >> 0x20);
          local_4 = FUN_00437960(DAT_004495ac,(iVar6 >> 4) - (iVar6 >> 0x1f),(iVar1 * 2) / 0x32);
          iVar1 = local_4 + (*piVar5 / 0x32) * iVar4;
          *piVar8 = iVar1;
          if ((0 < iVar3) && (iVar6 = *(int *)(param_1 + (local_c + iVar3) * 4), iVar1 < iVar6)) {
            *piVar8 = iVar6;
          }
          if ((iVar3 == 0x31) || (*piVar5 < *piVar8)) {
            *piVar8 = *piVar5;
          }
        }
        piVar2 = piVar8 + 1;
        piVar8[300] = ((*(short *)(*DAT_004495c0 + 0x138) + -2) * *piVar8) /
                      *(int *)(param_1 + 0x194);
        iVar3 = iVar4;
        piVar8 = piVar2;
      } while (iVar4 < 0x32);
      local_8 = local_8 + 1;
      local_c = local_c + 0x32;
      piVar5 = piVar5 + 1;
    } while (local_8 < *(int *)(param_1 + 0x188));
  }
  piVar5 = (int *)(param_1 + 0x418);
  local_8 = 0x32;
  do {
    iVar3 = *(int *)(param_1 + 0x188);
    iVar4 = 0;
    if (0 < iVar3) {
      piVar2 = piVar5 + -0x96;
      iVar1 = iVar3;
      do {
        iVar6 = *piVar2;
        piVar2 = piVar2 + 0x32;
        iVar4 = iVar4 + iVar6;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    iVar1 = 0;
    piVar2 = piVar5;
    if (0 < iVar3) {
      do {
        iVar1 = iVar1 + 1;
        *piVar2 = (piVar2[-0x96] * 100) / iVar4;
        piVar2 = piVar2 + 0x32;
      } while (iVar1 < *(int *)(param_1 + 0x188));
    }
    piVar5 = piVar5 + 1;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  local_10 = 0;
  do {
    iVar1 = 0;
    iVar3 = 0;
    iVar4 = 0;
    if (0 < *(int *)(param_1 + 0x188)) {
      piVar5 = (int *)(param_1 + 0x418 + local_10 * 4);
      do {
        iVar6 = *piVar5;
        iVar1 = iVar1 + iVar6;
        if (iVar3 < iVar6) {
          iVar3 = iVar6;
          local_4 = iVar4;
        }
        iVar4 = iVar4 + 1;
        piVar5 = piVar5 + 0x32;
      } while (iVar4 < *(int *)(param_1 + 0x188));
    }
    if (local_10 == 0x31) {
      *(int *)(param_1 + 0x4dc + *(int *)(param_1 + 0x18c) * 200) =
           *(int *)(param_1 + 0x4dc + *(int *)(param_1 + 0x18c) * 200) + (100 - iVar1);
    }
    else {
      iVar3 = local_10 + local_4 * 0x32;
      *(int *)(param_1 + 0x418 + iVar3 * 4) = *(int *)(param_1 + 0x418 + iVar3 * 4) + (100 - iVar1);
    }
    local_10 = local_10 + 1;
  } while (local_10 < 0x32);
  FUN_004035b0(DAT_004495b0,0x24,100);
  return;
}


// ==== FUN_004109a0 @ 004109a0 size=150

void __fastcall FUN_004109a0(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_00411d30(param_1);
  if (*(int *)((int)param_1 + 0x9fc) != *(int *)((int)param_1 + 0xa00)) {
    if (*(int *)((int)param_1 + 0xa00) == 4) {
      *(undefined4 *)((int)param_1 + 0xa00) = 0xff;
      DAT_004491e4 = 0x10;
      FUN_0040fe30();
    }
    FUN_00412c90((int)param_1);
    *(undefined4 *)((int)param_1 + 0x9fc) = *(undefined4 *)((int)param_1 + 0xa00);
    puVar2 = (undefined4 *)((int)param_1 + 0x8d0);
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0x1010101;
      puVar2 = puVar2 + 1;
    }
  }
  if ((*(int *)((int)param_1 + 0x9fc) != 0xff) && (DAT_004491c4 != 0)) {
    FUN_00412d80(param_1);
    FUN_004169d0((int)param_1);
    puVar2 = (undefined4 *)((int)param_1 + 0x8d0);
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  return;
}


// ==== FUN_00410a40 @ 00410a40 size=71

void __fastcall FUN_00410a40(uint *param_1)

{
  int iVar1;
  uint *puVar2;
  
  FUN_00411d30(param_1);
  if (param_1[0xc] == 0) {
    FUN_00410a90((longlong *)param_1);
  }
  else {
    FUN_00410e10(param_1);
  }
  if (DAT_004491c4 != 0) {
    FUN_00413b10(param_1);
    FUN_004169d0((int)param_1);
    puVar2 = param_1 + 0x234;
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  return;
}


// ==== FUN_00410a90 @ 00410a90 size=648

void __fastcall FUN_00410a90(longlong *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  longlong lVar6;
  undefined4 local_40;
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  
  if ((int)param_1[5] == 0) {
    return;
  }
  lVar6 = FUN_0042b660(DAT_0044ba00);
  iVar2 = (int)((ulonglong)(lVar6 - *param_1) >> 0x20);
  if (iVar2 < *(int *)((int)param_1 + 0xc)) {
    return;
  }
  if ((iVar2 <= *(int *)((int)param_1 + 0xc)) &&
     ((uint)(lVar6 - *param_1) <= *(uint *)(param_1 + 1))) {
    return;
  }
  if (*(int *)((int)param_1 + 0x24) != 0) {
    FUN_00410d30(param_1,(int)param_1[2]);
    *(undefined4 *)((int)param_1 + 0x24) = 0;
    lVar6 = FUN_0042b660(DAT_0044ba00);
    *(int *)param_1 = (int)lVar6;
    *(undefined4 *)(param_1 + 1) = 2000000;
    *(int *)((int)param_1 + 4) = (int)((ulonglong)lVar6 >> 0x20);
    *(undefined4 *)((int)param_1 + 0xc) = 0;
    return;
  }
  if (*(int *)((int)param_1 + 0x14) == 0) {
    *(undefined4 *)((int)param_1 + 0x2c) = 1;
    puVar4 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x8dc);
    puVar5 = &local_40;
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    *(undefined2 *)puVar5 = *(undefined2 *)puVar4;
    *(undefined1 *)((int)puVar5 + 2) = *(undefined1 *)((int)puVar4 + 2);
    FUN_0042adf0(DAT_00449590,0x24,4,0);
    FUN_00412290(param_1,local_11,local_d,local_19,local_15);
    iVar2 = *DAT_004495c0;
    FUN_00412290(param_1,(int)*(short *)(iVar2 + 0x15c),(int)*(short *)(iVar2 + 0x15e),
                 (int)*(short *)(iVar2 + 0x1a0),(int)*(short *)(iVar2 + 0x1a2));
    iVar2 = *DAT_004495c0;
    FUN_00412290(param_1,(int)*(short *)(iVar2 + 0x164),(int)*(short *)(iVar2 + 0x166),
                 (int)*(short *)(iVar2 + 0x1a0),(int)*(short *)(iVar2 + 0x1a2));
    FUN_00410d30(param_1,(int)param_1[2]);
    return;
  }
  FUN_00410d30(param_1,(int)param_1[2]);
  do {
    do {
      iVar2 = (int)param_1[2] % 0xc;
      uVar1 = iVar2 + 1;
      *(uint *)(param_1 + 2) = uVar1;
    } while ((&DAT_004491cd)[iVar2] == '\0');
  } while ((DAT_004491dc & 0xffff) == uVar1);
  lVar6 = FUN_0042b660(DAT_0044ba00);
  *(int *)param_1 = (int)lVar6;
  *(undefined4 *)(param_1 + 1) = 10000000;
  *(int *)((int)param_1 + 4) = (int)((ulonglong)lVar6 >> 0x20);
  *(undefined4 *)((int)param_1 + 0xc) = 0;
  *(undefined4 *)((int)param_1 + 0x24) = 1;
  do {
    iVar2 = FUN_00437960(DAT_004495ac,0,0xb);
    *(int *)(param_1 + 4) = iVar2;
  } while (*(int *)((int)param_1 + iVar2 * 4 + 0x38) == -1);
  switch(*(undefined4 *)((int)param_1 + 0x34)) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    *(undefined4 *)((int)param_1 + (int)param_1[2] * 4 + 0xcc) =
         *(undefined4 *)((int)param_1 + iVar2 * 4 + 0x68);
    iVar2 = (int)param_1[2];
    uVar3 = *(undefined4 *)((int)param_1 + (int)param_1[4] * 4 + 0x68);
    break;
  case 5:
  case 6:
  case 7:
  case 8:
    *(undefined4 *)((int)param_1 + (int)param_1[2] * 4 + 0xcc) =
         *(undefined4 *)((int)param_1 + iVar2 * 4 + 0x68);
    iVar2 = (int)param_1[2];
    uVar3 = *(undefined4 *)((int)param_1 + (int)param_1[4] * 4 + 0x38);
    break;
  default:
    goto switchD_00410c5e_default;
  }
  *(undefined4 *)((int)param_1 + iVar2 * 4 + 0x98) = uVar3;
switchD_00410c5e_default:
  *(undefined4 *)((int)param_1 + (int)param_1[4] * 4 + 0x68) = 0xffffffff;
  *(undefined4 *)((int)param_1 + (int)param_1[4] * 4 + 0x38) = 0xffffffff;
  *(int *)((int)param_1 + 0x14) = *(int *)((int)param_1 + 0x14) + -1;
  puVar4 = (undefined4 *)(((int)param_1[4] + 0x18) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c));
  puVar5 = &local_40;
  for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  *(undefined2 *)puVar5 = *(undefined2 *)puVar4;
  *(undefined1 *)((int)puVar5 + 2) = *(undefined1 *)((int)puVar4 + 2);
  FUN_00412290(param_1,local_11,local_d,local_19,local_15);
  FUN_00410d30(param_1,(int)param_1[2]);
  FUN_004035b0(DAT_004495b0,0x18,100);
  return;
}


