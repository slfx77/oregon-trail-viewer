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

## Diff Interpretation

- Register byte drift usually means allocator pressure or declaration/order mismatch.
- Short-vs-long jumps usually means the wrong optimization level or branch shape.
- Four-byte IAT/data/global/call-target address differences can be masked after instruction structure matches.
- Do not mask opcode, register, displacement, stack-layout, or branch-condition differences.

Detailed examples live in `docs/coaxing-playbook.md` and `docs/exact-to-semantic-backlog.md`.
