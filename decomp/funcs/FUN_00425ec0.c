// ==== FUN_00425ec0 @ 00425ec0 size=1014


int __thiscall FUN_00425ec0(void *param_1,int *param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  int *local_c;
  int local_8;
  uint local_4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + ((uint)param_2 & 0xffff) * 4);
  local_4 = (uint)*(byte *)(*(int *)(iVar2 + 4) + 0x4f8);
  local_14 = (uint)*(short *)(iVar2 + 0x58);
  local_18 = (uint)*(short *)(iVar2 + 0x5a);
  puVar6 = (undefined4 *)((int)param_1 + 0x2c0);
  for (iVar2 = 0xc000; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0xffffffff;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)((int)param_1 + (local_14 * 0x100 + local_18) * 2 + 0x2c0) = 0;
  *(undefined4 *)((int)param_1 + 0x306e0) = 0;
  *(undefined4 *)((int)param_1 + 0x306e8) = 0;
  *(undefined4 *)((int)param_1 + 0x306ec) = 0;
  *(undefined2 *)((int)param_1 + 0x306de) = 1;
  puVar6 = (undefined4 *)((int)param_1 + 0x302d0);
  for (iVar2 = 0x80; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)param_1 + 0x304d0);
  for (iVar2 = 0x80; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  iVar2 = 1;
  local_10 = 0;
  if (1 < (int)(*(ushort *)((int)param_1 + 0x306da) - 1)) {
    do {
      *(short *)(*(int *)((int)param_1 + 0x302cc) + 2 + iVar2 * 4) = (short)iVar2 + 1;
      iVar2 = iVar2 + 1;
    } while (iVar2 < (int)(*(ushort *)((int)param_1 + 0x306da) - 1));
  }
  local_c = &DAT_00444a80;
  *(undefined2 *)
   (*(int *)((int)param_1 + 0x302cc) + -2 + (uint)*(ushort *)((int)param_1 + 0x306da) * 4) = 0;
  uVar4 = (int)(local_14 - param_3) >> 0x1f;
  uVar5 = (int)(local_18 - param_4) >> 0x1f;
  local_8 = (uint)((int)((local_18 - param_4 ^ uVar5) - uVar5) <
                  (int)((local_14 - param_3 ^ uVar4) - uVar4)) +
            ((uint)((int)param_4 < (int)local_18) + (uint)((int)param_3 < (int)local_14) * 2) * 2;
  do {
    iVar2 = *local_c;
    iVar1 = FUN_00426b50(local_14,local_18,iVar2,(uint)param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      local_20 = local_18;
      FUN_00426a80((int *)&local_1c,(int *)&local_20,iVar2);
      iVar1 = (uint)*(byte *)((local_4 * 0x200 + 0x100 + local_1c) * 0x100 +
                              *(int *)((int)param_1 + 0x302c0) + local_20) +
              *(int *)(&DAT_00444ac0 + (iVar2 + local_8 * 8) * 4);
      *(short *)((int)param_1 + (local_1c * 0x100 + local_20) * 2 + 0x2c0) = (short)iVar1;
      *(char *)(local_1c * 0x100 + local_20 + 0x202c0 + (int)param_1) = (char)iVar2;
      FUN_00426be0(param_1,(char)local_1c,(char)local_20,iVar1);
      *(int *)((int)param_1 + 0x306e0) = iVar1;
      if ((local_1c == param_3) && (local_20 == param_4)) {
        local_10 = 1;
      }
    }
    local_c = local_c + 1;
  } while ((int)local_c < 0x444aa0);
  iVar2 = *(int *)((int)param_1 + 0x306e8);
  *(undefined4 *)((int)param_1 + 0x306ec) = 1;
  while ((0 < iVar2 && (local_10 == 0))) {
    FUN_00426c80(param_1,&local_14,&local_18);
    uVar4 = (int)(local_14 - param_3) >> 0x1f;
    uVar5 = (int)(local_18 - param_4) >> 0x1f;
    local_8 = (uint)((int)((local_18 - param_4 ^ uVar5) - uVar5) <
                    (int)((local_14 - param_3 ^ uVar4) - uVar4)) +
              ((uint)((int)param_4 < (int)local_18) + (uint)((int)param_3 < (int)local_14) * 2) * 2;
    iVar2 = local_14 * 0x100 + local_18;
    *(uint *)((int)param_1 + 0x306e0) = (uint)*(ushort *)((int)param_1 + iVar2 * 2 + 0x2c0);
    local_c = (int *)(uint)*(byte *)(iVar2 + 0x202c0 + (int)param_1);
    param_2 = &DAT_00444a80;
    iVar2 = local_4 * 0x200;
    uVar4 = local_14;
    do {
      iVar1 = *param_2;
      if (((&DAT_00444aa0)[iVar1 * 4] &
          *(byte *)((iVar2 + uVar4) * 0x100 + local_18 + *(int *)((int)param_1 + 0x302c0))) == 0) {
        local_20 = local_18;
        local_1c = uVar4;
        FUN_00426a80((int *)&local_1c,(int *)&local_20,iVar1);
        iVar3 = local_1c * 0x100 + local_20;
        iVar1 = (uint)*(byte *)((iVar2 + 0x100 + local_1c) * 0x100 + local_20 +
                               *(int *)((int)param_1 + 0x302c0)) +
                *(int *)(&DAT_00444ac0 + (iVar1 + local_8 * 8) * 4) +
                *(int *)((int)param_1 + 0x306e0);
        uVar4 = local_14;
        if (iVar1 < (int)(uint)*(ushort *)((int)param_1 + iVar3 * 2 + 0x2c0)) {
          *(short *)((int)param_1 + iVar3 * 2 + 0x2c0) = (short)iVar1;
          *(undefined1 *)(local_1c * 0x100 + local_20 + 0x202c0 + (int)param_1) = local_c._0_1_;
          FUN_00426be0(param_1,(char)local_1c,(char)local_20,
                       iVar1 - *(int *)((int)param_1 + 0x306e0));
          uVar4 = local_14;
          if ((local_1c == param_3) && (local_20 == param_4)) {
            local_10 = 1;
          }
        }
      }
      param_2 = param_2 + 1;
    } while ((int)param_2 < 0x444aa0);
    iVar2 = *(int *)((int)param_1 + 0x306e8);
    *(int *)((int)param_1 + 0x306f0) = *(int *)((int)param_1 + 0x306f0) + 1;
  }
  return local_10;
}


