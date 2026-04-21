#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using DWORD = unsigned long;
using HGLOBAL = void*;
using HMODULE = void*;
using HRSRC = void*;

extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryExW(
    const wchar_t* file_name,
    void* file_handle,
    DWORD flags);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE module);
extern "C" __declspec(dllimport) HRSRC __stdcall FindResourceW(
    HMODULE module,
    const wchar_t* name,
    const wchar_t* type);
extern "C" __declspec(dllimport) HGLOBAL __stdcall LoadResource(
    HMODULE module,
    HRSRC resource);
extern "C" __declspec(dllimport) void* __stdcall LockResource(HGLOBAL resource);
extern "C" __declspec(dllimport) DWORD __stdcall SizeofResource(
    HMODULE module,
    HRSRC resource);
constexpr DWORD kLoadLibraryAsDataFile = 0x00000002u;
constexpr std::uint16_t kRtString = 6;
constexpr std::uint16_t kRtRsrc = 10;
constexpr std::uint16_t kPositionedBitmapType = 0x07d2;
constexpr std::uint16_t kRouteDescriptorType = 0x01f4;
constexpr std::uint16_t kRouteResourceBase = 0x04b0;
constexpr std::uint16_t kRouteNameStringBase = 0x00d0;
constexpr std::uint16_t kRouteProbeCount = 0x0100;

struct Options {
    std::filesystem::path executable_path;
};

struct RouteRecord {
    std::uint16_t resource_id = 0;
    std::uint16_t route_id = 0;
    std::uint16_t scene_kind = 0;
    std::uint16_t base_river_depth_tenths = 0;
    std::uint16_t base_river_width_feet = 0;
    std::uint16_t ferry_flag = 0;
    std::uint16_t guide_flag = 0;
    std::uint16_t primary_successor_id = 0;
    std::uint16_t primary_distance = 0;
    std::uint16_t alternate_successor_id = 0;
    std::uint16_t alternate_distance = 0;
    std::uint16_t route_visual_descriptor_id = 0;
    std::int16_t route_visual_x = 0;
    std::int16_t route_visual_y = 0;
    std::int16_t route_visual_width = 0;
    std::int16_t route_visual_height = 0;
    std::uint16_t route_visual_bitmap_resource_id = 0;
    std::size_t route_visual_pixel_bytes = 0;
    std::string route_name;
    std::string primary_successor_name;
    std::string alternate_successor_name;
    std::string branch_hint;
};

struct PositionedBitmapDescriptor {
    std::int16_t x = 0;
    std::int16_t y = 0;
    std::int16_t width = 0;
    std::int16_t height = 0;
    std::uint16_t bitmap_resource_id = 0;
    std::size_t pixel_bytes = 0;
};

std::wstring ToWide(const std::filesystem::path& path) {
    return path.wstring();
}

const wchar_t* MakeIntResource(std::uint16_t value) {
    return reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(value));
}

std::uint16_t ReadU16(const std::vector<std::uint8_t>& data, std::size_t offset) {
    if (offset + 2 > data.size()) {
        throw std::runtime_error("resource is truncated");
    }

    return static_cast<std::uint16_t>(
        static_cast<std::uint16_t>(data[offset]) |
        (static_cast<std::uint16_t>(data[offset + 1]) << 8));
}

std::int16_t ReadI16(const std::vector<std::uint8_t>& data, std::size_t offset) {
    return static_cast<std::int16_t>(ReadU16(data, offset));
}

std::vector<std::uint8_t> LoadResourceBytes(HMODULE module,
                                            std::uint16_t resource_type,
                                            std::uint16_t resource_id) {
    const HRSRC resource_info =
        FindResourceW(module, MakeIntResource(resource_id), MakeIntResource(resource_type));
    if (resource_info == nullptr) {
        throw std::runtime_error("resource not found");
    }

    const HGLOBAL resource_data = LoadResource(module, resource_info);
    if (resource_data == nullptr) {
        throw std::runtime_error("LoadResource failed");
    }

    const DWORD size = SizeofResource(module, resource_info);
    const void* locked = LockResource(resource_data);
    if (locked == nullptr || size == 0) {
        throw std::runtime_error("LockResource failed");
    }

    const auto* begin = static_cast<const std::uint8_t*>(locked);
    return std::vector<std::uint8_t>(begin, begin + size);
}

