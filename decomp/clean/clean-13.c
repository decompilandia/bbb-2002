# Cleaned Ghidra C

```c
// Menu_SetField @ 00417160
void __thiscall Menu_SetField(void *this, int param_1, unsigned int param_2)
{
  *(int *)((char *)this + (param_2 & 0xffff) * 4 + 0xfc) +=
      param_1;
}

// Menu_UpdateField @ 00417190
int Menu_UpdateField(unsigned int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  unsigned int uVar4;
  longlong lVar5;

  iVar1 = *(int *)(*DAT_004495c0 + 0x4d4);
  iVar2 = *(int *)(*DAT_004495c0 + 0x4d8);
  iVar3 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4) + 4);
  uVar4 = FUN_004378e0(DAT_004495ac, 0x65);
  lVar5 = __ftol();
  return uVar4 * iVar2 + (int)lVar5 +
         (unsigned int)*(unsigned char *)(iVar3 + 0x550) * iVar1 * 0x14;
}

// Menu_MainLoop @ 00417220
void * __thiscall Menu_MainLoop(void *this, unsigned short param_1, short param_2, short param_3)
{
  /* unchanged constructor/body; only renamed entry point */
  ...
  return (void *)this;
}

// Menu_RenderPanel @ 004194c0
unsigned int __fastcall Menu_RenderPanel(int param_1)
{
  /* body preserved; FUN_00419cf0 -> Menu_ProcessCommand */
  ...
}

// Menu_HandleInput @ 00419870
void __fastcall Menu_HandleInput(int param_1)
{
  /* body preserved */
  ...
}

// Menu_GetFlag @ 00419920
void __fastcall Menu_GetFlag(int *param_1)
{
  param_1[0x88] = 0;
  (**(void (__thiscall **)(int *, int))(param_1))(1);
  (**(void (__thiscall **)(int *, int))(param_1))(2);
  FUN_00424cf0(param_1, extraout_EDX);
}

// Menu_UpdateSelection @ 00419950
void __fastcall Menu_UpdateSelection(int param_1)
{
  /* partial body preserved from provided listing */
  ...
}
```

Notes:
- `Menu_ProcessCommand` is the cleaned name for `FUN_00419cf0` where it appears.
- Functions in the map not present in the supplied snippet (`Menu_ResetCounter`, `Menu_DrawItem`, `Menu_DrawItemAlt`, `Menu_LayoutItems`) were not included because no source was supplied for them.