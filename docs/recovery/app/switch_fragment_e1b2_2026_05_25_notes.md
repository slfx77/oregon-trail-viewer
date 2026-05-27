# OtSwitchCaseFragment_0040e1b2 Extra Probe Notes

Target: original RVA `0x0000e1b2`, size `0x3f`.

Owned WIP TU: `src/otwin/_recovery/app/switch_fragment_e1b2_extra_wip.cpp`.

## Candidate shapes

Added five no-ASM/no-`_emit` C++ candidates:

- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate1`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate2`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate3`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate4`
- `OtSwitchCaseFragment_0040e1b2_ExtraCandidate5`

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

## Conclusion

Plain C++ captures the semantics and can reproduce the core `[ebp+14]` / `[ebp+8]` load cluster when frame-pointer omission is disabled, but a normal standalone function cannot match this fragment as mask-only because the original is a switch-case subrange inside a caller that already owns the `esi`/`edi` saves and common epilogue. Closing this exact 63-byte row likely needs promotion inside the real parent function shape or a non-semantic scaffold/hybrid, not an ordinary isolated C++ function.
