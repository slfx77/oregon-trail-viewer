#pragma once

#include <filesystem>

namespace otresdump {

// Walks every PE resource in `executable_path` and writes each entry as raw
// bytes to `<output_directory>/<rt_dir>/<id_or_name>.<ext>`.
//
// The directory layout mirrors the PE resource directory: one subdirectory per
// resource type (canonical lowercase name for the standard RT_* set, hex form
// for unknown numeric types, name_<text> for string-typed types). Each entry
// becomes one file containing the unmodified `LockResource` payload.
//
// File extensions are picked by content sniffing where it is unambiguous: BMP
// for `BM`-prefixed RT_BITMAP, WAV for `RIFF...WAVE` RT_RCDATA, MID for
// `MThd`, ICO for `\0\0\1\0` GROUP_ICON streams. Otherwise `.bin`.
//
// Returns the number of resources written. Throws on I/O or PE-load failure.
int RunDumpAllRawMode(const std::filesystem::path& executable_path,
                      const std::filesystem::path& output_directory);

// Walks every PE resource in `executable_path` and emits a Microsoft RC script
// at `rc_output_path` that references the on-disk dump produced by
// RunDumpAllRawMode. The script uses raw-passthrough syntax (`<id> <typenum>
// "path"`) for every entry so the rc.exe -> .res -> link.exe pipeline writes
// each payload verbatim, preserving byte identity with the original PE's
// resource section.
//
// Paths in the script are expressed relative to the .rc file's parent
// directory, so the recommended layout is:
//   resources/otwin32/oregon32_exe/oregon32.rc          <- emitted here
//   resources/otwin32/oregon32_exe/rt_rcdata/...        <- dumped here
//
// One LANGUAGE statement per distinct language found in the PE, with all
// resources for that language grouped under it.
//
// Returns the number of resource lines emitted. Throws on I/O or PE-load
// failure.
int RunEmitRcMode(const std::filesystem::path& executable_path,
                  const std::filesystem::path& rc_output_path);

// Emits a Microsoft .res file at `res_output_path` containing every readable
// resource entry from `executable_path` with its payload bytes verbatim. Entries
// enumerated by Windows but rejected by FindResourceExW are reported and skipped.
// The .res can be fed directly to link.exe (or cvtres.exe) without going through
// rc.exe, so standard typed resources (BITMAP, ICON, DIALOG, MENU, STRING,
// VERSION, ...) are preserved exactly as they appear in the original PE.
//
// This is the canonical re-embed path for byte-identical payload matching.
// Set `preserve_resource_order` to write .res records in ascending order of
// their original mapped PE payload addresses. VC4 link.exe uses that input
// order for the resource payload area, which is needed to reproduce the raw
// .rsrc layout rather than only the resource identities and payload hashes.
// The --emit-rc skeleton is a human-readable companion artifact only.
//
// Returns the number of resource entries written. Throws on I/O or PE-load
// failure.
int RunEmitResMode(const std::filesystem::path& executable_path,
                   const std::filesystem::path& res_output_path,
                   bool preserve_resource_order = false);

}  // namespace otresdump
