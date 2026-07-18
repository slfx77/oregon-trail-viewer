# General Store purchase validation frozen semantic-recovery lane

`OtValidateAndCommitGeneralStorePurchase_00007fa0` remains readable, maskless
Product C++ in
`src/otwin/trade/validate_and_commit_general_store_purchase.cpp`, SHA-256
`538c174a5b67c21119db96a7680a09ee42d1a4e8b5674e73797a1d33088d14c8`.

At the accepted `55pct-v9` `wave-remove-hunt-slot-indexed` boundary, the
3316-byte function has 528 strict-linked hard differences. The remaining
instruction-shape debt is confined to the food-subtotal schedule and signed
cash-comparison schedule; the other differences are predominantly linked
address operands whose offsets depend on those islands.

Twenty-eight meaningful policy-clean variants are retained across the four v6
waves, the v7 independent lifetime pass, and the v9 final two-island pass.
They cover accumulator ownership, signed-short promotion, field and call
evaluation order, register lifetimes, affordability predicates, and explicit
success/failure control flow. The final v9 food and cash trials regressed to
1261/3316 and 633/3316 respectively, and non-trusting restoration reproduced
the accepted object.

The readable exact-size implementation has plateaued: clean expression,
lifetime, and CFG forms do not simultaneously reproduce the original CX-to-EDI
food lifetime and `cmp edi,eax` / `jle` cash gate.

Reopen only with authentic subtotal type or abstraction evidence, cash-owner or
caller-ABI evidence, original source/PDB information, or a minimized controlled
VC4 result that predicts both schedules. Do not repeat accumulator, inline-call,
cost-first predicate, forward-label, register-hint, or volatility experiments.