std::string ToUtf8Lossy(const std::u16string& text) {
    std::ostringstream stream;
    for (const char16_t ch : text) {
        if (ch >= 0x20 && ch <= 0x7e) {
            stream << static_cast<char>(ch);
        } else if (ch == u'\t') {
            stream << "\\t";
        } else if (ch == u'\r') {
            stream << "\\r";
        } else if (ch == u'\n') {
            stream << "\\n";
        } else {
            stream << "\\u"
                   << std::hex << std::setw(4) << std::setfill('0')
                   << static_cast<unsigned int>(ch)
                   << std::dec << std::setfill(' ');
        }
    }
    return stream.str();
}

std::string CsvEscape(std::string_view text) {
    if (text.find_first_of(",\"\r\n") == std::string_view::npos) {
        return std::string(text);
    }

    std::string escaped;
    escaped.reserve(text.size() + 2);
    escaped.push_back('"');
    for (const char ch : text) {
        if (ch == '"') {
            escaped.push_back('"');
        }
        escaped.push_back(ch);
    }
    escaped.push_back('"');
    return escaped;
}

std::string DescribeBranchHint(std::uint16_t alternate_successor_id) {
    switch (alternate_successor_id) {
    case 0x0000:
        return "";
    case 0x0009:
        return "Fort Bridger / Green River Crossing split";
    case 0x0010:
        return "Fort Walla Walla / The Dalles split";
    default:
        return "Barlow Toll Road / Columbia River split";
    }
}

std::optional<PositionedBitmapDescriptor> TryLoadPositionedBitmapDescriptor(
    HMODULE module,
    std::uint16_t resource_id) {
    if (resource_id == 0) {
        return std::nullopt;
    }

    std::vector<std::uint8_t> bytes;
    try {
        bytes = LoadResourceBytes(module, kPositionedBitmapType, resource_id);
    } catch (const std::exception&) {
        return std::nullopt;
    }

    if (bytes.size() < 10) {
        throw std::runtime_error("positioned bitmap descriptor is too small");
    }

    PositionedBitmapDescriptor descriptor;
    descriptor.x = ReadI16(bytes, 0x00);
    descriptor.y = ReadI16(bytes, 0x02);
    descriptor.width = ReadI16(bytes, 0x04);
    descriptor.height = ReadI16(bytes, 0x06);
    descriptor.bitmap_resource_id = ReadU16(bytes, 0x08);

    if (descriptor.bitmap_resource_id != 0) {
        try {
            descriptor.pixel_bytes =
                LoadResourceBytes(module, kRtRsrc, descriptor.bitmap_resource_id).size();
        } catch (const std::exception&) {
            descriptor.pixel_bytes = 0;
        }
    }

    return descriptor;
}

std::optional<std::string> LoadStringById(HMODULE module, std::uint16_t string_id) {
    const std::uint16_t block_id = static_cast<std::uint16_t>(string_id / 16u + 1u);
    const std::uint16_t string_index = static_cast<std::uint16_t>(string_id % 16u);

    std::vector<std::uint8_t> block_bytes;
    try {
        block_bytes = LoadResourceBytes(module, kRtString, block_id);
    } catch (const std::exception&) {
        return std::nullopt;
    }

    std::size_t offset = 0;
    for (std::uint16_t index = 0; index < 16; ++index) {
        if (offset + 2 > block_bytes.size()) {
            return std::nullopt;
        }

        const std::uint16_t length = ReadU16(block_bytes, offset);
        offset += 2;
        const std::size_t byte_count = static_cast<std::size_t>(length) * 2u;
        if (offset + byte_count > block_bytes.size()) {
            return std::nullopt;
        }

        if (index == string_index) {
            const auto* chars = reinterpret_cast<const char16_t*>(block_bytes.data() + offset);
            return ToUtf8Lossy(std::u16string(chars, chars + length));
        }

        offset += byte_count;
    }

    return std::nullopt;
}

