#include "raw_resource_dump.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace otresdump {

namespace {

using DWORD = unsigned long;
using WORD = unsigned short;
using LONG_PTR = std::intptr_t;
using HMODULE = void*;
using HRSRC = void*;
using HGLOBAL = void*;

using EnumResTypeProcW = int(__stdcall*)(HMODULE module, wchar_t* type, LONG_PTR param);
using EnumResNameProcW = int(__stdcall*)(HMODULE module, const wchar_t* type,
                                         wchar_t* name, LONG_PTR param);
using EnumResLangProcW = int(__stdcall*)(HMODULE module, const wchar_t* type,
                                         const wchar_t* name, WORD language,
                                         LONG_PTR param);

extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryExW(
    const wchar_t* file_name, void* file_handle, DWORD flags);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE module);
extern "C" __declspec(dllimport) HRSRC __stdcall FindResourceExW(
    HMODULE module, const wchar_t* type, const wchar_t* name, WORD language);
extern "C" __declspec(dllimport) HGLOBAL __stdcall LoadResource(
    HMODULE module, HRSRC resource);
extern "C" __declspec(dllimport) void* __stdcall LockResource(HGLOBAL resource);
extern "C" __declspec(dllimport) DWORD __stdcall SizeofResource(
    HMODULE module, HRSRC resource);
extern "C" __declspec(dllimport) int __stdcall EnumResourceTypesW(
    HMODULE module, EnumResTypeProcW callback, LONG_PTR param);
extern "C" __declspec(dllimport) int __stdcall EnumResourceNamesW(
    HMODULE module, const wchar_t* type, EnumResNameProcW callback, LONG_PTR param);
extern "C" __declspec(dllimport) int __stdcall EnumResourceLanguagesW(
    HMODULE module, const wchar_t* type, const wchar_t* name,
    EnumResLangProcW callback, LONG_PTR param);

constexpr DWORD kLoadLibraryAsDataFile = 0x00000002u;
constexpr DWORD kLoadLibraryAsImageResource = 0x00000020u;

// Identifier from the PE resource directory: either a 16-bit numeric ID or a
// wide string name. EnumResourceTypesW/EnumResourceNamesW pass either a string
// pointer or `MAKEINTRESOURCE(id)` packed into the same `wchar_t*` slot, so we
// inspect the high bits to discriminate.
struct ResourceId {
    bool is_numeric = false;
    std::uint16_t numeric = 0;
    std::wstring name;

    static ResourceId From(const wchar_t* raw) {
        ResourceId id;
        const auto bits = reinterpret_cast<std::uintptr_t>(raw);
        if ((bits & ~static_cast<std::uintptr_t>(0xffffu)) == 0) {
            id.is_numeric = true;
            id.numeric = static_cast<std::uint16_t>(bits & 0xffffu);
        } else {
            id.is_numeric = false;
            id.name = raw;
        }
        return id;
    }
};

struct ResourceEntry {
    ResourceId type;
    ResourceId name;
    WORD language = 0;
    std::uintptr_t data_address = 0;
};

struct EnumerationContext {
    HMODULE module = nullptr;
    std::vector<ResourceEntry>* entries = nullptr;
    ResourceId* current_type = nullptr;
    ResourceId* current_name = nullptr;
    std::exception_ptr captured_exception;
};

int __stdcall LanguageCallback(HMODULE module, const wchar_t* type,
                               const wchar_t* name, WORD language,
                               LONG_PTR param) {
    auto* context = reinterpret_cast<EnumerationContext*>(param);
    try {
        ResourceEntry entry;
        entry.type = *context->current_type;
        entry.name = *context->current_name;
        entry.language = language;
        context->entries->push_back(std::move(entry));
    } catch (...) {
        context->captured_exception = std::current_exception();
        return 0;
    }
    (void)module;
    (void)type;
    (void)name;
    return 1;
}

