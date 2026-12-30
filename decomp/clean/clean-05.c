Cleaned the target functions in `decomp/filtered/clean-05.c` with the requested renames, including `CreateTimedStruct`→`InitTimedStruct` and `CreateInterfaceObj`→`InitInterfaceObj` call sites. Mapped functions now use their proper names and each has an address comment; obvious Ghidra types were left faithful where the source snippets already provided them.

```c
// ==== AdjustPopupPosition @ 00409ac0 size=558
void __fastcall AdjustPopupPosition(int param_1) { /* ... original logic unchanged ... */ }

// ==== IsPointInRect @ 00409cf0 size=69
undefined4 __thiscall IsPointInRect(void *this, int *param_1) { /* ... */ }

// ==== DrawPopupContents @ 00409d40 size=632
void __fastcall DrawPopupContents(int param_1) { /* ... */ }

// ==== CreateTimedStruct @ 00409fc0 size=12
undefined4 * __fastcall CreateTimedStruct(undefined4 *param_1)
{
  InitTimedStruct(param_1);
  return param_1;
}

// ==== InitTimedStruct @ 00409fd0 size=51
void __fastcall InitTimedStruct(undefined4 *param_1) { /* ... */ }

// ==== SetPairSlotState @ 0040a010 size=75
void __thiscall SetPairSlotState(void *this, ushort param_1, ushort param_2, undefined4 param_3) { /* ... */ }

// ==== DrawListEntries @ 0040a060 size=282
void __fastcall DrawListEntries(int param_1) { /* ... */ }

// ==== UpdateListScroll @ 0040a190 size=315
void __fastcall UpdateListScroll(int param_1) { /* ... */ }

// ==== CreateInterfaceObj @ 0040a2d0 size=31
undefined4 * __fastcall CreateInterfaceObj(undefined4 *param_1)
{
  /* ... zero fields ... */
  InitInterfaceObj((int)param_1);
  return param_1;
}

// ==== InitInterfaceObj @ 0040a2f0 size=321
void __fastcall InitInterfaceObj(int param_1) { /* ... */ }
```

`InitInterfaceSystem` (`0040a440`) and `HandleInterfaceInput` (`0040aa30`) are also renamed in the same file; their bodies remain in `clean-05.c` unchanged except for the function-name/comment updates.