std::string LoadRouteName(HMODULE module, std::uint16_t route_id) {
    const std::uint16_t string_id =
        static_cast<std::uint16_t>(kRouteNameStringBase + route_id * 0x10u);
    const auto text = LoadStringById(module, string_id);
    return text.value_or("");
}

std::vector<std::uint16_t> ProbeRouteResourceIds(HMODULE module) {
    std::vector<std::uint16_t> ids;

    for (std::uint16_t offset = 0; offset < kRouteProbeCount; ++offset) {
        const std::uint16_t resource_id = static_cast<std::uint16_t>(kRouteResourceBase + offset);
        try {
            (void)LoadResourceBytes(module, kRouteDescriptorType, resource_id);
            ids.push_back(resource_id);
        } catch (const std::exception&) {
            continue;
        }
    }

    return ids;
}

RouteRecord ParseRouteRecord(HMODULE module, std::uint16_t resource_id) {
    const std::vector<std::uint8_t> bytes =
        LoadResourceBytes(module, kRouteDescriptorType, resource_id);
    if (bytes.size() < 0x124) {
        throw std::runtime_error("route descriptor is too small");
    }

    RouteRecord record;
    record.resource_id = resource_id;
    record.route_id = ReadU16(bytes, 0x00);
    record.scene_kind = ReadU16(bytes, 0x02);
    record.base_river_depth_tenths = ReadU16(bytes, 0x08);
    record.base_river_width_feet = ReadU16(bytes, 0x0a);
    record.ferry_flag = ReadU16(bytes, 0x0e);
    record.guide_flag = ReadU16(bytes, 0x10);
    record.primary_successor_id = ReadU16(bytes, 0x12);
    record.primary_distance = ReadU16(bytes, 0x14);
    record.alternate_successor_id = ReadU16(bytes, 0x16);
    record.alternate_distance = ReadU16(bytes, 0x18);
    record.route_visual_descriptor_id = ReadU16(bytes, 0x122);
    record.route_name = LoadRouteName(module, record.route_id);
    record.primary_successor_name = LoadRouteName(module, record.primary_successor_id);
    record.alternate_successor_name = LoadRouteName(module, record.alternate_successor_id);
    record.branch_hint = DescribeBranchHint(record.alternate_successor_id);

    const auto route_visual_descriptor =
        TryLoadPositionedBitmapDescriptor(module, record.route_visual_descriptor_id);
    if (route_visual_descriptor.has_value()) {
        record.route_visual_x = route_visual_descriptor->x;
        record.route_visual_y = route_visual_descriptor->y;
        record.route_visual_width = route_visual_descriptor->width;
        record.route_visual_height = route_visual_descriptor->height;
        record.route_visual_bitmap_resource_id = route_visual_descriptor->bitmap_resource_id;
        record.route_visual_pixel_bytes = route_visual_descriptor->pixel_bytes;
    }

    return record;
}

void PrintUsage() {
    std::cout
        << "otroutedump - dump Oregon Trail route descriptor resources\n\n"
        << "Usage:\n"
        << "  otroutedump <exe>\n\n"
        << "Output columns:\n"
        << "  resource_id, route_id, route_name, scene_kind,\n"
        << "  base_river_depth_tenths, base_river_width_feet, ferry_flag, guide_flag,\n"
        << "  primary_successor_id, primary_successor_name, primary_distance,\n"
        << "  alternate_successor_id, alternate_successor_name, alternate_distance,\n"
        << "  route_scene_strip_descriptor_id, route_scene_strip_x, route_scene_strip_y,\n"
        << "  route_scene_strip_width, route_scene_strip_height,\n"
        << "  route_scene_strip_bitmap_resource_id, route_scene_strip_pixel_bytes,\n"
        << "  branch_hint\n";
}

