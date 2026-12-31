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


