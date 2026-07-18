# Pace and ration button swap closure notes

`OtSwapVisiblePaceButton` (`Oregon32.exe|0x0002a510`) and
`OtSwapVisibleRationButton` (`Oregon32.exe|0x0002a550`) are complete semantic
Product C++ helpers in `src/otwin/app/ui_control_helpers.cpp`, but their remaining
VC4 register-allocation differences are frozen pending new declaration or caller
evidence.

Both originals are 61-byte, 26-instruction `__stdcall` functions. They hide the
old dialog control and show its replacement through `GetDlgItem` and
`ShowWindow`; pace uses control-ID base `0x0fde`, and rations use `0x0fd7`.
The Product source is ordinary VC4-compatible C++ and contains no ASM, `_emit`,
`volatile` shaping, fake dependency, or embedded original bytes.

## Bound results

- Original EXE SHA-256:
  `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`.
- Historical closure candidate SHA-256:
  `a70098a3f21f5defeb6ab782b7a353e4ba73150b66e932ad8f9d09809d35e18f`.
- Current reviewed v6 candidate SHA-256:
  `882333b40b1f9db1817b4ee7e227676bf426fd0dc501e3cc54e8c0be5d1e9662`.
- Product source SHA-256:
  `1b64bb2d798f0ef1b77e7120fd827de5fea59cb17bef5b06c2790516b8202b8b`.
- Pace candidate-function SHA-256:
  `79bd82ab63d2f7590fb83d5d53dcc2d42c04b98aca92a96b7438713bdbff5ea9`.
- Ration candidate-function SHA-256:
  `06b5d82fc19df5122c9ef8eba22cca43ed5d9630baab7958d7c03e89d88fe64d`.

The pace helper has the exact instruction topology and size. Its reviewed import
mask leaves 6 hard differences over 53 compared bytes, all caused by a stable
EBX/ESI role swap between the dialog handle and cached `GetDlgItem` import.
Seven declaration/lifetime variants plus the final strict-`HWND` type trial did
not improve that baseline.

The ration helper has 18 hard differences over all 61 unmasked bytes. Its
per-function hash changed from the historical closure build when unrelated
linked layout changed, so the current v6 schema-4 verifier result was reviewed
and rebound; the size and strict residual are unchanged. Six
declaration/lifetime trials plus strict-`HWND` direct and typed-cache trials did
not improve its eligible baseline; the typed-cache trial's diagnostic operand
shape is not an accepted mask.

The official source-shape runner restored the exact source and passed its
non-trusting object/candidate/map boundary after every batch. The detailed
read-only audit and compiled evidence are under
`artifacts/otmatch/sessions/55pct-v2/implementation-plans/button-swap-closure/`.

## Revisit condition

Reopen either helper only when recovered source, a canonical shared declaration,
or caller ABI evidence changes the authentic dialog/import lifetime graph. Do
not repeat register hints, declaration-order permutations, delayed assignments,
strict handle spellings, explicit `ShowWindow` pointers, or diagnostic masks.