Options ParseOptions(int argc, char** argv) {
    if (argc != 2) {
        throw std::runtime_error("expected exactly one executable path");
    }

    const std::string argument = argv[1];
    if (argument == "--help" || argument == "-h") {
        PrintUsage();
        std::exit(0);
    }

    Options options;
    options.executable_path = argument;
    return options;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        const Options options = ParseOptions(argc, argv);

        std::error_code error;
        if (!std::filesystem::exists(options.executable_path, error) || error) {
            throw std::runtime_error("executable path does not exist");
        }

        const std::wstring executable_wide = ToWide(options.executable_path);
        const HMODULE module =
            LoadLibraryExW(executable_wide.c_str(), nullptr, kLoadLibraryAsDataFile);
        if (module == nullptr) {
            throw std::runtime_error("LoadLibraryExW failed");
        }

        try {
            const std::vector<std::uint16_t> resource_ids = ProbeRouteResourceIds(module);

            std::cout
                << "resource_id,expected_route_id,route_id,route_name,scene_kind,"
                << "base_river_depth_tenths,base_river_width_feet,ferry_flag,guide_flag,"
                << "primary_successor_id,primary_successor_name,primary_distance,"
                << "alternate_successor_id,alternate_successor_name,alternate_distance,"
                << "route_scene_strip_descriptor_id,route_scene_strip_x,route_scene_strip_y,"
                << "route_scene_strip_width,route_scene_strip_height,"
                << "route_scene_strip_bitmap_resource_id,route_scene_strip_pixel_bytes,"
                << "branch_hint\n";

            for (const std::uint16_t resource_id : resource_ids) {
                const RouteRecord record = ParseRouteRecord(module, resource_id);
                const std::uint16_t expected_route_id =
                    resource_id >= kRouteResourceBase
                        ? static_cast<std::uint16_t>(resource_id - kRouteResourceBase)
                        : 0xffffu;

                std::cout
                    << "0x" << std::hex << std::setw(4) << std::setfill('0') << resource_id
                    << ",0x" << std::setw(4) << expected_route_id
                    << ",0x" << std::setw(4) << record.route_id
                    << std::dec << std::setfill(' ')
                    << ',' << CsvEscape(record.route_name)
                    << ',' << record.scene_kind
                    << ',' << record.base_river_depth_tenths
                    << ',' << record.base_river_width_feet
                    << ',' << record.ferry_flag
                    << ',' << record.guide_flag
                    << ",0x" << std::hex << std::setw(4) << std::setfill('0')
                    << record.primary_successor_id
                    << std::dec << std::setfill(' ')
                    << ',' << CsvEscape(record.primary_successor_name)
                    << ',' << record.primary_distance
                    << ",0x" << std::hex << std::setw(4) << std::setfill('0')
                    << record.alternate_successor_id
                    << std::dec << std::setfill(' ')
                    << ',' << CsvEscape(record.alternate_successor_name)
                    << ',' << record.alternate_distance
                    << ",0x" << std::hex << std::setw(4) << std::setfill('0')
                    << record.route_visual_descriptor_id
                    << std::dec << std::setfill(' ')
                    << ',' << record.route_visual_x
                    << ',' << record.route_visual_y
                    << ',' << record.route_visual_width
                    << ',' << record.route_visual_height
                    << ",0x" << std::hex << std::setw(4) << std::setfill('0')
                    << record.route_visual_bitmap_resource_id
                    << std::dec << std::setfill(' ')
                    << ',' << record.route_visual_pixel_bytes
                    << ',' << CsvEscape(record.branch_hint)
                    << '\n';
            }
        } catch (...) {
            FreeLibrary(module);
            throw;
        }

        FreeLibrary(module);
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "otroutedump: " << ex.what() << '\n';
        PrintUsage();
        return 1;
    }
}
