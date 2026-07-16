# OtRunWildFruitEvent_00016b90 Product Match

## Target

- Original: `Oregon32.exe` RVA `0x00016b90`
- Size: `0xbd` (189 bytes)
- Product symbol:
  `?OtRunWildFruitEvent_RealCpp@TrailEventRunner_00416c50@@QAEXXZ`
- Product source: `src/otwin/trail/wild_fruit_event.cpp`

## Semantic closure

The policy-clean source already used the canonical trail-event dependencies
and a genuine direct `__declspec(dllimport) SendMessageA` declaration. Its only
hard residual was the commutative sign-extension order at offsets `0x59` and
`0x5c`:

```text
original:  movsx eax,bx; movsx ecx,di; add eax,ecx
candidate: movsx ecx,bx; movsx eax,di; add eax,ecx
```

Removing the cached `plant_food` alias and reading
`g_journeyState->food_from_plants` directly in the cap predicate and capped
subtraction gives the original instruction order. This is the direct recovered
operation, adds no work, and needs no register hint, volatile access,
translation-unit shaping, or dead/redundant expression.

## Verification

Two fresh isolated VC4 `/Gd /Zl /O1` builds are in:

```text
a/checkpoint50_wild_fruit_v5_direct_global
a/checkpoint50_wild_fruit_v5_repeat2
```

Their complete 189-byte `.text` sections have the same SHA-256:

```text
FD7E86B6C9E0C7E31673E903D3CEC9C0B44DAA7A258DDE394D3B58C07BCA8ECC
```

The integrated artifact `a/checkpoint50_wild_fruit_integrated_v2` reports
`match`/`pass`: all 145 unmasked bytes agree, all 44 masked bytes are validated
global, IAT, or direct-call operands, and the `SendMessageA` import identity
agrees with `USER32.dll`.

The strict no-ASM Product graph links all 208 objects in
`a/checkpoint50_wild_fruit_product_v2`. Its source-policy audit reports zero
null import anchors, fake dependencies, volatile/compiler-entropy markers,
recovery includes, or other prohibited categories. The manifest row is
therefore promoted from `wip` to `match`.
