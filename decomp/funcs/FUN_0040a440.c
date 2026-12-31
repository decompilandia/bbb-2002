// ==== FUN_0040a440 @ 0040a440 size=1510


undefined4 __fastcall FUN_0040a440(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  int iVar5;
  void *pvVar6;
  int *piStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00440eca;
  piStack_c = (int *)ExceptionList;
  iVar2 = *DAT_004495c0;
  pvVar6 = (void *)(int)*(short *)(iVar2 + 0x25e);
  ExceptionList = &piStack_c;
  (**(code **)(*DAT_00448fb4 + 0x30))
            ((int)*(short *)(iVar2 + 600),(int)*(short *)(iVar2 + 0x25a),
             (int)*(short *)(iVar2 + 0x25c));
  FUN_0040a2f0((int)param_1);
  piVar4 = piStack_c;
  param_1[0xe7] = (int)piStack_c;
  FUN_0042b8c0(DAT_00448fb0,0,(ushort *)0xff,0xff,(ushort *)0xff,0,0,0);
  FUN_0042b8c0(DAT_00448fb0,1,(ushort *)0xff,0xff,(ushort *)0xff,0,0x54,0xa8);
  FUN_0042b8c0(DAT_00448fb0,2,(ushort *)0xff,0xff,(ushort *)0xff,0x40,0x84,200);
  FUN_0042b8c0(DAT_00448fb0,3,(ushort *)0xff,0xff,(ushort *)0xff,0x60,0xa0,0xe8);
  FUN_0042b8c0(DAT_00448fb0,4,(ushort *)0xc0,0xff,(ushort *)0xff,0x60,0xa0,0xe8);
  FUN_0042b8c0(DAT_00448fb0,5,(ushort *)0xff,0xff,(ushort *)0xff,0x28,0x50,0xa0);
  FUN_0042b8c0(DAT_00448fb0,6,(ushort *)0xff,0xff,(ushort *)0xff,0x38,0x6c,0xb8);
  FUN_0042b8c0(DAT_00448fb0,7,(ushort *)0xc0,0xff,(ushort *)0xff,0x38,0x6c,0xb8);
  FUN_0042b8c0(DAT_00448fb0,8,(ushort *)0xff,0xff,(ushort *)0xff,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,9,(ushort *)0x60,0xa0,(ushort *)0xe8,0x18,0x40,0x68);
  FUN_0042b8c0(DAT_00448fb0,10,(ushort *)0xb8,0xf0,(ushort *)0xf8,0x48,0x78,0xb0);
  FUN_0042b8c0(DAT_00448fb0,0xb,(ushort *)0xff,0xff,(ushort *)0xff,0x48,0x78,0xb0);
  FUN_0042b8c0(DAT_00448fb0,0xc,(ushort *)0xff,0xff,(ushort *)0x0,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,0xd,(ushort *)0xff,0xff,(ushort *)0xff,0x50,0x7c,0xd0);
  FUN_0042b8c0(DAT_00448fb0,0xe,(ushort *)0xff,0xff,(ushort *)0x0,0,0,0);
  if (*param_1 == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x148,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x757);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_00409fc0(piStack_c);
    }
    *param_1 = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00409fd0((undefined4 *)*param_1);
  if (param_1[1] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0xbc0,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x75f);
    if (piStack_c == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = FUN_00406660((int)piStack_c);
    }
    param_1[1] = iVar2;
    if (iVar2 == 0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00406670(param_1[1]);
  if (param_1[2] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x238,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x767);
    if (piStack_c == (int *)0x0) {
      pvVar3 = (void *)0x0;
    }
    else {
      pvVar3 = FUN_00408ff0(piStack_c);
    }
    param_1[2] = (int)pvVar3;
    if (pvVar3 == (void *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00409000((void *)param_1[2],0x280,piVar4);
  if (param_1[3] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x34,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x76f);
    if (piStack_c == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = FUN_00406b00(piStack_c);
    }
    param_1[3] = (int)piVar4;
    if (piVar4 == (int *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  FUN_00406b50(param_1[3]);
  if (param_1[4] == 0) {
    piStack_c = FUN_00429480(&DAT_00449350,0x454,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x777);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_004365e0(piStack_c);
    }
    param_1[4] = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
    piStack_c = FUN_00429480(&DAT_00449350,0x454,s_E__WORK_VSS_APP_BBB_interf_cpp_0044430c,0x779);
    if (piStack_c == (int *)0x0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = FUN_004365e0(piStack_c);
    }
    param_1[5] = (int)puVar1;
    if (puVar1 == (undefined4 *)0x0) {
      ExceptionList = pvVar6;
      return 0;
    }
  }
  iVar2 = param_1[0xdf];
  iVar5 = (**(code **)(*DAT_00448fb4 + 0x3c))();
  FUN_00436670((void *)param_1[4],iVar5,iVar2);
  *(int *)(param_1[4] + 0x44c) = (int)*(short *)(*DAT_004495c0 + 0x3e6);
  FUN_00436a70((void *)param_1[4],0,0,*(short *)(*DAT_004495c0 + 0x25c) + -1,
               *(short *)(*DAT_004495c0 + 0x25e) + -1);
  iVar2 = param_1[0xdf];
  iVar5 = (**(code **)(*DAT_00448fb4 + 0x38))();
  FUN_00436670((void *)param_1[5],iVar5,iVar2);
  *(int *)(param_1[5] + 0x44c) = (int)*(short *)(*DAT_004495c0 + 0x3e6);
  FUN_00436a70((void *)param_1[5],0,0,0x27f,0x1df - *(short *)(*DAT_004495c0 + 0x25e));
  iVar2 = 0x25;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    FUN_0042adf0(DAT_00449590,iVar2,5,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  iVar2 = 0x47;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x52);
  iVar2 = 0x52;
  do {
    FUN_0042adf0(DAT_00449590,iVar2,4,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x59);
  ExceptionList = pvVar6;
  return 1;
}


