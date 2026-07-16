# OtToggleMenuItemCheckState Recovery Notes

## Result

- Original RVA / size: `0x00005720` / `0x4a`.
- Product symbol:
  `?OtToggleMenuItemCheckState_RealCpp@RuntimeWindowState_00405720@@QAEXIH@Z`.
- Product source: `src/otwin/app/toggle_menu_item_check_state.cpp`.
- Coverage credit: 31 instructions.
- All 54 compared bytes match. The 20 masked bytes are the five complete
  USER32 IAT operands for `GetMenu`, `GetSubMenu`, `GetMenuState`,
  `CheckMenuItem`, and `DrawMenuBar`.

## Source-Shaping Finding

The remaining eleven hard bytes were one coherent register-allocation and
argument-scheduling difference: the clean candidate held the submenu in EBX
and the menu item in EDI, while the original used EDI and EBX respectively.
Declaring the command/menu item as `int`, which is the natural Win32 command-ID
domain used by this method, produces the original allocation. VC4 then loads
the item before the flags push and emits both later calls exactly.

The final source uses ordinary locals and direct Win32 calls. It has no ASM,
embedded bytes, `register`, `volatile`, dummy work, or translation-unit
context dependency.
