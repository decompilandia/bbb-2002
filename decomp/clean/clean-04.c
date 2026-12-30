# BBB 2002 Decompilation Clean: Renamed Functions

All functions renamed per the provided map. Brief address comment added at each function. Logic preserved; types kept as original.

---

## 0x00404330 – ResetTransientState

```c
// 0x00404330 - ResetTransientState
void ResetTransientState(void)
{
    DAT_00449218 = 1;
    return;
}
```

---

## 0x00404340 – SetTimeScale

```c
// 0x00404340 - SetTimeScale
void SetTimeScale(void)
{
    longlong lVar1;
    
    DAT_00449218 = 0;
    lVar1 = FUN_0042b660(DAT_0044ba00);
    DAT_004491f8 = (int)lVar1;
    DAT_004491fc = (int)((ulonglong)lVar1 >> 0x20);
    return;
}
```

---

## 0x00404370 – ApplyEntityVisualUpdate

```c
// 0x00404370 - ApplyEntityVisualUpdate
void ApplyEntityVisualUpdate(void)
{
    int *piVar1;
    uint uVar2;
    int iVar3;
    uint uVar4;
    
    uVar2 = 1;
    uVar4 = 1;
    iVar3 = DAT_0044958c;
    if (1 < *(uint *)(DAT_0044958c + 0x38)) {
        do {
            piVar1 = *(int **)(*(int *)(iVar3 + 0x40) + uVar2 * 4);
            if ((((piVar1 != (int *)0x0) && (0x4f < *(ushort *)(piVar1 + 2))) &&
                (*(ushort *)(piVar1 + 2) < 0xeb)) &&
                (((*(byte *)((int)piVar1 + 0x12) & 4) == 0 && ((*(byte *)(piVar1[1] + 0x13) & 0x1e) != 0)))
                ) {
                (**(code **)(*piVar1 + 0x24))();
                iVar3 = DAT_0044958c;
            }
            uVar4 = uVar4 + 1;
            uVar2 = uVar4 & 0xffff;
        } while (uVar2 < *(uint *)(iVar3 + 0x38));
    }
    return;
}
```

---

## 0x004043d0 – MarkEntitiesDirty

```c
// 0x004043d0 - MarkEntitiesDirty
void MarkEntitiesDirty(void)
{
    int *piVar1;
    uint uVar2;
    int iVar3;
    uint uVar4;
    
    uVar2 = 1;
    uVar4 = 1;
    iVar3 = DAT_0044958c;
    if (1 < *(uint *)(DAT_0044958c + 0x38)) {
        do {
            piVar1 = *(int **)(*(int *)(iVar3 + 0x40) + uVar2 * 4);
            if ((((piVar1 != (int *)0x0) && (0x4f < *(ushort *)(piVar1 + 2))) &&
                (*(ushort *)(piVar1 + 2) < 0xeb)) && ((*(byte *)((int)piVar1 + 0x12) & 4) != 0)) {
                (**(code **)(*piVar1 + 0x78))(0xffffffff,0xffffffff,0xffffffff);
                iVar3 = DAT_0044958c;
            }
            uVar4 = uVar4 + 1;
            uVar2 = uVar4 & 0xffff;
        } while (uVar2 < *(uint *)(iVar3 + 0x38));
    }
    return;
}
```

---

## 0x00404430 – SetDaysPerTick

```c
// 0x00404430 - SetDaysPerTick
void SetDaysPerTick(int param_1)
{
    DAT_00449210 = (DAT_00449210 * param_1) / DAT_00449214;
    DAT_00449214 = param_1;
    return;
}
```

---

## 0x00404460 – Game_InputAndEventPump

```c
// 0x00404460 - Game_InputAndEventPump
void Game_InputAndEventPump(void)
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
        } while (local_b0 != 0);
        if ((iVar8 == 0) && (iVar7 == 0)) {
            FUN_0040b4c0(DAT_004495a4,&local_98);
            return;
        }
    } while( true );
}
```

---

## 0x00404890 – Game_UpdateEntities