int __stdcall NameCallback(HMODULE module, const wchar_t* type,
                           wchar_t* name, LONG_PTR param) {
    auto* context = reinterpret_cast<EnumerationContext*>(param);
    ResourceId name_id = ResourceId::From(name);
    context->current_name = &name_id;
    if (!EnumResourceLanguagesW(module, type, name, LanguageCallback, param)) {
        // No languages enumerable — fall back to a single neutral entry so the
        // resource still gets dumped.
        if (!context->captured_exception) {
            try {
                ResourceEntry entry;
                entry.type = *context->current_type;
                entry.name = name_id;
                entry.language = 0;
                context->entries->push_back(std::move(entry));
            } catch (...) {
                context->captured_exception = std::current_exception();
            }
        }
    }
    context->current_name = nullptr;
    return context->captured_exception ? 0 : 1;
}

int __stdcall TypeCallback(HMODULE module, wchar_t* type, LONG_PTR param) {
    auto* context = reinterpret_cast<EnumerationContext*>(param);
    ResourceId type_id = ResourceId::From(type);
    context->current_type = &type_id;
    if (!EnumResourceNamesW(module, type, NameCallback, param)) {
        if (context->captured_exception) {
            context->current_type = nullptr;
            return 0;
        }
    }
    context->current_type = nullptr;
    return context->captured_exception ? 0 : 1;
}

std::vector<ResourceEntry> EnumerateResources(HMODULE module) {
    std::vector<ResourceEntry> entries;
    EnumerationContext context;
    context.module = module;
    context.entries = &entries;

    if (!EnumResourceTypesW(module, TypeCallback,
                            reinterpret_cast<LONG_PTR>(&context))) {
        if (context.captured_exception) {
            std::rethrow_exception(context.captured_exception);
        }
        // EnumResourceTypesW returns 0 with last-error == ERROR_RESOURCE_DATA_NOT_FOUND
        // for PEs that have no resource section at all; treat that as "no resources"
        // rather than an error so the dumper degrades gracefully.
    }

    return entries;
}

std::string DescribeEntry(const ResourceEntry& entry);

std::vector<std::uint8_t> ReadResourceBytes(HMODULE module, const ResourceEntry& entry) {
    const wchar_t* type_param = entry.type.is_numeric
        ? reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(entry.type.numeric))
        : entry.type.name.c_str();
    const wchar_t* name_param = entry.name.is_numeric
        ? reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(entry.name.numeric))
        : entry.name.name.c_str();

    const HRSRC info = FindResourceExW(module, type_param, name_param, entry.language);
    if (info == nullptr) {
        throw std::runtime_error("FindResourceExW failed for " + DescribeEntry(entry));
    }
    const HGLOBAL handle = LoadResource(module, info);
    if (handle == nullptr) {
        throw std::runtime_error("LoadResource failed for " + DescribeEntry(entry));
    }
    const DWORD size = SizeofResource(module, info);
    const void* locked = LockResource(handle);
    if (locked == nullptr) {
        throw std::runtime_error("LockResource failed for " + DescribeEntry(entry));
    }
    const auto* begin = static_cast<const std::uint8_t*>(locked);
    return std::vector<std::uint8_t>(begin, begin + size);
}

std::uintptr_t FindResourceDataAddress(HMODULE module, const ResourceEntry& entry) {
    const wchar_t* type_param = entry.type.is_numeric
        ? reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(entry.type.numeric))
        : entry.type.name.c_str();
    const wchar_t* name_param = entry.name.is_numeric
        ? reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(entry.name.numeric))
        : entry.name.name.c_str();

    const HRSRC info = FindResourceExW(module, type_param, name_param, entry.language);
    if (info == nullptr) return 0;
    const HGLOBAL handle = LoadResource(module, info);
    if (handle == nullptr) return 0;
    return reinterpret_cast<std::uintptr_t>(LockResource(handle));
}

