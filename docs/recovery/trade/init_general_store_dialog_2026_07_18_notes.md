# OtInitGeneralStoreDialog VC4 closure

OtInitGeneralStoreDialog_00008ca0 at original RVA 0x00008ca0 is recovered
as readable product C++ in
src/otwin/trade/init_general_store_dialog.cpp.

The closing source detail was materializing the parent-relative x and y
coordinates before SetWindowPos. Visual C++ 4.0 then emits the original
ECX/EDX coordinate schedule, the 0x14-byte local frame, and the complete
0x2c4-byte function body. This includes the allocation-failure return,
seven implicit bitmap-member constructions, rectangle construction, all seven
unwind funclets, route artwork loads, property installation, and control
resizing.

## 55pct-v5 evidence

- Baseline run: 20260717T235300074Z-2362348b
- Variant: xy-scalar-initializers
- Source-shape results:
  artifacts/otmatch/sessions/55pct-v5/lanes/a002-init-general-store/results.csv
- Focused candidate:
  artifacts/otmatch/sessions/55pct-v5/lanes/a002-init-general-store/audit-vc40/otwin-match-candidates.dll
- Original comparison: 200 raw differences across 708 bytes
- Validated mask: 51 complete four-byte address operands, 204 bytes total
- Hard comparison: 0 differences across 504 unmasked bytes
- Source SHA-256:
  fbd6e4f08712096261b95ca866b693dd51bfec4add87537a10be25cc778be656
- Original raw function SHA-256:
  671f849b65dca76e57b3d90214b49ee7bd968afa1c016ac1616bd022b8b5f743
- Candidate raw function SHA-256:
  1d98c1afbd4c00f6f92fe52b679c9302eabcda99c5d61bf2a829b715f83bcf7f
- Normalized function SHA-256, both sides:
  3dfec6534dd3e4de27bd67b7dabc43710833fa5304cfccac6f316ff69b70f4d8

The four mask bytes that happen to compare equal are still included because
the mask records complete operands, never selected differing bytes.

The fixed structural classifier independently reports 205 original and 205
candidate instructions: 154 exact, 51 paired-address-only, zero structural,
zero drift, and zero mismatch islands. Two additional byte-exact internal
branch operands are paired but correctly remain unmasked.

## Address-operand audit

The masked operands have matching instruction positions and semantic targets:

- the generated VC4 exception-handler target;
- GetParent, GetClientRect, SetWindowPos, MessageBoxA, PostQuitMessage, and
  SetWindowLongA imports;
- the layout, populate, total, and resize helpers;
- VC4 operator new, bitmap/rectangle constructors, bitmap destructors, and
  the member resource-load methods;
- the resource/application module, active route, and allocation-message
  globals.

Original targets include 0x00408f80, 0x00407a10, 0x00409560, 0x00430a40,
0x0040b720, 0x0040b710, 0x0040b760, 0x0040ba40, 0x0040b870, 0x0040b690,
and 0x00401ed0, matching the candidate relocation symbols. No instruction,
literal, branch condition, or non-address data is masked.