```c
// 0x00404890 - Game_UpdateEntities
undefined4 Game_UpdateEntities(void)
{
    FILE *pFVar1;
    int iVar2;
    int iVar3;
    int local_c;
    uint local_8;
    int local_4;
    
    pFVar1 = FUN_0042a170(0x4490b8,(byte *)s__TYPES__00444134);
    if (pFVar1 == (FILE *)0x0) {
        return 0;
    }
    FUN_00438791((char *)&local_c,4,1,(int *)pFVar1);
    FUN_00438791((char *)&local_8,4,1,(int *)pFVar1);
    DAT_004491c8 = (char *)FUN_00429480(&DAT_00449350,local_8 * 2,
                                        s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x265);
    if (DAT_004491c8 == (char *)0x0) {
        return 0;
    }
    iVar3 = 0;
    if (0 < local_c) {
        do {
            FUN_00438791((char *)&local_4,4,1,(int *)pFVar1);
            if (local_4 < 1) {
            LAB_00404952:
                if ((local_4 < 0x50) || (0xea < local_4)) {
                    iVar2 = FUN_00404e10(pFVar1,local_4);
                }
                else {
                    iVar2 = FUN_00404eb0(pFVar1,local_4);
                }
            }
            else if (local_4 < 0xd) {
                iVar2 = FUN_00404bf0(pFVar1,local_4);
            }
            else {
                if (local_4 != 0xd) goto LAB_00404952;
                iVar2 = FUN_00404d30(pFVar1,0xd);
            }
            if (iVar2 == 0) {
                return 0;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < local_c);
    }
    FUN_00438791(DAT_004491c8,2,local_8,(int *)pFVar1);
    FUN_004388a8(pFVar1);
    return 1;
}
```

---

## 0x004049b0 – Game_GetFlag

```c
// 0x004049b0 - Game_GetFlag
void Game_GetFlag(int *param_1,char *param_2)
{
    FUN_00438791(param_2,1,1,param_1);
    return;
}
```

---

## 0x004049d0 – Game_HandleEvent

```c
// 0x004049d0 - Game_HandleEvent
void Game_HandleEvent(int *param_1,int param_2)
{
    char *pcVar1;
    int iVar2;
    int *piVar3;
    
    FUN_00438791((char *)(param_2 + 0x4ec),1,1,param_1);
    pcVar1 = (char *)(param_2 + 4);
    FUN_00438791(pcVar1,0x60,1,param_1);
    iVar2 = 0;
    if (*(char *)(param_2 + 0x4ec) != '\0') {
        do {
            iVar2 = iVar2 + 1;
            *(undefined4 *)pcVar1 =
                 *(undefined4 *)
                  (*(int *)(DAT_0044b9fc + 0x1480c + *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) + 4 +
                  (uint)*(ushort *)(pcVar1 + 10) * 0x14);
            pcVar1 = pcVar1 + 0x10;
        } while (iVar2 < (int)(uint)*(byte *)(param_2 + 0x4ec));
    }
    FUN_00438791((char *)(param_2 + 100),0x80,1,param_1);
    FUN_00438791((char *)(param_2 + 0xe4),0x400,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4ee),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4ef),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4e8),2,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4ea),2,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f0),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f1),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4ed),1,1,param_1);
    piVar3 = (int *)(param_2 + 0x4e4);
    FUN_00438791((char *)piVar3,4,1,param_1);
    *piVar3 = DAT_004491c8 + *piVar3 * 2;
    return;
}
```

---

## 0x00404b10 – Game_UpdateUI

```c
// 0x00404b10 - Game_UpdateUI
void Game_UpdateUI(int *param_1,int param_2)
{
    FUN_00438791((char *)(param_2 + 0x4f8),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f9),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f4),2,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f6),2,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4fa),6,1,param_1);
    FUN_00438791((char *)(param_2 + 0x500),6,1,param_1);
    return;
}
```

---

## 0x00404b90 – Game_CheckEndCondition

```c
// 0x00404b90 - Game_CheckEndCondition
void Game_CheckEndCondition(int *param_1,int param_2)
{
    FUN_00438791((char *)(param_2 + 0x526),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x524),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x525),1,1,param_1);
    FUN_00438791((char *)(param_2 + 0x4f4),0x30,1,param_1);
    return;
}
```

---

## 0x00404bf0 – Game_MainTick

```c
// 0x00404bf0 - Game_MainTick
bool Game_MainTick(int *param_1,uint param_2)
{
    char *pcVar1;
    int iVar2;
    
    pcVar1 = (char *)FUN_00429480(&DAT_00449350,0x554,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                    0x2e7);
    if (pcVar1 == (char *)0x0) {
        return false;
    }
    Game_GetFlag(param_1,pcVar1);
    Game_HandleEvent(param_1,(int)pcVar1);
    Game_UpdateUI(param_1,(int)pcVar1);
    FUN_00438791(pcVar1 + 0x508,0x10,1,param_1);
    FUN_00438791(pcVar1 + 0x518,0x20,1,param_1);
    FUN_00438791(pcVar1 + 0x548,1,1,param_1);
    FUN_00438791(pcVar1 + 0x549,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54a,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54b,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54c,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54d,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54e,1,1,param_1);
    FUN_00438791(pcVar1 + 0x54f,1,1,param_1);
    FUN_00438791(pcVar1 + 0x550,1,1,param_1);
    FUN_00438791(pcVar1 + 0x538,0x10,1,param_1);
    iVar2 = FUN_00423b90(DAT_0044