// Canonical lowercase folder names for the standard RT_* set. Matches the
// directory layout documented in the reorganization plan.
const char* StandardRtFolderName(std::uint16_t numeric_type) {
    switch (numeric_type) {
        case 1:  return "rt_cursor";
        case 2:  return "rt_bitmap";
        case 3:  return "rt_icon";
        case 4:  return "rt_menu";
        case 5:  return "rt_dialog";
        case 6:  return "rt_string";
        case 7:  return "rt_fontdir";
        case 8:  return "rt_font";
        case 9:  return "rt_accelerator";
        case 10: return "rt_rcdata";
        case 11: return "rt_messagetable";
        case 12: return "rt_group_cursor";
        case 14: return "rt_group_icon";
        case 16: return "rt_version";
        case 17: return "rt_dlginclude";
        case 19: return "rt_plugplay";
        case 20: return "rt_vxd";
        case 21: return "rt_anicursor";
        case 22: return "rt_aniicon";
        case 23: return "rt_html";
        case 24: return "rt_manifest";
        default: return nullptr;
    }
}

std::string AsciiFromWide(const std::wstring& wide) {
    std::string ascii;
    ascii.reserve(wide.size());
    for (wchar_t code : wide) {
        if (code <= 0x20 || code >= 0x7f || code == '/' || code == '\\' ||
            code == ':' || code == '*' || code == '?' || code == '"' ||
            code == '<' || code == '>' || code == '|') {
            ascii.push_back('_');
        } else {
            ascii.push_back(static_cast<char>(code));
        }
    }
    return ascii;
}

std::string TypeFolderName(const ResourceId& type) {
    if (type.is_numeric) {
        if (const char* canonical = StandardRtFolderName(type.numeric)) {
            return canonical;
        }
        std::ostringstream stream;
        stream << "custom_" << std::hex << std::setw(4) << std::setfill('0')
               << type.numeric;
        return stream.str();
    }
    return "type_" + AsciiFromWide(type.name);
}

std::string EntryStem(const ResourceId& name) {
    if (name.is_numeric) {
        std::ostringstream stream;
        stream << std::setw(5) << std::setfill('0') << name.numeric;
        return stream.str();
    }
    return "name_" + AsciiFromWide(name.name);
}

std::string LanguageFolder(WORD language) {
    std::ostringstream stream;
    stream << "lang_" << std::hex << std::setw(4) << std::setfill('0')
           << language;
    return stream.str();
}

std::string DescribeEntry(const ResourceEntry& entry) {
    std::ostringstream stream;
    stream << "type=";
    if (entry.type.is_numeric) {
        stream << "0x" << std::hex << entry.type.numeric;
    } else {
        stream << "<string:" << AsciiFromWide(entry.type.name) << ">";
    }
    stream << " name=";
    if (entry.name.is_numeric) {
        stream << "0x" << std::hex << entry.name.numeric;
    } else {
        stream << "<string:" << AsciiFromWide(entry.name.name) << ">";
    }
    stream << " lang=0x" << std::hex << entry.language;
    return stream.str();
}

const char* SniffExtension(std::uint16_t type, const std::vector<std::uint8_t>& bytes) {
    // RT_BITMAP is stored as a raw DIB (BITMAPINFOHEADER + pixels) without
    // the 14-byte BITMAPFILEHEADER, so it does NOT start with "BM". Tag it as
    // .dib so the extension matches its on-disk content.
    if (type == 2) {
        return ".dib";
    }
    if (bytes.size() >= 2 && bytes[0] == 'B' && bytes[1] == 'M') {
        return ".bmp";
    }
    if (bytes.size() >= 12 &&
        std::memcmp(bytes.data(), "RIFF", 4) == 0 &&
        std::memcmp(bytes.data() + 8, "WAVE", 4) == 0) {
        return ".wav";
    }
    if (bytes.size() >= 4 && std::memcmp(bytes.data(), "MThd", 4) == 0) {
        return ".mid";
    }
    if (type == 14 && bytes.size() >= 4 &&
        bytes[0] == 0 && bytes[1] == 0 &&
        bytes[2] == 1 && bytes[3] == 0) {
        return ".ico";  // RT_GROUP_ICON header is the .ico ICONDIR struct
    }
    if (type == 12 && bytes.size() >= 4 &&
        bytes[0] == 0 && bytes[1] == 0 &&
        bytes[2] == 2 && bytes[3] == 0) {
        return ".cur";  // RT_GROUP_CURSOR header is the .cur ICONDIR struct
    }
    return ".bin";
}

