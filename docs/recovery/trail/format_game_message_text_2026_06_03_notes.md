# OtFormatGameMessageText_0001ac80 Recovery Notes

## Scope

- Target: `OtFormatGameMessageText_0001ac80`
- Binary: `Oregon32.exe`
- VA/RVA/size: `0x0041ac80` / `0x0001ac80` / `0x29d`
- Current manifest symbol: `_OtFormatGameMessageText_0001ac80_Wip`
- This pass added only a default-disabled isolated candidate:
  `src/otwin/_recovery/trail/format_game_message_text_20260603_wip.cpp`.

## Candidate

Enable with:

```powershell
-ExtraCompileFlags /DOTWIN_ENABLE_FORMAT_GAME_MESSAGE_TEXT_20260603_WIP
```

Final focused build:

```text
a\fgmt2
```

Candidate symbol:

```text
?OtFormatGameMessageText_0001ac80_Wip@TrailEventTextRuntime_0041aac0_20260603@@QAEPADH@Z
```

Map entry:

```text
0001:00059430 ?OtFormatGameMessageText_0001ac80_Wip@TrailEventTextRuntime_0041aac0_20260603@@QAEPADH@Z 1005a430 f src_otwin__recovery_trail_format_game_message_text_20260603_wip.obj
```

Candidate RVA from `diff-symbol-bytes.ps1`: `0x0005a430`.

## Result

Not promotable.

Raw diff summary for `a\fgmt2`:

```text
Original RVA:  0x0001ac80
Candidate RVA: 0x0005a430
Size:          669 bytes
Differences:   628 / 669
```

Earlier `a\fgmt1` before the `death_prefix_pending` offset correction measured
`624 / 669`, but it placed that field at `+0x3ac` instead of the original
`+0x38c`, so `a\fgmt2` is the better semantic WIP despite the slightly larger
byte diff.

## Recovered Behavior

- `this` is the trail event text runtime used by the closed
  `OtPrepareMessagePronounSet_0001aac0` source shape.
- Copies the 0x1a-byte date/name text blob from `g_journeyState + 0x124` into a
  local buffer before the two formatting passes.
- Runs two passes, passing `0` then `1` to `OtPrepareMessagePronounSet`.
- If `death_prefix_pending == 1` during the second pass, advances the local date
  blob, loads string resource `0x340`, appends the follow-up text, appends the
  copied date text, appends a space, clears `death_prefix_pending`, and uses the
  end of that prefix as the string-resource load destination.
- Loads the requested message template into the local format buffer.
- Scans for custom `@` markers with the CRT `strchr` helper at original
  `0x00430620`, rewrites each accepted marker to `%s`, and fills up to six
  `wvsprintfA` arguments.
- Known marker mappings from the original switch:
  `@2` empty string when cached pronoun mode is zero, `@A` `+0x58`,
  `@D` `+0x12`, `@H` `+0x62`, `@I` `+0x26`, `@L` `+0x44`, `@M` `+0x4e`,
  `@N` `name_pointer`, `@O` `+0x30`, `@S` `event_argument_pointer`,
  `@U` `+0x3a`, `@W` `+0x1c`, and `@n` `active_name_pointer`.
- Formats into `primary_text` at `+0x6c` on pass 0 and `secondary_text` at
  `+0x1fc` on pass 1, then calls `CharUpperBuffA(output, 1)`.
- Returns `primary_text`.

## Non-Maskable Blockers

- The compiler register plan is still different: original keeps `this` in
  `EBX`, uses `ESI/EDI/EBP` for the inline string-copy scans, and stores the
  pass counter at `[esp+0x12]`; the candidate keeps `this` in `EBP` and uses a
  different loop layout.
- The death-prefix append sequence calls CRT `strcat`/`strlen`, while the
  original has three inlined `strlen`/append blocks using `repne scas`,
  `rep movsd`, and `rep movsb`.
- The original switch/marker rewrite block is longer and lands the jump tables
  just after the function body. The candidate body is much shorter, so its jump
  tables and following code appear inside the 669-byte compare window.
- These are opcode/register/control-flow and body-size differences, not
  address/import/direct-call operand drift. No legal mask ranges are proposed.

## Changed Files

- `src/otwin/_recovery/trail/format_game_message_text_20260603_wip.cpp`
- `docs/recovery/trail/format_game_message_text_2026_06_03_notes.md`
