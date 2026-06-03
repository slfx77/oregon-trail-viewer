# OtSwitchCaseFragment_0040e1b2 Extra Probe Notes

Target: original RVA `0x0000e1b2`, size `0x3f`.

Owned WIP TU: `src/otwin/_recovery/app/switch_fragment_e1b2_extra_wip.cpp`.

## Candidate shapes

Added six no-ASM/no-`_emit` C++ candidates:

- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate1`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate2`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate3`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate4`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate5`
- `OtSwitchCaseFragment_0040e1b2_ParentFrameCandidate6`

All model the readable `WM_INITDIALOG` case behavior:

1. Set `g_tradeSelectionDialogInitialized_0040e1b2 = 1`.
2. Call `LoadCursorA(0, 0x7f02)` through the recovery function pointer.
3. Pass the cursor to `SetCursor`.
4. Use the first and fourth stdcall arguments as dialog window and state.
5. Call `SetWindowLongA(window, 8, state)`.
6. Call the `0x40e350` dependency stand-in.
7. Return zero.

## Result

No mask-only candidate closed.

Best raw scan results from `artifacts/otmatch/vc40/wip-alt-candidates-e1b2-extra-scan.csv`:

| Symbol | Raw diff |
| --- | ---: |
| `_OtSwitchCaseFragment_0040e1b2_ExtraCandidate1@16` | 56 / 63 |
| `_OtSwitchCaseFragment_0040e1b2_ExtraCandidate2@16` | 56 / 63 |
| `_OtSwitchCaseFragment_0040e1b2_ExtraCandidate3@16` | 56 / 63 |
| `_OtSwitchCaseFragment_0040e1b2_ExtraCandidate4@16` | 57 / 63 |
| `_OtSwitchCaseFragment_0040e1b2_ExtraCandidate5@16` | 57 / 63 |
| `_OtSwitchCaseFragment_0040e1b2_ParentFrameCandidate6@16` | 60 / 63 at symbol entry |

Fresh 2026-06-02 build output was `artifacts/otmatch/agent-switch-e1b2`.
The current manifest symbol remains `_OtSwitchCaseFragment_0040e1b2_Wip`
at 61 / 63 raw diff.

`ParentFrameCandidate6` is a parent-switch-shaped probe under
`#pragma optimize("y", off)`. The decorated function starts at candidate
RVA `0x00039ee0`; its `case 0x110` body starts at function offset `0x25`
(`0x00039f05`). Comparing that subrange to original RVA `0x0000e1b2`
gives 24 / 63 raw diff:

```text
All diff offsets: 0x2, 0x3, 0x4, 0x5, 0x13, 0x14, 0x15, 0x16,
0x1a, 0x1b, 0x1c, 0x1d, 0x2a, 0x2b, 0x2c, 0x2d, 0x31, 0x32,
0x33, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e
```

Decimal address/call ranges that would be legitimate relocation masks if
the control-flow shape closed:

- `2-5`: initialized-dialog global abs32.
- `19-22`: `LoadCursorA` function-pointer/IAT abs32.
- `26-29`: `SetCursor` function-pointer/IAT abs32.
- `42-45`: `SetWindowLongA` function-pointer/IAT abs32.
- `49-52`: direct call displacement to the dependency stand-in.

The remaining decimal range `58-62` is not mask-valid: the candidate emits
`pop edi; pop esi; pop ebp; ret 10h`, while the original emits
`jmp 0x0040e2eb` into the real parent's common epilogue.

The first three candidates keep the cursor/setup order compact, but VC4 emits standalone callee-save setup and reads arguments through `esp`:

```asm
push esi
push edi
...
mov edi,dword ptr [esp+18h]
mov esi,dword ptr [esp+0Ch]
...
pop edi
pop esi
ret 10h
```

The frame-pointer candidates recover the original argument-load instructions:

```asm
mov edi,dword ptr [ebp+14h]
mov esi,dword ptr [ebp+8]
```

but still introduce standalone-function frame/callee-save bytes before the cursor calls:

```asm
push ebp
mov ebp,esp
push esi
push edi
```

and finish with `pop edi; pop esi; pop ebp; ret 10h` instead of the original fragment's `jmp` into the parent's common epilogue.

The parent-frame probe removes the extra prologue bytes from the compared
case-body subrange and recovers the original `[ebp+14]` / `[ebp+8]` loads,
but VC4 still gives the small synthetic parent a local epilogue rather than
the original far common-epilogue jump.

## Conclusion

Plain C++ captures the semantics and can reproduce the core `[ebp+14]` / `[ebp+8]` load cluster when frame-pointer omission is disabled, but a normal standalone function cannot match this fragment as mask-only because the original is a switch-case subrange inside a caller that already owns the `esi`/`edi` saves and common epilogue. Closing this exact 63-byte row likely needs promotion inside the real parent function shape or a non-semantic scaffold/hybrid, not an ordinary isolated C++ function.
