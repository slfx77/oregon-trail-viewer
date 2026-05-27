# VC4 Source-Shaping Patterns

Read this before trying to close residual byte drift.

## Known Constraints

- Match work uses VC4 32-bit MSVC. Modern MSVC output is not authoritative.
- Readable C++ and `_exact/<subsystem>` files compile with `/O1`; `_exact/generated` compiles with `/Od`.
- Old MSVC syntax only: no C++11 constructs.
- Globals usually need one `extern "C" <type> NAME = 0;` definition somewhere in the candidate link image. Additional TUs should declare, not define.
- Partial source in a shared TU can change codegen for sibling functions. Isolate WIP until byte-closed.

## Productive Levers

- Translate Ghidra literally first, including short/int promotions, expression order, and apparent redundant temporaries.
- Prefer direct member/global accesses when Ghidra pointer aliases look synthetic.
- Match global reload behavior; do not pre-cache globals unless the original clearly does.
- Try `register` on locals that the original keeps in EBX/ESI/EDI.
- Change local declaration order to match first-live order in the original.
- For 16-bit event arithmetic, an explicit signed accumulator can change VC4's BX/DI assignment without making the source unreadable. Example pattern: store the updated `short` in one local, copy it into an `int` accumulator, then add the second `short` before the cap/compare. This closed the Wild Fruit event where simpler declaration-order and `register` hints did not.
- Use scoped pragmas when needed:

```cpp
#pragma optimize("s", off)
#pragma optimize("t", on)
// function body
#pragma optimize("", on)
```

- Use intermediate temporaries or inline expressions based on the original instruction schedule.
- Reorder branches to match original jump orientation and shared epilogue shape.
- Use `volatile` function pointers only when the original reloads an indirect target that VC4 wants to cache.
- Match the original call form before applying import tricks. A direct `__declspec(dllimport)` call can reproduce some original IAT schedules, while other functions need an explicit function-pointer local and `call ecx`/`call ebp` shape. Do not assume a trick that closed one `LoadStringA` caller transfers to another; verify the disassembly.
- Treat argument setup as a first-class schedule target. Caching an argument local can make VC4 load it too early; removing the cache can make VC4 delay it too far and reorder unrelated pushes. If a row is down to a single push/load inversion after a few source-only attempts, record the residual instead of masking it.
- Tiny residual counts can be misleading. A small function row may point at placeholder WIP code while the original is a compiler-generated epilogue slice. Do not promote by reanchoring to `_exact/generated` bytes unless the candidate comes from readable owner/helper source.

## Diff Interpretation

- Register byte drift usually means allocator pressure or declaration/order mismatch.
- Short-vs-long jumps usually means the wrong optimization level or branch shape.
- Four-byte IAT/data/global/call-target address differences can be masked after instruction structure matches.
- Do not mask opcode, register, displacement, stack-layout, or branch-condition differences.
- During the WIP-drain phase, full manifest summaries are expected to fail for deliberate WIP rows. Check that non-WIP rows still match and that `WIP semantic conversion*` count equals the failure count after each promotion.
- Re-run the blank-RVA reanchor helper after adding or removing candidate source; `write_char` and generated EH slices can shift with any TU layout change.

Detailed examples live in `docs/coaxing-playbook.md` and `docs/exact-to-semantic-backlog.md`.
