// ==== FUN_00404460 @ 00404460 size=987


void FUN_00404460(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  char cVar6;
  int iVar5;
  int iVar7;
  int iVar8;
  int *piVar9;
  byte *pbVar10;
  ushort local_d4;
  byte bStack_d2;
  byte bStack_d1;
  char cStack_d0;
  byte local_cc;
  undefined2 local_cb;
  byte local_c8;
  undefined1 local_c7;
  undefined1 local_c6;
  char local_c4;
  undefined1 local_c3;
  undefined1 local_c2;
  byte local_c1;
  byte local_c0;
  undefined1 local_bf;
  undefined1 local_be;
  undefined2 local_bd;
  byte local_b8;
  undefined2 local_b7;
  undefined2 local_b5;
  int local_b0;
  int local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int local_98;
  undefined4 local_94;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  int local_68 [26];
  
  local_b0 = 1;
  iVar8 = 1;
  iVar7 = 1;
  do {
    if (local_b0 == 0) goto LAB_004044cc;
    do {
      local_b0 = FUN_00437ea0(DAT_004495c4,&local_98);
      local_a4 = local_84;
      local_9c = local_7c;
      local_a0 = local_80;
      local_ac = local_98;
      local_a8 = local_94;
      FUN_0042a510(DAT_00449590,&local_ac);
LAB_004044cc:
      if (iVar8 != 0) {
        iVar8 = FUN_00437cb0(DAT_00449594,0,(undefined4 *)&local_d4);
        cVar6 = (char)(local_d4 >> 8);
        switch(local_d4 & 0xff) {
        case 0x21:
          if ((bStack_d2 != 0) && (bStack_d1 != 0)) {
            iVar5 = 4;
            do {
              iVar5 = iVar5 + 4;
              iVar3 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + -4 + iVar5);
              *(undefined4 *)(iVar3 + 0x20c) = 1000000;
              *(undefined4 *)(iVar3 + 0x208) = 1000000;
              *(undefined4 *)(iVar3 + 0x1fc) = 1000000;
              *(undefined4 *)(iVar3 + 0x200) = 1000000;
              *(undefined4 *)(iVar3 + 0x204) = 1000000;
            } while (iVar5 < 0x31);
          }
          break;
        case 0x23:
          if (((cVar6 == '\x02') && (bStack_d2 != 0)) && ((bStack_d1 != 0 && (DAT_00449218 == 0))))
          {
            DAT_00449210 = DAT_00449214;
          }
          break;
        case 0x2c:
          if (cVar6 == '\x02') {
            FUN_00422590();
          }
          break;
        case 0x2d:
          if (((cVar6 == '\x02') && (bStack_d2 != 0)) && (bStack_d1 != 0)) {
            DAT_00449220 = 1 - DAT_00449220;
            iVar5 = *DAT_004495c0;
            (**(code **)(*DAT_00448fb4 + 0x30))
                      ((int)*(short *)(iVar5 + 600),(int)*(short *)(iVar5 + 0x25a),
                       (int)*(short *)(iVar5 + 0x25c),(int)*(short *)(iVar5 + 0x25e));
          }
        }
        local_c3 = (undefined1)local_d4;
        local_c2 = (undefined1)(local_d4 >> 8);
        local_c4 = '\x01';
        local_c1 = (cStack_d0 << 1 | bStack_d1) << 1 | bStack_d2;
        FUN_0042a7b0(DAT_00449590,&local_c4);
      }
      if ((iVar7 != 0) && (iVar7 = FUN_0042a9f0(DAT_00449590,local_68), iVar7 == 0)) {
        piVar9 = local_68;
        for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
          *piVar9 = 0;
          piVar9 = piVar9 + 1;
        }
      }
      uVar4 = FUN_0040aa30(DAT_004495a4,&local_98,local_68);
      if (uVar4 == 2) {
        local_c8 = 10;
        uVar4 = 3;
        local_c7 = *(undefined1 *)((int)DAT_004495a4 + 0x3b0);
        local_c6 = *(undefined1 *)((int)DAT_004495a4 + 0x3b4);
        pbVar10 = &local_c8;
LAB_004047f9:
        FUN_004238a0(DAT_0044958c,(ushort)DAT_004491dc,pbVar10,uVar4);
      }
      else {
        if (uVar4 == 3) {
          local_cc = 0x2a;
          pbVar10 = &local_cc;
          uVar4 = 3;
          local_cb = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
          goto LAB_004047f9;
        }
        if (uVar4 == 4) {
          bVar1 = *(byte *)((int)DAT_004495a4 + 0x3c0);
          switch(bVar1) {
          case 0xb:
          case 0xc:
          case 0xd:
          case 0xe:
          case 0xf:
          case 0x10:
          case 0x11:
          case 0x12:
          case 0x14:
          case 0x15:
          case 0x16:
          case 0x17:
          case 0x19:
          case 0x1b:
          case 0x1c:
          case 0x1d:
          case 0x1e:
          case 0x21:
          case 0x24:
          case 0x25:
          case 0x26:
          case 0x27:
          case 0x28:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if (((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) && ((bVar2 & 4) != 0)) &&
               (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))) {
              local_cb = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              pbVar10 = &local_cc;
              uVar4 = 3;
              local_cc = bVar1;
              goto LAB_004047f9;
            }
            break;
          case 0x13:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if ((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) &&
               (((bVar2 & 4) != 0 && (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))))) {
              local_b7 = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              local_b5 = *(undefined2 *)((int)DAT_004495a4 + 0x3ba);
              pbVar10 = &local_b8;
              uVar4 = 5;
              local_b8 = bVar1;
              goto LAB_004047f9;
            }
            break;
          default:
            goto switchD_004046bd_caseD_18;
          case 0x22:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if (((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) && ((bVar2 & 4) != 0)) &&
               (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))) {
              local_bd = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              local_bf = *(undefined1 *)((int)DAT_004495a4 + 0x3b0);
              local_be = *(undefined1 *)((int)DAT_004495a4 + 0x3b4);
              pbVar10 = &local_c0;
              uVar4 = 5;
              local_c0 = bVar1;
              goto LAB_004047f9;
            }
          }
          FUN_0040ce90((int)DAT_004495a4);
        }
      }
switchD_004046bd_caseD_18:
    } while (local_b0 != 0);
    if ((iVar8 == 0) && (iVar7 == 0)) {
      FUN_0040b4c0(DAT_004495a4,&local_98);
      return;
    }
  } while( true );
}