void WriteFile(const std::filesystem::path& path,
               const std::vector<std::uint8_t>& bytes) {
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) {
        throw std::runtime_error("failed to open output file for writing");
    }
    if (!bytes.empty()) {
        stream.write(reinterpret_cast<const char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size()));
    }
}

// Loads `executable_path` as a data-only image-resource module, enumerates and
// sorts every resource entry, and returns both. The default ordering is stable
// type/name/language order. The opt-in ordering follows the original mapped
// payload addresses so a .res consumer sees the same leaf sequence as the
// source link. Caller owns the HMODULE and must FreeLibrary it.
struct LoadedModule {
    HMODULE handle = nullptr;
    std::vector<ResourceEntry> entries;
};

LoadedModule LoadAndEnumerate(const std::filesystem::path& executable_path,
                              bool preserve_resource_order = false) {
    std::error_code error;
    if (!std::filesystem::exists(executable_path, error) || error) {
        throw std::runtime_error("executable path does not exist");
    }

    const std::wstring executable_wide = executable_path.wstring();
    const HMODULE module = LoadLibraryExW(
        executable_wide.c_str(), nullptr,
        kLoadLibraryAsDataFile | kLoadLibraryAsImageResource);
    if (module == nullptr) {
        throw std::runtime_error("LoadLibraryExW failed for input module");
    }

    LoadedModule loaded;
    loaded.handle = module;
    loaded.entries = EnumerateResources(module);

    if (preserve_resource_order) {
        for (auto& entry : loaded.entries) {
            entry.data_address = FindResourceDataAddress(module, entry);
        }
    }

    std::sort(loaded.entries.begin(), loaded.entries.end(),
              [preserve_resource_order](const ResourceEntry& a,
                                        const ResourceEntry& b) {
        const auto rank = [](const ResourceId& id) {
            return std::tuple<int, std::uint16_t, std::wstring>(
                id.is_numeric ? 0 : 1,
                id.is_numeric ? id.numeric : std::uint16_t{0},
                id.is_numeric ? std::wstring{} : id.name);
        };
        if (preserve_resource_order && a.data_address != b.data_address) {
            if (a.data_address == 0) return false;
            if (b.data_address == 0) return true;
            return a.data_address < b.data_address;
        }
        if (rank(a.type) != rank(b.type)) return rank(a.type) < rank(b.type);
        if (rank(a.name) != rank(b.name)) return rank(a.name) < rank(b.name);
        return a.language < b.language;
    });

    return loaded;
}

