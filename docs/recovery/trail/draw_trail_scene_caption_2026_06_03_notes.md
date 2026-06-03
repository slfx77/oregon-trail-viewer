# OtDrawTrailSceneCaption_0002af80 Recovery Notes - 2026-06-03

Target: `OtDrawTrailSceneCaption_0002af80`

## Result

Promotable candidate found in default-disabled WIP source:

- WIP source: `src/otwin/_recovery/trail/draw_trail_scene_caption_20260603_wip.cpp`
- Enable macro: `OTWIN_ENABLE_DRAW_TRAIL_SCENE_CAPTION_20260603_DIRECT`
- Original: `Oregon32.exe` RVA `0x0002af80`, VA `0x0042af80`, size `0x12a`
- Candidate artifact: `artifacts/otmatch/capd3/otwin-match-candidates.dll`
- Candidate map: `artifacts/otmatch/capd3/otwin-match-candidates.map`
- Candidate RVA: `0x000585f0`
- Decorated symbol:
  `?OtDrawTrailSceneCaptionDirect_0042af80_RealCpp@TrailSceneCaptionState_0042af80_20260603@@QAEXPAX@Z`

The direct WinAPI import source shape reproduces the original instruction
schedule, including the previously blocked `SetBkMode` import load through
`ebp`, the `eax` caption-font global load, and the `LoadStringA` resource-id
push before the resource-module global load.

Raw diff is `57/298` bytes. All remaining differences are legal address-bearing
operands. A one-row scratch manifest with the mask below passed `1/1` against
`artifacts/otmatch/capd3`.

## Verification

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\capd3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_DRAW_TRAIL_SCENE_CAPTION_20260603_DIRECT
```

Raw diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0002af80 -Size 0x12a -CandidatePath artifacts\otmatch\capd3\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\capd3\otwin-match-candidates.map -CandidateSymbol "?OtDrawTrailSceneCaptionDirect_0042af80_RealCpp@TrailSceneCaptionState_0042af80_20260603@@QAEXPAX@Z" -DumpHex
```

Masked match:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath artifacts\otmatch\capd-caption-mask.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\capd3\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\capd3\otwin-match-candidates.map -CandidateLcmtPath artifacts\otmatch\capd3\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\otmatch\capd3\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\otmatch\capd3\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\otmatch\capd3\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Result: `All function ranges matched: 1/1`.

Default-disabled sanity build after the WIP edits:

- Artifact: `artifacts/otmatch/cap0f`
- Full manifest summary: `Function match failures: 170/856`, preserving the
  stated dirty baseline of `686/856`.

Product-tree promotion verification:

- Source: `src/otwin/trail/draw_trail_scene_caption_direct_20260603.cpp`
- Artifact: `artifacts/otmatch/pcap4/otwin-match-candidates.dll`
- Candidate RVA: `0x000585f0`
- Raw diff: `57/298`, matching the WIP closure shape.
- The promoted manifest row uses the decimal form of the legal mask below.

## Raw Diff Offsets

`0x10-0x13, 0x26-0x27, 0x42-0x45, 0x67-0x6a, 0x6f-0x72, 0x7b-0x7e, 0x81-0x83, 0x88-0x8b, 0x95-0x98, 0xb1-0xb4, 0xbf-0xc2, 0xc6-0xc9, 0x108-0x10b, 0x110-0x113, 0x11c-0x11f`

## Legal Mask Ranges

Proposed manifest mask:

`0x10-0x13 0x26-0x29 0x42-0x45 0x67-0x6a 0x6f-0x72 0x7b-0x7e 0x80-0x83 0x88-0x8b 0x95-0x98 0xb1-0xb4 0xbf-0xc2 0xc6-0xc9 0x108-0x10b 0x110-0x113 0x11c-0x11f`

- `0x10-0x13`: relocated `g_journeyState_0042af80` absolute operand.
- `0x26-0x29`: direct `rel32` call displacement to the positioned-bitmap blit helper.
- `0x42-0x45`: relocated `g_captionBrush_0042af80` absolute operand.
- `0x67-0x6a`: `FillRect` import operand.
- `0x6f-0x72`: `SetBkMode` import operand; opcode/schedule now matches.
- `0x7b-0x7e`: `SetTextColor` import operand.
- `0x80-0x83`: relocated `g_captionFont_0042af80` absolute operand; low byte happened to match in this build, but the full operand is address material.
- `0x88-0x8b`: `SelectObject` import operand.
- `0x95-0x98`: `SetTextAlign` import operand.
- `0xb1-0xb4`: relocated `g_journeyState_0042af80` reload operand.
- `0xbf-0xc2`: relocated `g_resourceModule_0042af80` absolute operand.
- `0xc6-0xc9`: `LoadStringA` import operand.
- `0x108-0x10b`: `TextOutA` import operand.
- `0x110-0x113`: restore `SetTextAlign` import operand.
- `0x11c-0x11f`: restore `SelectObject` import operand.

No opcode, register, stack-layout, branch, or instruction-order bytes are
included in the mask.

## Promotion Source

The WIP TU intentionally keeps otherwise-unused pointer declarations and extra
member declarations. Removing that context changed VC4 register allocation from
the mask-closed `57/298` shape to a non-maskable `210/298` shape. Preserve this
context during promotion or revalidate the product TU after any cleanup.

Required direct imports in the promoted TU:

```cpp
extern "C" __declspec(dllimport) int __stdcall FillRect(
    void* dc,
    const void* rect,
    void* brush);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextAlign(
    void* dc,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);
extern "C" __declspec(dllimport) int __stdcall TextOutA(
    void* dc,
    int x,
    int y,
    const char* text,
    int text_length);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
```

Function body to promote:

```cpp
void TrailSceneCaptionState_0042af80_20260603::
    OtDrawTrailSceneCaptionDirect_0042af80_RealCpp(void* dc)
{
    register void* device_context = dc;
    register TrailSceneCaptionState_0042af80_20260603* state = this;
    void* old_font;
    TrailSceneCaptionRect_0042af80_20260603 caption_rect;
    char caption_text[40];

    reinterpret_cast<PositionedBitmap_0040b7b0_Semantic*>(
        reinterpret_cast<char*>(state) +
        0x7a0 +
        (static_cast<int>(
            reinterpret_cast<TrailSceneCaptionJourney_0042af80_20260603*>(
                g_journeyState_0042af80)->scene_index) * 5 * 8))
        ->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
            device_context,
            0,
            0);

    caption_rect.left = state->caption_left_base + 3;
    caption_rect.right = state->caption_right_base - 15;
    caption_rect.top = state->caption_top_base + 5;
    caption_rect.bottom = caption_rect.top + 0x16;
    FillRect(device_context, &caption_rect, g_captionBrush_0042af80);

    SetBkMode(device_context, 1);
    SetTextColor(device_context, 0);
    old_font = SelectObject(device_context, g_captionFont_0042af80);
    register unsigned int old_align = SetTextAlign(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(caption_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    LoadStringA(
        g_resourceModule_0042af80,
        static_cast<unsigned int>(
            static_cast<int>(
                reinterpret_cast<TrailSceneCaptionJourney_0042af80_20260603*>(
                    g_journeyState_0042af80)->scene_index) + 0x70),
        caption_text,
        0x27);

    TextOutA(
        device_context,
        state->text_left + ((state->text_right - state->text_left) / 2),
        state->caption_top_base + 5,
        caption_text,
        strlen(caption_text));

    SetTextAlign(device_context, old_align);
    SelectObject(device_context, old_font);
}
```
