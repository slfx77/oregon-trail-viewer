# Daily trail status Product recovery

Target: `FUN_00419660_00019660`, Oregon32.exe RVA `0x19660`, size
`0xdf`, 61 instructions.

The former byte-matching recovery source used `register` locals, a volatile
uninitialized fallback word, a null synthetic import pointer, and an empty
diagnostic string. Those constructs were not eligible for Product credit.

The original invalid-month call target is the real KERNEL32
`FatalAppExitA(UINT, LPCSTR)` import, and the original string at VA `0x439d60`
is `Error initializing date: bad month`. This explains the stack shape without
synthetic entropy: the switch has a separate `message_band` output assigned by
all valid month cases, while the default invokes the terminating fatal-exit
API. Every path that continues beyond the switch has therefore assigned the
output normally.

The Product implementation in
`src/otwin/trail/trail_daily_status_message.cpp` reproduces all 223 bytes and
61 instructions with ordinary C++, direct imports, the genuine diagnostic,
and no ASM, `register`, volatile state, or fake dependencies.

Focused verification is under `a/root_daily_status_focus`:

- matcher: 1/1 pass;
- mask audit: 8/8 ranges and 32/32 bytes fully validated;
- no partial, unexplained, debt-bearing, or full-function masks.

The eight masks cover only the two embedded-date initializer calls, switch
table address, diagnostic string address, `FatalAppExitA` IAT operand, and
three direct random-helper calls.