bool IsValidRcIdentifier(const std::wstring& name) {
    if (name.empty()) return false;
    if (!((name[0] >= L'A' && name[0] <= L'Z') ||
          (name[0] >= L'a' && name[0] <= L'z') ||
          name[0] == L'_')) {
        return false;
    }
    for (std::size_t i = 1; i < name.size(); ++i) {
        wchar_t c = name[i];
        if (!((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
              (c >= L'0' && c <= L'9') || c == L'_')) {
            return false;
        }
    }
    return true;
}

std::string EncodeRcName(const ResourceId& id) {
    if (id.is_numeric) {
        std::ostringstream stream;
        stream << id.numeric;
        return stream.str();
    }
    if (IsValidRcIdentifier(id.name)) {
        return AsciiFromWide(id.name);
    }
    // Fall back to a quoted string for names that aren't valid C identifiers
    // (unusual; AsciiFromWide already replaces shell-unsafe chars with _).
    return "\"" + AsciiFromWide(id.name) + "\"";
}

std::string EncodeRcType(const ResourceId& type) {
    if (type.is_numeric) {
        std::ostringstream stream;
        stream << type.numeric;
        return stream.str();
    }
    if (IsValidRcIdentifier(type.name)) {
        return AsciiFromWide(type.name);
    }
    return "\"" + AsciiFromWide(type.name) + "\"";
}

// .res file format primitives. Layout per resource entry:
//   DWORD DataSize, DWORD HeaderSize,
//   variant Type, variant Name,
//   pad to DWORD,
//   DWORD DataVersion, WORD MemoryFlags, WORD LanguageId,
//   DWORD Version, DWORD Characteristics,
//   <DataSize bytes payload>,
//   pad to DWORD.
// The first entry in a 32-bit .res is a 32-byte sentinel with all-zero fields
// except HeaderSize=32, marking the file as Win32 .res.

void WriteU16Le(std::ostream& s, std::uint16_t value) {
    const char bytes[2] = {
        static_cast<char>(value & 0xff),
        static_cast<char>((value >> 8) & 0xff),
    };
    s.write(bytes, 2);
}

void WriteU32Le(std::ostream& s, std::uint32_t value) {
    const char bytes[4] = {
        static_cast<char>(value & 0xff),
        static_cast<char>((value >> 8) & 0xff),
        static_cast<char>((value >> 16) & 0xff),
        static_cast<char>((value >> 24) & 0xff),
    };
    s.write(bytes, 4);
}

void WriteResVariant(std::ostream& s, const ResourceId& id) {
    if (id.is_numeric) {
        WriteU16Le(s, 0xffffu);
        WriteU16Le(s, id.numeric);
        return;
    }
    for (wchar_t c : id.name) {
        WriteU16Le(s, static_cast<std::uint16_t>(c));
    }
    WriteU16Le(s, 0);  // null terminator
}

std::size_t VariantSize(const ResourceId& id) {
    if (id.is_numeric) return 4;  // WORD 0xffff + WORD value
    return 2 * (id.name.size() + 1);
}

// Per-type memory flags as MS RC writes them. These are present in the .res
// for compatibility with 16-bit toolchains; the modern PE linker discards
// them, so they don't affect byte-level matching of the .rsrc section, but we
// fill them in correctly to match what a hand-crafted .rc would produce.
std::uint16_t ResMemoryFlagsForType(const ResourceId& type) {
    if (!type.is_numeric) return 0x0030u;  // MOVEABLE|PURE
    switch (type.numeric) {
        case 1:  // RT_CURSOR
        case 3:  // RT_ICON
            return 0x1010u;  // MOVEABLE|DISCARDABLE
        case 2:  // RT_BITMAP
            return 0x1010u;
        case 4:  // RT_MENU
        case 5:  // RT_DIALOG
        case 6:  // RT_STRING
        case 8:  // RT_FONT
        case 9:  // RT_ACCELERATOR
        case 11: // RT_MESSAGETABLE
        case 12: // RT_GROUP_CURSOR
        case 14: // RT_GROUP_ICON
        case 16: // RT_VERSION
            return 0x1030u;  // MOVEABLE|PURE|DISCARDABLE
        case 10: // RT_RCDATA
        default:
            return 0x0030u;  // MOVEABLE|PURE
    }
}

}  // namespace

int RunDumpAllRawMode(const std::filesystem::path& executable_path,
                      const std::filesystem::path& output_directory) {
    std::filesystem::create_directories(output_directory);

    LoadedModule loaded = LoadAndEnumerate(executable_path);

    int written = 0;
    int failed = 0;
    try {
        for (const auto& entry : loaded.entries) {
            try {
                // Read bytes BEFORE creating any directory so a phantom entry
                // (EnumResourceNamesW returning a name with no actual data)
                // doesn't leave an empty subtree behind.
                const auto bytes = ReadResourceBytes(loaded.handle, entry);

                const std::filesystem::path folder_path =
                    output_directory / TypeFolderName(entry.type) / LanguageFolder(entry.language);
                std::filesystem::create_directories(folder_path);

                const std::uint16_t type_numeric = entry.type.is_numeric ? entry.type.numeric : 0;
                const std::string stem = EntryStem(entry.name);
                const std::string extension = SniffExtension(type_numeric, bytes);
                const std::filesystem::path file_path = folder_path / (stem + extension);

                WriteFile(file_path, bytes);
                ++written;
            } catch (const std::exception& exception) {
                std::cerr << "otresdump: skipped " << DescribeEntry(entry)
                          << " - " << exception.what() << '\n';
                ++failed;
            }
        }
    } catch (...) {
        FreeLibrary(loaded.handle);
        throw;
    }

    FreeLibrary(loaded.handle);

    if (failed > 0) {
        std::cerr << "otresdump: " << failed
                  << " entries failed to read (see warnings above)\n";
    }
    std::cout << "Wrote " << written << " resource entries under "
              << output_directory.generic_string() << '\n';
    return written;
}

int RunEmitRcMode(const std::filesystem::path& executable_path,
                  const std::filesystem::path& rc_output_path) {
    LoadedModule loaded = LoadAndEnumerate(executable_path);

    int emitted = 0;
    try {
        const std::filesystem::path rc_dir = rc_output_path.parent_path();
        if (!rc_dir.empty()) {
            std::filesystem::create_directories(rc_dir);
        }

        std::ofstream rc(rc_output_path, std::ios::binary | std::ios::trunc);
        if (!rc) {
            throw std::runtime_error("failed to open .rc output for writing");
        }

        rc << "// Auto-generated by otresdump --emit-rc.\n"
           << "// Source PE: " << executable_path.filename().generic_string() << "\n"
           << "//\n"
           << "// Every entry uses the raw-passthrough form `<name> <typenum> \"path\"`\n"
           << "// so the rc.exe -> .res -> link.exe pipeline preserves byte identity\n"
           << "// with the original PE's resource section. Do not hand-edit; re-run\n"
           << "// otresdump --emit-rc to regenerate.\n\n";

        WORD current_language = 0xffffu;  // sentinel: no LANGUAGE block emitted yet
        for (const auto& entry : loaded.entries) {
            // Skip phantom entries that don't actually have data (matches the
            // dump-all-raw skip path so the .rc only references files that the
            // dumper produced).
            std::vector<std::uint8_t> bytes;
            try {
                bytes = ReadResourceBytes(loaded.handle, entry);
            } catch (const std::exception&) {
                continue;
            }

            if (entry.language != current_language) {
                const WORD primary = entry.language & 0x3ffu;
                const WORD sublang = (entry.language >> 10) & 0x3fu;
                rc << "\nLANGUAGE 0x" << std::hex << primary
                   << ", 0x" << sublang << std::dec
                   << "  // LANGID 0x" << std::hex << std::setw(4)
                   << std::setfill('0') << entry.language << std::dec << "\n\n";
                current_language = entry.language;
            }

            const std::uint16_t type_numeric = entry.type.is_numeric ? entry.type.numeric : 0;
            const std::string folder = TypeFolderName(entry.type);
            const std::string lang_folder = LanguageFolder(entry.language);
            const std::string stem = EntryStem(entry.name);
            const std::string extension = SniffExtension(type_numeric, bytes);
            const std::string relative_path =
                folder + "/" + lang_folder + "/" + stem + extension;

            rc << EncodeRcName(entry.name) << " "
               << EncodeRcType(entry.type) << " \""
               << relative_path << "\"\n";
            ++emitted;
        }
    } catch (...) {
        FreeLibrary(loaded.handle);
        throw;
    }

    FreeLibrary(loaded.handle);

    std::cout << "Wrote " << emitted << " resource references to "
              << rc_output_path.generic_string() << '\n';
    return emitted;
}

int RunEmitResMode(const std::filesystem::path& executable_path,
                   const std::filesystem::path& res_output_path,
                   bool preserve_resource_order) {
    LoadedModule loaded = LoadAndEnumerate(executable_path,
                                           preserve_resource_order);

    int written = 0;
    int failed = 0;
    try {
        const std::filesystem::path parent = res_output_path.parent_path();
        if (!parent.empty()) {
            std::filesystem::create_directories(parent);
        }

        std::ofstream res(res_output_path, std::ios::binary | std::ios::trunc);
        if (!res) {
            throw std::runtime_error("failed to open .res output for writing");
        }

        // 32-byte sentinel marks the file as Win32 .res.
        WriteU32Le(res, 0);          // DataSize
        WriteU32Le(res, 32);         // HeaderSize
        WriteU16Le(res, 0xffffu); WriteU16Le(res, 0);  // Type ord 0
        WriteU16Le(res, 0xffffu); WriteU16Le(res, 0);  // Name ord 0
        WriteU32Le(res, 0);          // DataVersion
        WriteU16Le(res, 0);          // MemoryFlags
        WriteU16Le(res, 0);          // LanguageId
        WriteU32Le(res, 0);          // Version
        WriteU32Le(res, 0);          // Characteristics

        for (const auto& entry : loaded.entries) {
            std::vector<std::uint8_t> bytes;
            try {
                bytes = ReadResourceBytes(loaded.handle, entry);
            } catch (const std::exception&) {
                ++failed;
                continue;
            }

            const std::size_t type_size = VariantSize(entry.type);
            const std::size_t name_size = VariantSize(entry.name);
            const std::size_t pre_pad_offset = 8 + type_size + name_size;
            const std::size_t pad_to_dword = (4 - (pre_pad_offset & 3)) & 3;
            const std::size_t header_size = pre_pad_offset + pad_to_dword + 16;
            // 16 = DataVersion(4) + MemoryFlags(2) + LanguageId(2)
            //    + Version(4) + Characteristics(4)

            WriteU32Le(res, static_cast<std::uint32_t>(bytes.size()));
            WriteU32Le(res, static_cast<std::uint32_t>(header_size));
            WriteResVariant(res, entry.type);
            WriteResVariant(res, entry.name);
            for (std::size_t i = 0; i < pad_to_dword; ++i) res.put('\0');
            WriteU32Le(res, 0);                                  // DataVersion
            WriteU16Le(res, ResMemoryFlagsForType(entry.type));  // MemoryFlags
            WriteU16Le(res, entry.language);                     // LanguageId
            WriteU32Le(res, 0);                                  // Version
            WriteU32Le(res, 0);                                  // Characteristics

            if (!bytes.empty()) {
                res.write(reinterpret_cast<const char*>(bytes.data()),
                          static_cast<std::streamsize>(bytes.size()));
            }
            const std::size_t payload_pad = (4 - (bytes.size() & 3)) & 3;
            for (std::size_t i = 0; i < payload_pad; ++i) res.put('\0');

            ++written;
        }
    } catch (...) {
        FreeLibrary(loaded.handle);
        throw;
    }

    FreeLibrary(loaded.handle);

    if (failed > 0) {
        std::cerr << "otresdump: skipped " << failed
                  << " entries that failed to read\n";
    }
    std::cout << "Wrote " << written << " resource entries to "
              << res_output_path.generic_string();
    if (preserve_resource_order) {
        std::cout << " in original payload-address order";
    }
    std::cout << '\n';
    return written;
}

}  // namespace otresdump
