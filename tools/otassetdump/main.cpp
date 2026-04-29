#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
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
constexpr std::uint16_t kLandmarkDisplayType = 0x07d3;
constexpr std::uint16_t kCompositeAssetType = 0x07d6;
constexpr std::uint16_t kCompositeAuxType = 0x07d9;
constexpr std::uint16_t kPaletteType = 0x07d8;
constexpr std::uint16_t kTrailTravelViewportType = 0x07d7;
constexpr std::uint16_t kRouteDescriptorType = 0x01f4;
constexpr std::uint16_t kTrailEventDescriptorType = 0x03e8;
constexpr std::uint16_t kDefaultPaletteId = 0x0258;
constexpr std::uint16_t kDefaultLocationLayoutId = 4000;
constexpr std::uint16_t kDefaultEventLayoutId = 0x12c0;
constexpr std::uint16_t kDefaultDeathEventLayoutId = 0x12c3;
constexpr std::uint16_t kDefaultTrailHudDescriptorId = 0x2714;
constexpr std::uint16_t kDefaultTrailControlStartId = 0x1004;
constexpr std::uint16_t kDefaultTrailControlEndId = 0x1033;
constexpr std::uint16_t kDefaultTrailMapDescriptorId = 0x109a;
constexpr std::uint16_t kDefaultTrailMapOverlayDescriptorId = 0x109b;
constexpr std::uint16_t kDefaultTrailMapBitmapStartId = 0x3cf1;
constexpr std::uint16_t kDefaultTrailMapBitmapEndId = 0x3cfc;
constexpr std::uint16_t kDefaultTrailTravelViewportId = 0x0fa7;
constexpr std::uint16_t kDefaultTrailMapCompositeId = 0x0fa2;
constexpr std::uint16_t kDefaultRaftingBackgroundId = 3000;
constexpr std::uint16_t kDefaultRaftingRiverStripId = 0x0c21;
constexpr std::uint16_t kDefaultRaftingMaskId = 0x0c22;
constexpr std::uint16_t kDefaultHuntTargetPrimaryBaseId = 2000;
constexpr std::uint16_t kDefaultHuntTargetMirrorBaseId = 0x0834;
constexpr std::uint16_t kDefaultHuntSoundStartId = 0x09c4;
constexpr std::uint16_t kDefaultHuntSoundEndId = 0x09c8;
constexpr std::uint16_t kRouteResourceBase = 0x04b0;
constexpr std::uint16_t kRouteProbeCount = 0x0100;
constexpr std::uint16_t kRouteNameStringBase = 0x00d0;
constexpr std::size_t kLocationImageSlotCount = 6;
constexpr std::size_t kRouteLocationImageOffset = 0x124;
constexpr std::size_t kRouteHuntTableOffset = 0x1a;
constexpr std::size_t kRouteHuntMonthCount = 12;
constexpr std::size_t kRouteHuntSlotCount = 11;
constexpr std::size_t kRouteHuntMonthStrideBytes = 0x16;
constexpr std::size_t kTrailEventImageSlotCount = 4;
constexpr std::size_t kTrailEventMinBytes = 0x24;
constexpr std::size_t kTrailTravelViewportMinBytes = 0x38;
constexpr std::size_t kCompositeAssetMinBytes = 0x12;
constexpr std::size_t kHuntTargetTypeCount = 10;

struct PaletteEntry {
    std::uint8_t red = 0;
    std::uint8_t green = 0;
    std::uint8_t blue = 0;
};

struct PositionedBitmapDescriptor {
    std::int16_t x = 0;
    std::int16_t y = 0;
    std::int16_t width = 0;
    std::int16_t height = 0;
    std::uint16_t bitmap_resource_id = 0;
};

struct LandmarkDisplayDescriptor {
    std::int16_t bitmap_x = 0;
    std::int16_t bitmap_y = 0;
    std::int16_t bitmap_width = 0;
    std::int16_t bitmap_height = 0;
    std::uint16_t initial_bitmap_resource_id = 0;
    std::int16_t label_x = 0;
    std::int16_t label_y = 0;
    std::int16_t label_width = 0;
    std::int16_t label_height = 0;
    std::uint16_t initial_label_string_id = 0;
};

struct HuntOptions {
    std::filesystem::path module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t start_id = 0x4b00;
    std::uint16_t end_id = 0x4b5f;
    std::int16_t width = 0x244;
    std::int16_t height = 0x132;
};

struct LocationOptions {
    std::filesystem::path module_path;
    std::filesystem::path layout_module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t layout_id = kDefaultLocationLayoutId;
};

struct EventOptions {
    std::filesystem::path module_path;
    std::filesystem::path layout_module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t start_id = 0x0001;
    std::uint16_t end_id = 0x0022;
    std::uint16_t normal_layout_id = kDefaultEventLayoutId;
    std::uint16_t death_layout_id = kDefaultDeathEventLayoutId;
};

struct TrailUiOptions {
    std::filesystem::path module_path;
    std::filesystem::path base_module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t hud_descriptor_id = kDefaultTrailHudDescriptorId;
    std::uint16_t control_descriptor_start = kDefaultTrailControlStartId;
    std::uint16_t control_descriptor_end = kDefaultTrailControlEndId;
    std::uint16_t map_descriptor_id = kDefaultTrailMapDescriptorId;
    std::uint16_t map_overlay_descriptor_id = kDefaultTrailMapOverlayDescriptorId;
    std::uint16_t map_bitmap_start = kDefaultTrailMapBitmapStartId;
    std::uint16_t map_bitmap_end = kDefaultTrailMapBitmapEndId;
};

struct ShopOptions {
    std::filesystem::path module_path;
    std::filesystem::path route_module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
};

struct TravelOptions {
    std::filesystem::path module_path;
    std::filesystem::path route_module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t viewport_resource_id = kDefaultTrailTravelViewportId;
};

struct TrailMapOptions {
    std::filesystem::path module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t composite_resource_id = kDefaultTrailMapCompositeId;
};

struct RaftingOptions {
    std::filesystem::path module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t background_resource_id = kDefaultRaftingBackgroundId;
};

struct HuntTargetOptions {
    std::filesystem::path module_path;
    std::filesystem::path palette_module_path;
    std::filesystem::path output_directory;
    std::uint16_t palette_id = kDefaultPaletteId;
    std::uint16_t primary_base_id = kDefaultHuntTargetPrimaryBaseId;
    std::uint16_t mirror_base_id = kDefaultHuntTargetMirrorBaseId;
};

struct HuntSoundOptions {
    std::filesystem::path module_path;
    std::filesystem::path output_directory;
    std::uint16_t start_id = kDefaultHuntSoundStartId;
    std::uint16_t end_id = kDefaultHuntSoundEndId;
};

struct StringOptions {
    std::filesystem::path module_path;
    std::filesystem::path output_directory;
    std::uint16_t start_id = 0;
    std::uint16_t end_id = 0xffff;
};

struct HuntTableOptions {
    std::filesystem::path module_path;
    std::filesystem::path output_directory;
};

struct Point16 {
    std::int16_t x = 0;
    std::int16_t y = 0;
};

struct TrailTravelViewportDescriptor {
    std::int16_t view_x = 0;
    std::int16_t view_y = 0;
    std::int16_t view_width = 0;
    std::int16_t view_height = 0;
    std::int16_t ground_region_y = 0;
    std::int16_t ground_region_height = 0;
    std::int16_t sky_region_y = 0;
    std::int16_t sky_region_height = 0;
    std::int16_t base_layer_0_y = 0;
    std::int16_t base_layer_0_width = 0;
    std::int16_t base_layer_0_height = 0;
    std::int16_t base_layer_0_aux = 0;
    std::uint16_t base_layer_0_resource_id = 0;
    std::int16_t base_layer_1_y = 0;
    std::int16_t base_layer_1_width = 0;
    std::int16_t base_layer_1_height = 0;
    std::int16_t base_layer_1_aux = 0;
    std::uint16_t base_layer_1_resource_id = 0;
    std::int16_t animated_strip_x = 0;
    std::int16_t animated_strip_y = 0;
    std::int16_t animated_strip_width = 0;
    std::int16_t animated_strip_height = 0;
    std::array<std::uint16_t, 5> animated_frame_resource_ids{};
    std::uint16_t route_strip_descriptor_id = 0;
};

struct CompositeAssetDescriptor {
    std::int16_t x = 0;
    std::int16_t y = 0;
    std::int16_t width = 0;
    std::int16_t height = 0;
    std::uint16_t bitmap_resource_id = 0;
    std::array<std::uint16_t, 4> aux_resource_ids{};
};

struct WaveMetadata {
    std::uint16_t format_tag = 0;
    std::uint16_t channel_count = 0;
    std::uint32_t sample_rate = 0;
    std::uint16_t bits_per_sample = 0;
    std::uint32_t data_size = 0;
    std::uint32_t duration_ms = 0;
};

class ModuleHandle {
public:
    explicit ModuleHandle(const std::filesystem::path& path) : path_(path) {
        module_ = LoadLibraryExW(path.wstring().c_str(), nullptr, kLoadLibraryAsDataFile);
        if (module_ == nullptr) {
            throw std::runtime_error("failed to load module: " + path.string());
        }
    }

    ModuleHandle(const ModuleHandle&) = delete;
    ModuleHandle& operator=(const ModuleHandle&) = delete;

    ModuleHandle(ModuleHandle&& other) noexcept : path_(std::move(other.path_)), module_(other.module_) {
        other.module_ = nullptr;
    }

    ModuleHandle& operator=(ModuleHandle&& other) noexcept {
        if (this != &other) {
            Reset();
            path_ = std::move(other.path_);
            module_ = other.module_;
            other.module_ = nullptr;
        }
        return *this;
    }

    ~ModuleHandle() {
        Reset();
    }

    [[nodiscard]] HMODULE get() const { return module_; }
    [[nodiscard]] const std::filesystem::path& path() const { return path_; }

private:
    void Reset() {
        if (module_ != nullptr) {
            FreeLibrary(module_);
            module_ = nullptr;
        }
    }

    std::filesystem::path path_;
    HMODULE module_ = nullptr;
};

const wchar_t* MakeIntResource(std::uint16_t value) {
    return reinterpret_cast<const wchar_t*>(static_cast<std::uintptr_t>(value));
}

std::uint16_t ParseResourceId(std::string_view text) {
    std::size_t parsed = 0;
    const auto value = std::stoul(std::string(text), &parsed, 0);
    if (parsed != text.size() || value > 0xffffu) {
        throw std::runtime_error("invalid resource id: " + std::string(text));
    }
    return static_cast<std::uint16_t>(value);
}

std::int16_t ParseDimension(std::string_view text) {
    std::size_t parsed = 0;
    const auto value = std::stol(std::string(text), &parsed, 0);
    if (parsed != text.size() || value < 1 || value > 0x7fffu) {
        throw std::runtime_error("invalid dimension: " + std::string(text));
    }
    return static_cast<std::int16_t>(value);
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

std::uint32_t ReadU32(const std::vector<std::uint8_t>& data, std::size_t offset) {
    if (offset + 4 > data.size()) {
        throw std::runtime_error("resource is truncated");
    }

    return static_cast<std::uint32_t>(
        static_cast<std::uint32_t>(data[offset]) |
        (static_cast<std::uint32_t>(data[offset + 1]) << 8) |
        (static_cast<std::uint32_t>(data[offset + 2]) << 16) |
        (static_cast<std::uint32_t>(data[offset + 3]) << 24));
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

std::optional<std::vector<std::uint8_t>> TryLoadResourceBytes(HMODULE module,
                                                              std::uint16_t resource_type,
                                                              std::uint16_t resource_id) {
    try {
        return LoadResourceBytes(module, resource_type, resource_id);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<WaveMetadata> TryParseWaveMetadata(const std::vector<std::uint8_t>& bytes) {
    if (bytes.size() < 12) {
        return std::nullopt;
    }

    if (!(bytes[0] == 'R' && bytes[1] == 'I' && bytes[2] == 'F' && bytes[3] == 'F' &&
          bytes[8] == 'W' && bytes[9] == 'A' && bytes[10] == 'V' && bytes[11] == 'E')) {
        return std::nullopt;
    }

    std::size_t offset = 12;
    std::optional<WaveMetadata> metadata;
    while (offset + 8 <= bytes.size()) {
        const std::uint32_t chunk_id = ReadU32(bytes, offset);
        const std::uint32_t chunk_size = ReadU32(bytes, offset + 4);
        offset += 8;
        if (offset + chunk_size > bytes.size()) {
            return std::nullopt;
        }

        if (chunk_id == 0x20746d66u && chunk_size >= 16) {
            WaveMetadata parsed{};
            parsed.format_tag = ReadU16(bytes, offset + 0);
            parsed.channel_count = ReadU16(bytes, offset + 2);
            parsed.sample_rate = ReadU32(bytes, offset + 4);
            parsed.bits_per_sample = ReadU16(bytes, offset + 14);
            metadata = parsed;
        } else if (chunk_id == 0x61746164u) {
            if (!metadata.has_value()) {
                metadata = WaveMetadata{};
            }
            metadata->data_size = chunk_size;
        }

        offset += chunk_size;
        if ((chunk_size & 1u) != 0u) {
            offset += 1;
        }
    }

    if (!metadata.has_value()) {
        return std::nullopt;
    }

    if (metadata->sample_rate != 0 && metadata->channel_count != 0 && metadata->bits_per_sample != 0) {
        const std::uint64_t bytes_per_second =
            static_cast<std::uint64_t>(metadata->sample_rate) *
            static_cast<std::uint64_t>(metadata->channel_count) *
            static_cast<std::uint64_t>(metadata->bits_per_sample) / 8u;
        if (bytes_per_second != 0) {
            metadata->duration_ms = static_cast<std::uint32_t>(
                (static_cast<std::uint64_t>(metadata->data_size) * 1000u) / bytes_per_second);
        }
    }

    return metadata;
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

std::optional<std::string> LoadStringById(HMODULE module, std::uint16_t string_id) {
    const std::uint16_t block_id = static_cast<std::uint16_t>(string_id / 16u + 1u);
    const std::uint16_t string_index = static_cast<std::uint16_t>(string_id % 16u);

    const auto block_bytes = TryLoadResourceBytes(module, kRtString, block_id);
    if (!block_bytes.has_value()) {
        return std::nullopt;
    }

    std::size_t offset = 0;
    for (std::uint16_t index = 0; index < 16; ++index) {
        if (offset + 2 > block_bytes->size()) {
            return std::nullopt;
        }

        const std::uint16_t length = ReadU16(*block_bytes, offset);
        offset += 2;
        const std::size_t byte_count = static_cast<std::size_t>(length) * 2u;
        if (offset + byte_count > block_bytes->size()) {
            return std::nullopt;
        }

        if (index == string_index) {
            const auto* chars =
                reinterpret_cast<const char16_t*>(block_bytes->data() + offset);
            return ToUtf8Lossy(std::u16string(chars, chars + length));
        }

        offset += byte_count;
    }

    return std::nullopt;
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

std::string Hex4(std::uint16_t value) {
    std::ostringstream stream;
    stream << std::hex << std::nouppercase << std::setw(4) << std::setfill('0') << value;
    return stream.str();
}

std::uint32_t Align4(std::uint32_t value) {
    return (value + 3u) & ~3u;
}

std::vector<PaletteEntry> ParsePalette(const std::vector<std::uint8_t>& data) {
    if (data.size() < 0x18) {
        throw std::runtime_error("palette resource is too small");
    }

    const std::uint16_t count = ReadU16(data, 0x16);
    const std::size_t bytes_needed = 0x18ull + static_cast<std::size_t>(count) * 4ull;
    if (data.size() < bytes_needed) {
        throw std::runtime_error("palette resource is truncated");
    }

    std::vector<PaletteEntry> entries;
    entries.reserve(count);

    std::size_t offset = 0x18;
    for (std::uint16_t index = 0; index < count; ++index) {
        entries.push_back(PaletteEntry{
            .red = data[offset],
            .green = data[offset + 1],
            .blue = data[offset + 2],
        });
        offset += 4;
    }

    return entries;
}

PositionedBitmapDescriptor ParsePositionedBitmapDescriptor(const std::vector<std::uint8_t>& data) {
    if (data.size() < 10) {
        throw std::runtime_error("positioned bitmap descriptor is too small");
    }

    PositionedBitmapDescriptor descriptor;
    descriptor.x = ReadI16(data, 0x00);
    descriptor.y = ReadI16(data, 0x02);
    descriptor.width = ReadI16(data, 0x04);
    descriptor.height = ReadI16(data, 0x06);
    descriptor.bitmap_resource_id = ReadU16(data, 0x08);
    return descriptor;
}

LandmarkDisplayDescriptor ParseLandmarkDisplayDescriptor(const std::vector<std::uint8_t>& data) {
    if (data.size() < 20) {
        throw std::runtime_error("landmark display descriptor is too small");
    }

    LandmarkDisplayDescriptor descriptor;
    descriptor.bitmap_x = ReadI16(data, 0x00);
    descriptor.bitmap_y = ReadI16(data, 0x02);
    descriptor.bitmap_width = ReadI16(data, 0x04);
    descriptor.bitmap_height = ReadI16(data, 0x06);
    descriptor.initial_bitmap_resource_id = ReadU16(data, 0x08);
    descriptor.label_x = ReadI16(data, 0x0a);
    descriptor.label_y = ReadI16(data, 0x0c);
    descriptor.label_width = ReadI16(data, 0x0e);
    descriptor.label_height = ReadI16(data, 0x10);
    descriptor.initial_label_string_id = ReadU16(data, 0x12);
    return descriptor;
}

TrailTravelViewportDescriptor ParseTrailTravelViewportDescriptor(
    const std::vector<std::uint8_t>& data) {
    if (data.size() < kTrailTravelViewportMinBytes) {
        throw std::runtime_error("trail travel viewport descriptor is too small");
    }

    TrailTravelViewportDescriptor descriptor;
    descriptor.view_x = ReadI16(data, 0x00);
    descriptor.view_y = ReadI16(data, 0x02);
    descriptor.view_width = ReadI16(data, 0x04);
    descriptor.view_height = ReadI16(data, 0x06);
    descriptor.ground_region_y = ReadI16(data, 0x08);
    descriptor.ground_region_height = ReadI16(data, 0x0a);
    descriptor.sky_region_y = ReadI16(data, 0x0c);
    descriptor.sky_region_height = ReadI16(data, 0x0e);
    descriptor.base_layer_0_y = ReadI16(data, 0x10);
    descriptor.base_layer_0_width = ReadI16(data, 0x12);
    descriptor.base_layer_0_height = ReadI16(data, 0x14);
    descriptor.base_layer_0_aux = ReadI16(data, 0x16);
    descriptor.base_layer_0_resource_id = ReadU16(data, 0x18);
    descriptor.base_layer_1_y = ReadI16(data, 0x1a);
    descriptor.base_layer_1_width = ReadI16(data, 0x1c);
    descriptor.base_layer_1_height = ReadI16(data, 0x1e);
    descriptor.base_layer_1_aux = ReadI16(data, 0x20);
    descriptor.base_layer_1_resource_id = ReadU16(data, 0x22);
    descriptor.animated_strip_x = ReadI16(data, 0x24);
    descriptor.animated_strip_y = ReadI16(data, 0x26);
    descriptor.animated_strip_width = ReadI16(data, 0x28);
    descriptor.animated_strip_height = ReadI16(data, 0x2a);
    for (std::size_t index = 0; index < descriptor.animated_frame_resource_ids.size(); ++index) {
        descriptor.animated_frame_resource_ids[index] = ReadU16(data, 0x2c + index * 2u);
    }
    descriptor.route_strip_descriptor_id = ReadU16(data, 0x36);
    return descriptor;
}

CompositeAssetDescriptor ParseCompositeAssetDescriptor(const std::vector<std::uint8_t>& data) {
    if (data.size() < kCompositeAssetMinBytes) {
        throw std::runtime_error("composite asset descriptor is too small");
    }

    CompositeAssetDescriptor descriptor;
    descriptor.x = ReadI16(data, 0x00);
    descriptor.y = ReadI16(data, 0x02);
    descriptor.width = ReadI16(data, 0x04);
    descriptor.height = ReadI16(data, 0x06);
    descriptor.bitmap_resource_id = ReadU16(data, 0x08);
    for (std::size_t index = 0; index < descriptor.aux_resource_ids.size(); ++index) {
        descriptor.aux_resource_ids[index] = ReadU16(data, 0x0a + index * 2u);
    }
    return descriptor;
}

std::vector<Point16> ParsePoint16Pairs(const std::vector<std::uint8_t>& data) {
    if ((data.size() % 4u) != 0u) {
        throw std::runtime_error("point-list resource is not aligned to 16-bit coordinate pairs");
    }

    std::vector<Point16> points;
    points.reserve(data.size() / 4u);
    for (std::size_t offset = 0; offset < data.size(); offset += 4u) {
        points.push_back(Point16{
            .x = ReadI16(data, offset),
            .y = ReadI16(data, offset + 2u),
        });
    }

    return points;
}

std::string_view DescribeTrailMapVariantSlot(std::size_t slot) {
    static constexpr std::array<std::string_view, 4> kLabels = {
        "fort_bridger_and_fort_walla_walla",
        "green_river_and_fort_walla_walla",
        "fort_bridger_and_the_dalles",
        "green_river_and_the_dalles",
    };

    if (slot >= kLabels.size()) {
        return "unknown";
    }

    return kLabels[slot];
}

std::string_view DescribeHuntTargetType(std::uint16_t target_type) {
    static constexpr std::array<std::string_view, kHuntTargetTypeCount> kLabels = {
        "rabbit",
        "squirrel",
        "brush_obstacle",
        "bison",
        "deer",
        "antelope",
        "elk",
        "bear",
        "duck",
        "upland_bird",
    };

    if (target_type >= kLabels.size()) {
        return "unknown";
    }

    return kLabels[target_type];
}

std::string_view DescribeHuntTargetBehaviorClass(std::uint16_t target_type) {
    static constexpr std::array<std::string_view, kHuntTargetTypeCount> kLabels = {
        "small_ground_animal",
        "small_ground_animal",
        "obstacle",
        "large_hoofed_animal",
        "large_hoofed_animal",
        "large_hoofed_animal",
        "large_hoofed_animal",
        "large_ground_predator",
        "flying_bird",
        "flying_bird",
    };

    if (target_type >= kLabels.size()) {
        return "unknown";
    }

    return kLabels[target_type];
}

std::string_view DescribeHuntTargetLabelConfidence(std::uint16_t target_type) {
    static constexpr std::array<std::string_view, kHuntTargetTypeCount> kLabels = {
        "high",
        "high",
        "high",
        "high",
        "high",
        "high",
        "high",
        "high",
        "high",
        "medium",
    };

    if (target_type >= kLabels.size()) {
        return "unknown";
    }

    return kLabels[target_type];
}

std::string_view DescribeHuntTargetLabelBasis(std::uint16_t target_type) {
    static constexpr std::array<std::string_view, kHuntTargetTypeCount> kLabels = {
        "sprite silhouette and 1-2 lb meat range",
        "sprite silhouette and 1 lb meat range",
        "non-meat obstacle sheet used as scenery",
        "sprite silhouette and 250-519 lb meat range",
        "sprite silhouette and mid-range hoofed-animal meat values",
        "guidebook antelope wording, plains-only spawn range, and hoofed-animal silhouette",
        "large antlered silhouette, late-route mountain spawn range, and high meat values",
        "sprite silhouette, predator role, and 90-119 lb meat range",
        "waterfowl silhouette and migratory cold-season spawn pattern",
        "small upland-bird silhouette; exact species still unproven",
    };

    if (target_type >= kLabels.size()) {
        return "unknown";
    }

    return kLabels[target_type];
}

std::string_view DescribeMonthName(std::size_t month_index) {
    static constexpr std::array<std::string_view, kRouteHuntMonthCount> kNames = {
        "January",
        "February",
        "March",
        "April",
        "May",
        "June",
        "July",
        "August",
        "September",
        "October",
        "November",
        "December",
    };

    if (month_index >= kNames.size()) {
        return "Unknown";
    }

    return kNames[month_index];
}

std::string_view DescribeHuntSoundStateOffset(std::uint16_t resource_id) {
    switch (resource_id) {
    case 0x09c4:
        return "0x94";
    case 0x09c5:
        return "0x98";
    case 0x09c6:
        return "0x9c";
    case 0x09c7:
        return "0xa0";
    case 0x09c8:
        return "0xa4";
    default:
        return "unknown";
    }
}

std::string_view DescribeHuntSoundUsageLabel(std::uint16_t resource_id) {
    switch (resource_id) {
    case 0x09c4:
        return "shot_fire";
    case 0x09c5:
        return "no_ammo_click";
    case 0x09c6:
        return "large_game_hit";
    case 0x09c7:
        return "small_game_hit_or_bird_land";
    case 0x09c8:
        return "bird_remove_or_escape";
    default:
        return "unknown";
    }
}

std::string_view DescribeHuntSoundUsageBasis(std::uint16_t resource_id) {
    switch (resource_id) {
    case 0x09c4:
        return "played by OtHandleHuntShot after a valid fired shot";
    case 0x09c5:
        return "played by OtHandleHuntShot when the player clicks with zero bullets";
    case 0x09c6:
        return "played by OtResolveHuntShotHit for larger non-bird prey types";
    case 0x09c7:
        return "played by OtResolveHuntShotHit for rabbit/squirrel/antelope and by bird fall handling";
    case 0x09c8:
        return "played by OtAdvanceHuntTargets when a falling bird is removed instead of landing";
    default:
        return "usage not recovered";
    }
}

std::optional<PositionedBitmapDescriptor> TryLoadPositionedBitmapDescriptor(HMODULE module,
                                                                            std::uint16_t resource_id) {
    const auto bytes = TryLoadResourceBytes(module, kPositionedBitmapType, resource_id);
    if (!bytes.has_value()) {
        return std::nullopt;
    }
    return ParsePositionedBitmapDescriptor(*bytes);
}

void WriteIndexedBmp(const std::filesystem::path& output_path,
                     std::int16_t width_value,
                     std::int16_t height_value,
                     const std::vector<PaletteEntry>& palette,
                     const std::vector<std::uint8_t>& pixels) {
    if (width_value <= 0 || height_value <= 0) {
        throw std::runtime_error("invalid bitmap dimensions");
    }

    const std::uint32_t width = static_cast<std::uint32_t>(width_value);
    const std::uint32_t height = static_cast<std::uint32_t>(height_value);
    const std::uint32_t stride = Align4(width);
    const std::uint32_t pixel_bytes = stride * height;
    const std::uint32_t palette_entries = static_cast<std::uint32_t>(palette.size());
    const std::uint32_t palette_bytes = palette_entries * 4u;
    const std::uint32_t header_bytes = 14u + 40u + palette_bytes;
    const std::uint32_t file_bytes = header_bytes + pixel_bytes;

    std::vector<std::uint8_t> output(file_bytes, 0);

    auto write_u16 = [&output](std::size_t offset, std::uint16_t value) {
        output[offset] = static_cast<std::uint8_t>(value & 0xffu);
        output[offset + 1] = static_cast<std::uint8_t>((value >> 8) & 0xffu);
    };
    auto write_u32 = [&output](std::size_t offset, std::uint32_t value) {
        output[offset] = static_cast<std::uint8_t>(value & 0xffu);
        output[offset + 1] = static_cast<std::uint8_t>((value >> 8) & 0xffu);
        output[offset + 2] = static_cast<std::uint8_t>((value >> 16) & 0xffu);
        output[offset + 3] = static_cast<std::uint8_t>((value >> 24) & 0xffu);
    };

    output[0] = 'B';
    output[1] = 'M';
    write_u32(2, file_bytes);
    write_u32(10, header_bytes);

    write_u32(14, 40u);
    write_u32(18, width);
    write_u32(22, height);
    write_u16(26, 1u);
    write_u16(28, 8u);
    write_u32(34, pixel_bytes);
    write_u32(46, palette_entries);
    write_u32(50, palette_entries);

    std::size_t palette_offset = 54;
    for (const auto& entry : palette) {
        output[palette_offset] = entry.blue;
        output[palette_offset + 1] = entry.green;
        output[palette_offset + 2] = entry.red;
        output[palette_offset + 3] = 0;
        palette_offset += 4;
    }

    const std::size_t copy_bytes =
        (std::min)(pixels.size(), static_cast<std::size_t>(pixel_bytes));
    std::copy_n(pixels.begin(), copy_bytes, output.begin() + header_bytes);

    std::ofstream stream(output_path, std::ios::binary);
    if (!stream) {
        throw std::runtime_error("failed to open output bmp for writing");
    }

    stream.write(reinterpret_cast<const char*>(output.data()),
                 static_cast<std::streamsize>(output.size()));
}

void WriteBinaryFile(const std::filesystem::path& output_path,
                     const std::vector<std::uint8_t>& bytes) {
    std::ofstream stream(output_path, std::ios::binary);
    if (!stream) {
        throw std::runtime_error("failed to open output file for writing");
    }

    stream.write(reinterpret_cast<const char*>(bytes.data()),
                 static_cast<std::streamsize>(bytes.size()));
}

std::optional<std::string> DumpRawBitmapResource(const std::filesystem::path& bitmap_dir,
                                                 HMODULE module,
                                                 const std::vector<PaletteEntry>& palette,
                                                 std::uint16_t resource_id,
                                                 std::int16_t width,
                                                 std::int16_t height,
                                                 std::string_view stem,
                                                 std::size_t* pixel_bytes_out = nullptr) {
    if (pixel_bytes_out != nullptr) {
        *pixel_bytes_out = 0;
    }
    if (resource_id == 0) {
        return std::nullopt;
    }

    const auto pixels = TryLoadResourceBytes(module, kRtRsrc, resource_id);
    if (!pixels.has_value()) {
        return std::nullopt;
    }

    const auto bmp_name =
        std::string(stem) + "_bitmap_" + Hex4(resource_id) + ".bmp";
    const auto bmp_path = bitmap_dir / bmp_name;
    WriteIndexedBmp(bmp_path, width, height, palette, *pixels);

    if (pixel_bytes_out != nullptr) {
        *pixel_bytes_out = pixels->size();
    }

    return (std::filesystem::path("bitmaps") / bmp_name).string();
}

std::optional<std::string> DumpRawBytesFile(const std::filesystem::path& output_dir,
                                            std::string_view file_name,
                                            const std::vector<std::uint8_t>& bytes) {
    if (bytes.empty()) {
        return std::nullopt;
    }

    const auto output_path = output_dir / std::string(file_name);
    std::ofstream stream(output_path, std::ios::binary);
    if (!stream) {
        throw std::runtime_error("failed to open output data file for writing");
    }

    stream.write(reinterpret_cast<const char*>(bytes.data()),
                 static_cast<std::streamsize>(bytes.size()));
    return output_path.filename().string();
}

std::vector<std::uint16_t> ProbeRouteResourceIds(HMODULE module) {
    std::vector<std::uint16_t> ids;
    for (std::uint16_t offset = 0; offset < kRouteProbeCount; ++offset) {
        const std::uint16_t resource_id = static_cast<std::uint16_t>(kRouteResourceBase + offset);
        if (TryLoadResourceBytes(module, kRouteDescriptorType, resource_id).has_value()) {
            ids.push_back(resource_id);
        }
    }
    return ids;
}

void PrintUsage() {
    std::cout
        << "otassetdump - dump Oregon Trail graphics families\n\n"
        << "Usage:\n"
        << "  otassetdump hunt <module> --out-dir <dir> [options]\n"
        << "  otassetdump location <module> --out-dir <dir> [options]\n"
        << "  otassetdump event <module> --out-dir <dir> [options]\n"
        << "  otassetdump trailui <module> --out-dir <dir> [options]\n"
        << "  otassetdump shop <module> --out-dir <dir> [options]\n"
        << "  otassetdump trailmap <module> --out-dir <dir> [options]\n"
        << "  otassetdump travel <module> --out-dir <dir> [options]\n"
        << "  otassetdump rafting <module> --out-dir <dir> [options]\n"
        << "  otassetdump strings <module> --out-dir <dir> [options]\n\n"
        << "  otassetdump hunttargets <module> --out-dir <dir> [options]\n"
        << "  otassetdump huntsounds <module> --out-dir <dir> [options]\n"
        << "  otassetdump hunttable <module> --out-dir <dir>\n\n"
        << "Common options:\n"
        << "  --palette-module <path>      Module that contains the palette resource\n"
        << "  --palette-id <id>            Palette resource id (default: 0x258)\n\n"
        << "Hunt options:\n"
        << "  --start <id>                 First hunt background resource id (default: 0x4b00)\n"
        << "  --end <id>                   Last hunt background resource id (default: 0x4b5f)\n"
        << "  --width <px>                 Hunt background width (default: 0x244)\n"
        << "  --height <px>                Hunt background height (default: 0x132)\n\n"
        << "Location options:\n"
        << "  --layout-module <path>       Module that contains landmark display layout resource\n"
        << "  --layout-id <id>             Landmark display layout resource id (default: 4000)\n\n"
        << "Event options:\n"
        << "  --layout-module <path>       Module that contains event dialog layout descriptors\n"
        << "  --start <id>                 First trail-event descriptor id (default: 1)\n"
        << "  --end <id>                   Last trail-event descriptor id (default: 0x22)\n"
        << "  --normal-layout-id <id>      Event image layout descriptor id (default: 0x12c0)\n"
        << "  --death-layout-id <id>       Death event image layout descriptor id (default: 0x12c3)\n\n"
        << "Trail UI options:\n"
        << "  --base-module <path>         Module that contains the full HUD descriptor (default: same as palette module)\n\n"
        << "Shop options:\n"
        << "  --route-module <path>        Module that contains route descriptors and shop scene layout (default: same as <module>)\n"
        << "  Dumps the known general-store and store-popup positioned bitmap descriptors.\n\n"
        << "Trail Map options:\n"
        << "  --composite-id <id>          Trail composite/map resource id (default: 0xfa2)\n\n"
        << "Travel options:\n"
        << "  --route-module <path>        Module that contains the route-strip descriptor (default: same as <module>)\n"
        << "  --viewport-id <id>           Trail travel viewport resource id (default: 0xfa7)\n\n"
        << "Rafting options:\n"
        << "  --background-id <id>         Rafting background resource id (default: 3000)\n\n"
        << "Hunt Target options:\n"
        << "  --primary-base-id <id>       Base id for primary hunt target sprites (default: 2000)\n"
        << "  --mirror-base-id <id>        Base id for mirrored hunt target sprites (default: 0x834)\n\n"
        << "Hunt Sound options:\n"
        << "  --start <id>                 First hunt sound resource id (default: 0x9c4)\n"
        << "  --end <id>                   Last hunt sound resource id (default: 0x9c8)\n\n"
        << "String options:\n"
        << "  --start <id>                 First string id to dump (default: 0)\n"
        << "  --end <id>                   Last string id to dump (default: 0xffff)\n\n"
        << "Hunt Table options:\n"
        << "  Dumps the per-route, per-month hunt spawn weights read from route descriptor offset 0x1a.\n";
}

void EnsureOutDir(const std::filesystem::path& path) {
    if (path.empty()) {
        throw std::runtime_error("missing --out-dir");
    }
    std::filesystem::create_directories(path);
}

std::vector<PaletteEntry> LoadPaletteForOptions(const std::filesystem::path& palette_module_path,
                                                std::uint16_t palette_id) {
    ModuleHandle palette_module(palette_module_path);
    return ParsePalette(LoadResourceBytes(palette_module.get(), kPaletteType, palette_id));
}

HuntOptions ParseHuntOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for hunt mode");
    }

    HuntOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--start") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --start");
            }
            options.start_id = ParseResourceId(argv[++index]);
        } else if (argument == "--end") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --end");
            }
            options.end_id = ParseResourceId(argv[++index]);
        } else if (argument == "--width") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --width");
            }
            options.width = ParseDimension(argv[++index]);
        } else if (argument == "--height") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --height");
            }
            options.height = ParseDimension(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized hunt option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }
    if (options.end_id < options.start_id) {
        throw std::runtime_error("--end must be greater than or equal to --start");
    }

    EnsureOutDir(options.output_directory);
    return options;
}

LocationOptions ParseLocationOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for location mode");
    }

    LocationOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--layout-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --layout-module");
            }
            options.layout_module_path = argv[++index];
        } else if (argument == "--layout-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --layout-id");
            }
            options.layout_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized location option: " + argument);
        }
    }

    if (options.layout_module_path.empty()) {
        options.layout_module_path = options.module_path;
    }
    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.layout_module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

EventOptions ParseEventOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for event mode");
    }

    EventOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--layout-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --layout-module");
            }
            options.layout_module_path = argv[++index];
        } else if (argument == "--start") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --start");
            }
            options.start_id = ParseResourceId(argv[++index]);
        } else if (argument == "--end") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --end");
            }
            options.end_id = ParseResourceId(argv[++index]);
        } else if (argument == "--normal-layout-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --normal-layout-id");
            }
            options.normal_layout_id = ParseResourceId(argv[++index]);
        } else if (argument == "--death-layout-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --death-layout-id");
            }
            options.death_layout_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized event option: " + argument);
        }
    }

    if (options.layout_module_path.empty()) {
        options.layout_module_path = options.module_path;
    }
    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.layout_module_path;
    }
    if (options.end_id < options.start_id) {
        throw std::runtime_error("--end must be greater than or equal to --start");
    }

    EnsureOutDir(options.output_directory);
    return options;
}

TrailUiOptions ParseTrailUiOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for trailui mode");
    }

    TrailUiOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--base-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --base-module");
            }
            options.base_module_path = argv[++index];
        } else {
            throw std::runtime_error("unrecognized trailui option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }
    if (options.base_module_path.empty()) {
        options.base_module_path = options.palette_module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

ShopOptions ParseShopOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for shop mode");
    }

    ShopOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--route-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --route-module");
            }
            options.route_module_path = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized shop option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }
    if (options.route_module_path.empty()) {
        options.route_module_path = options.module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

TravelOptions ParseTravelOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for travel mode");
    }

    TravelOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--route-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --route-module");
            }
            options.route_module_path = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--viewport-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --viewport-id");
            }
            options.viewport_resource_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized travel option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }
    if (options.route_module_path.empty()) {
        options.route_module_path = options.module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

TrailMapOptions ParseTrailMapOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for trailmap mode");
    }

    TrailMapOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--composite-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --composite-id");
            }
            options.composite_resource_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized trailmap option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

RaftingOptions ParseRaftingOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for rafting mode");
    }

    RaftingOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--background-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --background-id");
            }
            options.background_resource_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized rafting option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

HuntTargetOptions ParseHuntTargetOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for hunttargets mode");
    }

    HuntTargetOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--palette-module") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-module");
            }
            options.palette_module_path = argv[++index];
        } else if (argument == "--palette-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --palette-id");
            }
            options.palette_id = ParseResourceId(argv[++index]);
        } else if (argument == "--primary-base-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --primary-base-id");
            }
            options.primary_base_id = ParseResourceId(argv[++index]);
        } else if (argument == "--mirror-base-id") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --mirror-base-id");
            }
            options.mirror_base_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized hunttargets option: " + argument);
        }
    }

    if (options.palette_module_path.empty()) {
        options.palette_module_path = options.module_path;
    }

    EnsureOutDir(options.output_directory);
    return options;
}

HuntSoundOptions ParseHuntSoundOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for huntsounds mode");
    }

    HuntSoundOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--start") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --start");
            }
            options.start_id = ParseResourceId(argv[++index]);
        } else if (argument == "--end") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --end");
            }
            options.end_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized huntsounds option: " + argument);
        }
    }

    if (options.end_id < options.start_id) {
        throw std::runtime_error("--end must be greater than or equal to --start");
    }

    EnsureOutDir(options.output_directory);
    return options;
}

StringOptions ParseStringOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for strings mode");
    }

    StringOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else if (argument == "--start") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --start");
            }
            options.start_id = ParseResourceId(argv[++index]);
        } else if (argument == "--end") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --end");
            }
            options.end_id = ParseResourceId(argv[++index]);
        } else {
            throw std::runtime_error("unrecognized strings option: " + argument);
        }
    }

    if (options.end_id < options.start_id) {
        throw std::runtime_error("--end must be greater than or equal to --start");
    }

    EnsureOutDir(options.output_directory);
    return options;
}

HuntTableOptions ParseHuntTableOptions(int argc, char** argv) {
    if (argc < 5) {
        throw std::runtime_error("not enough arguments for hunttable mode");
    }

    HuntTableOptions options;
    options.module_path = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--out-dir") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing value for --out-dir");
            }
            options.output_directory = argv[++index];
        } else {
            throw std::runtime_error("unrecognized hunttable option: " + argument);
        }
    }

    EnsureOutDir(options.output_directory);
    return options;
}

void RunHuntMode(const HuntOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "hunt_backgrounds.csv");
    if (!csv) {
        throw std::runtime_error("failed to open hunt_backgrounds.csv for writing");
    }

    csv << "resource_id,width,height,pixel_bytes,bmp_file\n";

    for (std::uint32_t value = options.start_id; value <= options.end_id; ++value) {
        const auto resource_id = static_cast<std::uint16_t>(value);
        const auto pixels = TryLoadResourceBytes(module.get(), kRtRsrc, resource_id);
        if (!pixels.has_value()) {
            continue;
        }

        const auto bmp_name = "hunt_" + Hex4(resource_id) + ".bmp";
        const auto bmp_path = bitmap_dir / bmp_name;
        WriteIndexedBmp(bmp_path, options.width, options.height, palette, *pixels);

        csv << "0x" << Hex4(resource_id)
            << "," << options.width
            << "," << options.height
            << "," << pixels->size()
            << "," << CsvEscape((std::filesystem::path("bitmaps") / bmp_name).string())
            << "\n";
    }
}

void RunLocationMode(const LocationOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);
    ModuleHandle layout_module(options.layout_module_path);

    const auto layout_bytes =
        LoadResourceBytes(layout_module.get(), kLandmarkDisplayType, options.layout_id);
    const auto layout = ParseLandmarkDisplayDescriptor(layout_bytes);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "location_images.csv");
    if (!csv) {
        throw std::runtime_error("failed to open location_images.csv for writing");
    }

    csv << "route_resource_id,route_id,route_name,width,height";
    for (std::size_t slot_index = 0; slot_index < kLocationImageSlotCount; ++slot_index) {
        csv << ",slot" << slot_index << "_bitmap_resource_id";
    }
    for (std::size_t slot_index = 0; slot_index < kLocationImageSlotCount; ++slot_index) {
        csv << ",slot" << slot_index << "_bmp_file";
    }
    csv << "\n";

    for (const auto route_resource_id : ProbeRouteResourceIds(module.get())) {
        const auto route_bytes = LoadResourceBytes(module.get(), kRouteDescriptorType, route_resource_id);
        if (route_bytes.size() < 2) {
            continue;
        }

        const auto route_id = ReadU16(route_bytes, 0x00);
        const auto route_name =
            LoadStringById(module.get(),
                           static_cast<std::uint16_t>(kRouteNameStringBase + route_id * 0x10u))
                .value_or("");
        std::array<std::uint16_t, kLocationImageSlotCount> bitmap_resource_ids{};
        std::array<std::string, kLocationImageSlotCount> bmp_files{};

        for (std::size_t slot_index = 0; slot_index < kLocationImageSlotCount; ++slot_index) {
            const std::size_t slot_offset = kRouteLocationImageOffset + slot_index * sizeof(std::uint16_t);
            if (slot_offset + sizeof(std::uint16_t) > route_bytes.size()) {
                continue;
            }

            const auto bitmap_resource_id = ReadU16(route_bytes, slot_offset);
            bitmap_resource_ids[slot_index] = bitmap_resource_id;
            if (bitmap_resource_id == 0) {
                continue;
            }

            const auto pixels = TryLoadResourceBytes(module.get(), kRtRsrc, bitmap_resource_id);
            if (!pixels.has_value()) {
                continue;
            }

            const auto bmp_name =
                "route_" + Hex4(route_id) +
                "_slot" + std::to_string(slot_index) +
                "_bitmap_" + Hex4(bitmap_resource_id) + ".bmp";
            const auto bmp_path = bitmap_dir / bmp_name;
            WriteIndexedBmp(
                bmp_path,
                layout.bitmap_width,
                layout.bitmap_height,
                palette,
                *pixels);
            bmp_files[slot_index] = (std::filesystem::path("bitmaps") / bmp_name).string();
        }

        csv << "0x" << Hex4(route_resource_id)
            << ",0x" << Hex4(route_id)
            << "," << CsvEscape(route_name)
            << "," << layout.bitmap_width
            << "," << layout.bitmap_height;
        for (const auto bitmap_resource_id : bitmap_resource_ids) {
            csv << ",0x" << Hex4(bitmap_resource_id);
        }
        for (const auto& bmp_file : bmp_files) {
            csv << "," << CsvEscape(bmp_file);
        }
        csv << "\n";
    }
}

void RunEventMode(const EventOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);
    ModuleHandle layout_module(options.layout_module_path);

    const auto normal_layout = ParsePositionedBitmapDescriptor(
        LoadResourceBytes(layout_module.get(), kPositionedBitmapType, options.normal_layout_id));
    const auto death_layout = ParsePositionedBitmapDescriptor(
        LoadResourceBytes(layout_module.get(), kPositionedBitmapType, options.death_layout_id));

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "trail_event_images.csv");
    if (!csv) {
        throw std::runtime_error("failed to open trail_event_images.csv for writing");
    }

    csv << "event_resource_id,event_code,title_string_id,title_text,layout_descriptor_id,"
           "image_slot_0,image_slot_1,image_slot_2,image_slot_3,audio_raw_resource_id,"
           "audio_mode_flag,guide_topic_id,slot0_bmp_file,slot1_bmp_file,slot2_bmp_file,slot3_bmp_file\n";

    for (std::uint32_t value = options.start_id; value <= options.end_id; ++value) {
        const auto resource_id = static_cast<std::uint16_t>(value);
        const auto bytes = TryLoadResourceBytes(module.get(), kTrailEventDescriptorType, resource_id);
        if (!bytes.has_value()) {
            continue;
        }
        if (bytes->size() < kTrailEventMinBytes) {
            throw std::runtime_error(
                "trail event descriptor is smaller than expected for resource 0x" + Hex4(resource_id));
        }

        const auto event_code = ReadU16(*bytes, 0x02);
        const auto title_string_id = static_cast<std::uint16_t>(event_code + 600u);
        const auto title_text = LoadStringById(layout_module.get(), title_string_id).value_or("");
        const auto audio_raw_resource_id = ReadU16(*bytes, 0x1e);
        const auto audio_mode_flag = ReadU16(*bytes, 0x20);
        const auto guide_topic_id = ReadU16(*bytes, 0x22);
        const auto layout_descriptor_id =
            static_cast<std::uint16_t>(event_code == 1 ? options.death_layout_id
                                                       : options.normal_layout_id);
        const auto& layout = event_code == 1 ? death_layout : normal_layout;

        std::array<std::uint16_t, kTrailEventImageSlotCount> image_slots = {
            ReadU16(*bytes, 0x0c),
            ReadU16(*bytes, 0x0e),
            ReadU16(*bytes, 0x10),
            ReadU16(*bytes, 0x12),
        };
        std::array<std::string, kTrailEventImageSlotCount> bmp_files{};

        for (std::size_t slot_index = 0; slot_index < image_slots.size(); ++slot_index) {
            const auto image_resource_id = image_slots[slot_index];
            if (image_resource_id == 0) {
                continue;
            }

            const auto pixels = TryLoadResourceBytes(module.get(), kRtRsrc, image_resource_id);
            if (!pixels.has_value()) {
                continue;
            }

            const auto bmp_name =
                "event_" + Hex4(resource_id) +
                "_code_" + Hex4(event_code) +
                "_slot" + std::to_string(slot_index) +
                "_image_" + Hex4(image_resource_id) + ".bmp";
            const auto bmp_path = bitmap_dir / bmp_name;
            WriteIndexedBmp(bmp_path, layout.width, layout.height, palette, *pixels);
            bmp_files[slot_index] = (std::filesystem::path("bitmaps") / bmp_name).string();
        }

        csv << "0x" << Hex4(resource_id)
            << ",0x" << Hex4(event_code)
            << ",0x" << Hex4(title_string_id)
            << "," << CsvEscape(title_text)
            << ",0x" << Hex4(layout_descriptor_id)
            << ",0x" << Hex4(image_slots[0])
            << ",0x" << Hex4(image_slots[1])
            << ",0x" << Hex4(image_slots[2])
            << ",0x" << Hex4(image_slots[3])
            << ",0x" << Hex4(audio_raw_resource_id)
            << ",0x" << Hex4(audio_mode_flag)
            << ",0x" << Hex4(guide_topic_id)
            << "," << CsvEscape(bmp_files[0])
            << "," << CsvEscape(bmp_files[1])
            << "," << CsvEscape(bmp_files[2])
            << "," << CsvEscape(bmp_files[3])
            << "\n";
    }
}

void RunTrailUiMode(const TrailUiOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);
    ModuleHandle base_module(options.base_module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "trail_ui_assets.csv");
    if (!csv) {
        throw std::runtime_error("failed to open trail_ui_assets.csv for writing");
    }

    csv << "category,label,descriptor_id,x,y,width,height,bitmap_resource_id,pixel_bytes,bmp_file\n";

    auto dump_descriptor =
        [&](std::string_view category,
            std::string_view label,
            HMODULE source_module,
            std::uint16_t descriptor_id,
            std::string_view stem_prefix) {
            const auto descriptor_bytes =
                LoadResourceBytes(source_module, kPositionedBitmapType, descriptor_id);
            const auto descriptor = ParsePositionedBitmapDescriptor(descriptor_bytes);
            std::size_t pixel_bytes = 0;
            std::string bmp_file;
            if (descriptor.bitmap_resource_id != 0) {
                const auto dumped = DumpRawBitmapResource(
                    bitmap_dir,
                    source_module,
                    palette,
                    descriptor.bitmap_resource_id,
                    descriptor.width,
                    descriptor.height,
                    std::string(stem_prefix) + "_" + Hex4(descriptor_id),
                    &pixel_bytes);
                if (dumped.has_value()) {
                    bmp_file = *dumped;
                }
            }

            csv << CsvEscape(category)
                << "," << CsvEscape(label)
                << ",0x" << Hex4(descriptor_id)
                << "," << descriptor.x
                << "," << descriptor.y
                << "," << descriptor.width
                << "," << descriptor.height
                << ",0x" << Hex4(descriptor.bitmap_resource_id)
                << "," << pixel_bytes
                << "," << CsvEscape(bmp_file)
                << "\n";

            return descriptor;
        };

    dump_descriptor("hud", "trail_hud_background", base_module.get(), options.hud_descriptor_id, "trail_hud");

    for (std::uint32_t value = options.control_descriptor_start;
         value <= options.control_descriptor_end;
         ++value) {
        const auto descriptor_id = static_cast<std::uint16_t>(value);
        dump_descriptor(
            "control",
            "trail_control_" + Hex4(descriptor_id),
            module.get(),
            descriptor_id,
            "trail_control");
    }

    const auto map_descriptor = dump_descriptor(
        "map_descriptor",
        "trail_map_frame",
        module.get(),
        options.map_descriptor_id,
        "trail_map_descriptor");
    dump_descriptor(
        "map_overlay",
        "trail_map_overlay",
        module.get(),
        options.map_overlay_descriptor_id,
        "trail_map_overlay");

    for (std::uint32_t value = options.map_bitmap_start; value <= options.map_bitmap_end; ++value) {
        const auto bitmap_resource_id = static_cast<std::uint16_t>(value);
        std::size_t pixel_bytes = 0;
        std::string bmp_file;
        const auto dumped = DumpRawBitmapResource(
            bitmap_dir,
            module.get(),
            palette,
            bitmap_resource_id,
            map_descriptor.width,
            map_descriptor.height,
            "trail_map_frame_" + Hex4(bitmap_resource_id),
            &pixel_bytes);
        if (dumped.has_value()) {
            bmp_file = *dumped;
        }

        csv << "map_frame"
            << "," << CsvEscape("trail_map_bitmap_" + Hex4(bitmap_resource_id))
            << ",0x" << Hex4(options.map_descriptor_id)
            << "," << map_descriptor.x
            << "," << map_descriptor.y
            << "," << map_descriptor.width
            << "," << map_descriptor.height
            << ",0x" << Hex4(bitmap_resource_id)
            << "," << pixel_bytes
            << "," << CsvEscape(bmp_file)
            << "\n";
    }
}

void RunShopMode(const ShopOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);
    ModuleHandle route_module(options.route_module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "shop_assets.csv");
    if (!csv) {
        throw std::runtime_error("failed to open shop_assets.csv for writing");
    }

    csv << "category,label,descriptor_id,x,y,width,height,bitmap_resource_id,pixel_bytes,bmp_file\n";

    struct ShopDescriptorSpec {
        const char* category;
        const char* label;
        std::uint16_t descriptor_id;
    };

    constexpr std::array<ShopDescriptorSpec, 12> kShopDescriptors = {{
        {"general_store", "general_store_art_2808", 0x2808},
        {"general_store", "general_store_art_2809", 0x2809},
        {"general_store", "general_store_art_2828", 0x2828},
        {"general_store", "general_store_art_2829", 0x2829},
        {"general_store", "general_store_art_282a", 0x282a},
        {"general_store", "general_store_art_282b", 0x282b},
        {"store_popup", "store_popup_art_2826", 0x2826},
        {"store_popup", "store_popup_art_2827", 0x2827},
        {"store_popup", "store_popup_art_282c", 0x282c},
        {"store_popup", "store_popup_art_282d", 0x282d},
        {"store_popup", "store_popup_art_282e", 0x282e},
        {"store_popup", "store_popup_art_282f", 0x282f},
    }};

    for (const auto& spec : kShopDescriptors) {
        const auto descriptor = TryLoadPositionedBitmapDescriptor(module.get(), spec.descriptor_id);
        if (!descriptor.has_value()) {
            continue;
        }

        std::size_t pixel_bytes = 0;
        std::string bmp_file;
        if (descriptor->bitmap_resource_id != 0) {
            const auto dumped = DumpRawBitmapResource(
                bitmap_dir,
                module.get(),
                palette,
                descriptor->bitmap_resource_id,
                descriptor->width,
                descriptor->height,
                std::string(spec.label),
                &pixel_bytes);
            if (dumped.has_value()) {
                bmp_file = *dumped;
            }
        }

        csv << CsvEscape(spec.category)
            << "," << CsvEscape(spec.label)
            << ",0x" << Hex4(spec.descriptor_id)
            << "," << descriptor->x
            << "," << descriptor->y
            << "," << descriptor->width
            << "," << descriptor->height
            << ",0x" << Hex4(descriptor->bitmap_resource_id)
            << "," << pixel_bytes
            << "," << CsvEscape(bmp_file)
            << "\n";
    }

    const auto shop_scene_descriptor = TryLoadPositionedBitmapDescriptor(route_module.get(), 0x05dd);
    if (!shop_scene_descriptor.has_value()) {
        return;
    }

    std::ofstream route_csv(options.output_directory / "shop_location_images.csv");
    if (!route_csv) {
        throw std::runtime_error("failed to open shop_location_images.csv for writing");
    }

    route_csv << "route_resource_id,route_name,shop_bitmap_resource_id,width,height,pixel_bytes,bmp_file\n";

    for (const auto route_resource_id : ProbeRouteResourceIds(route_module.get())) {
        const auto route_bytes = LoadResourceBytes(route_module.get(), kRouteDescriptorType, route_resource_id);
        if (route_bytes.size() < 0x132) {
            continue;
        }

        const auto shop_bitmap_resource_id = ReadU16(route_bytes, 0x130);
        std::size_t pixel_bytes = 0;
        std::string bmp_file;
        if (shop_bitmap_resource_id != 0) {
            const auto dumped = DumpRawBitmapResource(
                bitmap_dir,
                route_module.get(),
                palette,
                shop_bitmap_resource_id,
                shop_scene_descriptor->width,
                shop_scene_descriptor->height,
                "shop_location_" + Hex4(route_resource_id),
                &pixel_bytes);
            if (dumped.has_value()) {
                bmp_file = *dumped;
            }
        }

        const auto route_id = ReadU16(route_bytes, 0x00);
        const auto route_name =
            LoadStringById(route_module.get(), static_cast<std::uint16_t>(kRouteNameStringBase + route_id * 0x10u))
                .value_or("");

        route_csv << "0x" << Hex4(route_resource_id)
                  << "," << CsvEscape(route_name)
                  << ",0x" << Hex4(shop_bitmap_resource_id)
                  << "," << shop_scene_descriptor->width
                  << "," << shop_scene_descriptor->height
                  << "," << pixel_bytes
                  << "," << CsvEscape(bmp_file)
                  << "\n";
    }
}

void RunTrailMapMode(const TrailMapOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    const auto aux_dir = options.output_directory / "aux";
    std::filesystem::create_directories(bitmap_dir);
    std::filesystem::create_directories(aux_dir);

    const auto descriptor_bytes =
        LoadResourceBytes(module.get(), kCompositeAssetType, options.composite_resource_id);
    const auto descriptor = ParseCompositeAssetDescriptor(descriptor_bytes);

    std::ofstream metadata(options.output_directory / "trail_map_composite.csv");
    if (!metadata) {
        throw std::runtime_error("failed to open trail_map_composite.csv for writing");
    }

    metadata
        << "composite_resource_id,x,y,width,height,bitmap_resource_id,aux_0,aux_1,aux_2,aux_3\n"
        << "0x" << Hex4(options.composite_resource_id)
        << "," << descriptor.x
        << "," << descriptor.y
        << "," << descriptor.width
        << "," << descriptor.height
        << ",0x" << Hex4(descriptor.bitmap_resource_id)
        << ",0x" << Hex4(descriptor.aux_resource_ids[0])
        << ",0x" << Hex4(descriptor.aux_resource_ids[1])
        << ",0x" << Hex4(descriptor.aux_resource_ids[2])
        << ",0x" << Hex4(descriptor.aux_resource_ids[3])
        << "\n";

    std::ofstream asset_csv(options.output_directory / "trail_map_assets.csv");
    if (!asset_csv) {
        throw std::runtime_error("failed to open trail_map_assets.csv for writing");
    }
    asset_csv << "category,label,resource_id,width,height,pixel_bytes,bmp_file\n";

    if (descriptor.bitmap_resource_id != 0) {
        std::size_t pixel_bytes = 0;
        std::string bmp_file;
        const auto dumped = DumpRawBitmapResource(
            bitmap_dir,
            module.get(),
            palette,
            descriptor.bitmap_resource_id,
            descriptor.width,
            descriptor.height,
            "trail_map_composite",
            &pixel_bytes);
        if (dumped.has_value()) {
            bmp_file = *dumped;
        }

        asset_csv << "composite_bitmap"
                  << "," << CsvEscape("trail_map_composite_bitmap")
                  << ",0x" << Hex4(descriptor.bitmap_resource_id)
                  << "," << descriptor.width
                  << "," << descriptor.height
                  << "," << pixel_bytes
                  << "," << CsvEscape(bmp_file)
                  << "\n";
    }

    std::ofstream aux_csv(options.output_directory / "trail_map_aux.csv");
    if (!aux_csv) {
        throw std::runtime_error("failed to open trail_map_aux.csv for writing");
    }
    aux_csv << "slot,variant_label,resource_id,size,point_count,data_file\n";

    std::ofstream point_csv(options.output_directory / "trail_map_points.csv");
    if (!point_csv) {
        throw std::runtime_error("failed to open trail_map_points.csv for writing");
    }
    point_csv << "slot,variant_label,resource_id,point_index,x,y\n";

    for (std::size_t index = 0; index < descriptor.aux_resource_ids.size(); ++index) {
        const auto resource_id = descriptor.aux_resource_ids[index];
        std::size_t byte_count = 0;
        std::size_t point_count = 0;
        std::string data_file;
        const auto variant_label = DescribeTrailMapVariantSlot(index);
        if (resource_id != 0) {
            const auto bytes = TryLoadResourceBytes(module.get(), kCompositeAuxType, resource_id);
            if (bytes.has_value()) {
                byte_count = bytes->size();
                const auto points = ParsePoint16Pairs(*bytes);
                point_count = points.size();
                const auto dumped = DumpRawBytesFile(
                    aux_dir,
                    "trail_map_aux_" + std::to_string(index) + "_" + Hex4(resource_id) + ".bin",
                    *bytes);
                if (dumped.has_value()) {
                    data_file = (std::filesystem::path("aux") / *dumped).string();
                }

                for (std::size_t point_index = 0; point_index < points.size(); ++point_index) {
                    point_csv << index
                              << "," << CsvEscape(variant_label)
                              << ",0x" << Hex4(resource_id)
                              << "," << point_index
                              << "," << points[point_index].x
                              << "," << points[point_index].y
                              << "\n";
                }
            }
        }

        aux_csv << index
                << "," << CsvEscape(variant_label)
                << ",0x" << Hex4(resource_id)
                << "," << byte_count
                << "," << point_count
                << "," << CsvEscape(data_file)
                << "\n";
    }
}

void RunTravelMode(const TravelOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);
    ModuleHandle route_module(options.route_module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    const auto descriptor_bytes =
        LoadResourceBytes(module.get(), kTrailTravelViewportType, options.viewport_resource_id);
    const auto descriptor = ParseTrailTravelViewportDescriptor(descriptor_bytes);

    std::ofstream csv(options.output_directory / "trail_travel_assets.csv");
    if (!csv) {
        throw std::runtime_error("failed to open trail_travel_assets.csv for writing");
    }

    csv << "category,label,resource_id,width,height,pixel_bytes,bmp_file\n";

    auto dump_raw =
        [&](std::string_view category,
            std::string_view label,
            std::uint16_t resource_id,
            std::int16_t width,
            std::int16_t height,
            std::string_view stem) {
            std::size_t pixel_bytes = 0;
            std::string bmp_file;
            const auto dumped = DumpRawBitmapResource(
                bitmap_dir,
                module.get(),
                palette,
                resource_id,
                width,
                height,
                stem,
                &pixel_bytes);
            if (dumped.has_value()) {
                bmp_file = *dumped;
            }

            csv << CsvEscape(category)
                << "," << CsvEscape(label)
                << ",0x" << Hex4(resource_id)
                << "," << width
                << "," << height
                << "," << pixel_bytes
                << "," << CsvEscape(bmp_file)
                << "\n";
        };

    {
        std::ofstream metadata(options.output_directory / "trail_travel_viewport.csv");
        if (!metadata) {
            throw std::runtime_error("failed to open trail_travel_viewport.csv for writing");
        }

        metadata
            << "viewport_resource_id,view_x,view_y,view_width,view_height,"
            << "ground_region_y,ground_region_height,sky_region_y,sky_region_height,"
            << "base_layer_0_y,base_layer_0_width,base_layer_0_height,base_layer_0_aux,base_layer_0_resource_id,"
            << "base_layer_1_y,base_layer_1_width,base_layer_1_height,base_layer_1_aux,base_layer_1_resource_id,"
            << "animated_strip_x,animated_strip_y,animated_strip_width,animated_strip_height,"
            << "animated_frame_0,animated_frame_1,animated_frame_2,animated_frame_3,animated_frame_4,"
            << "route_strip_descriptor_id\n";

        metadata
            << "0x" << Hex4(options.viewport_resource_id)
            << "," << descriptor.view_x
            << "," << descriptor.view_y
            << "," << descriptor.view_width
            << "," << descriptor.view_height
            << "," << descriptor.ground_region_y
            << "," << descriptor.ground_region_height
            << "," << descriptor.sky_region_y
            << "," << descriptor.sky_region_height
            << "," << descriptor.base_layer_0_y
            << "," << descriptor.base_layer_0_width
            << "," << descriptor.base_layer_0_height
            << "," << descriptor.base_layer_0_aux
            << ",0x" << Hex4(descriptor.base_layer_0_resource_id)
            << "," << descriptor.base_layer_1_y
            << "," << descriptor.base_layer_1_width
            << "," << descriptor.base_layer_1_height
            << "," << descriptor.base_layer_1_aux
            << ",0x" << Hex4(descriptor.base_layer_1_resource_id)
            << "," << descriptor.animated_strip_x
            << "," << descriptor.animated_strip_y
            << "," << descriptor.animated_strip_width
            << "," << descriptor.animated_strip_height
            << ",0x" << Hex4(descriptor.animated_frame_resource_ids[0])
            << ",0x" << Hex4(descriptor.animated_frame_resource_ids[1])
            << ",0x" << Hex4(descriptor.animated_frame_resource_ids[2])
            << ",0x" << Hex4(descriptor.animated_frame_resource_ids[3])
            << ",0x" << Hex4(descriptor.animated_frame_resource_ids[4])
            << ",0x" << Hex4(descriptor.route_strip_descriptor_id)
            << "\n";
    }

    if (descriptor.base_layer_0_resource_id != 0) {
        dump_raw(
            "base_layer",
            "travel_base_layer_0",
            descriptor.base_layer_0_resource_id,
            descriptor.base_layer_0_width,
            descriptor.base_layer_0_height,
            "travel_base_layer_0");
    }
    if (descriptor.base_layer_1_resource_id != 0) {
        dump_raw(
            "base_layer",
            "travel_base_layer_1",
            descriptor.base_layer_1_resource_id,
            descriptor.base_layer_1_width,
            descriptor.base_layer_1_height,
            "travel_base_layer_1");
    }

    for (std::size_t index = 0; index < descriptor.animated_frame_resource_ids.size(); ++index) {
        const auto resource_id = descriptor.animated_frame_resource_ids[index];
        if (resource_id == 0) {
            continue;
        }

        dump_raw(
            "animated_frame",
            "travel_animated_frame_" + std::to_string(index),
            resource_id,
            descriptor.animated_strip_width,
            descriptor.animated_strip_height,
            "travel_animated_frame_" + std::to_string(index));
    }

    for (const auto resource_id : {0x3b12u, 0x3b13u, 0x3b14u, 0x3b15u, 0x3b16u, 0x3b17u}) {
        dump_raw(
            "overlay_frame",
            "travel_overlay_" + Hex4(static_cast<std::uint16_t>(resource_id)),
            static_cast<std::uint16_t>(resource_id),
            descriptor.animated_strip_width,
            descriptor.animated_strip_height,
            "travel_overlay_" + Hex4(static_cast<std::uint16_t>(resource_id)));
    }

    if (descriptor.route_strip_descriptor_id != 0) {
        const auto route_strip =
            TryLoadPositionedBitmapDescriptor(route_module.get(), descriptor.route_strip_descriptor_id);
        if (route_strip.has_value()) {
            std::size_t pixel_bytes = 0;
            std::string bmp_file;
            if (route_strip->bitmap_resource_id != 0) {
                const auto dumped = DumpRawBitmapResource(
                    bitmap_dir,
                    route_module.get(),
                    palette,
                    route_strip->bitmap_resource_id,
                    route_strip->width,
                    route_strip->height,
                    "travel_route_strip_" + Hex4(descriptor.route_strip_descriptor_id),
                    &pixel_bytes);
                if (dumped.has_value()) {
                    bmp_file = *dumped;
                }
            }

            csv << "route_strip"
                << "," << CsvEscape("travel_route_strip_descriptor")
                << ",0x" << Hex4(route_strip->bitmap_resource_id)
                << "," << route_strip->width
                << "," << route_strip->height
                << "," << pixel_bytes
                << "," << CsvEscape(bmp_file)
                << "\n";
        }
    }
}

void RunRaftingMode(const RaftingOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "rafting_assets.csv");
    if (!csv) {
        throw std::runtime_error("failed to open rafting_assets.csv for writing");
    }

    csv << "category,label,resource_id,width,height,frame_width,frame_height,frame_count,pixel_bytes,bmp_file\n";

    auto dump_raw =
        [&](std::string_view category,
            std::string_view label,
            std::uint16_t resource_id,
            std::int16_t width,
            std::int16_t height,
            std::int16_t frame_width,
            std::int16_t frame_height,
            std::uint16_t frame_count,
            std::string_view stem) {
            std::size_t pixel_bytes = 0;
            std::string bmp_file;
            const auto dumped = DumpRawBitmapResource(
                bitmap_dir,
                module.get(),
                palette,
                resource_id,
                width,
                height,
                stem,
                &pixel_bytes);
            if (dumped.has_value()) {
                bmp_file = *dumped;
            }

            csv << CsvEscape(category)
                << "," << CsvEscape(label)
                << ",0x" << Hex4(resource_id)
                << "," << width
                << "," << height
                << "," << frame_width
                << "," << frame_height
                << "," << frame_count
                << "," << pixel_bytes
                << "," << CsvEscape(bmp_file)
                << "\n";
        };

    dump_raw(
        "background",
        "rafting_background",
        options.background_resource_id,
        0x21d,
        0x180,
        0x21d,
        0x180,
        1,
        "rafting_background");

    struct SpriteSheetSpec {
        std::uint16_t resource_id;
        std::int16_t frame_width;
        std::int16_t frame_height;
        std::uint16_t frame_count;
        const char* label;
    };

    constexpr std::array<SpriteSheetSpec, 5> kSpriteSheets = {{
        {0x0c1c, 0x48, 0x3d, 6, "rafting_sprite_sheet_0"},
        {0x0c1d, 0x36, 0x18, 7, "rafting_sprite_sheet_1"},
        {0x0c1e, 0x2d, 0x17, 7, "rafting_sprite_sheet_2"},
        {0x0c1f, 0x3e, 0x1c, 7, "rafting_sprite_sheet_3"},
        {0x0c20, 0x0b, 0x0b, 1, "rafting_sprite_sheet_4"},
    }};

    for (const auto& spec : kSpriteSheets) {
        dump_raw(
            "sprite_sheet",
            spec.label,
            spec.resource_id,
            static_cast<std::int16_t>(spec.frame_width * spec.frame_count),
            spec.frame_height,
            spec.frame_width,
            spec.frame_height,
            spec.frame_count,
            spec.label);
    }

    dump_raw(
        "river_strip",
        "rafting_river_strip",
        kDefaultRaftingRiverStripId,
        0x240,
        0x98,
        0x240,
        0x98,
        1,
        "rafting_river_strip");

    const auto mask_bytes = TryLoadResourceBytes(module.get(), kRtRsrc, kDefaultRaftingMaskId);
    std::ofstream metadata(options.output_directory / "rafting_metadata.csv");
    if (!metadata) {
        throw std::runtime_error("failed to open rafting_metadata.csv for writing");
    }
    metadata << "label,resource_id,pixel_bytes,note\n";
    metadata << "rafting_mask,0x" << Hex4(kDefaultRaftingMaskId)
             << "," << (mask_bytes.has_value() ? mask_bytes->size() : 0)
             << "," << CsvEscape("Dimension not confirmed; retained as raw support asset") << "\n";
}

void RunHuntTargetMode(const HuntTargetOptions& options) {
    const auto palette = LoadPaletteForOptions(options.palette_module_path, options.palette_id);
    ModuleHandle module(options.module_path);

    const auto bitmap_dir = options.output_directory / "bitmaps";
    std::filesystem::create_directories(bitmap_dir);

    std::ofstream csv(options.output_directory / "hunt_target_sprites.csv");
    if (!csv) {
        throw std::runtime_error("failed to open hunt_target_sprites.csv for writing");
    }

    csv << "target_type,working_label,behavior_class,label_confidence,label_basis,direction,resource_id,frame_width,frame_height,frame_count,sheet_width,meat_min_lb,meat_max_lb,pixel_bytes,bmp_file\n";

    constexpr std::array<std::int16_t, kHuntTargetTypeCount> kPrimaryFrameHeights = {
        0x17, 0x13, 0x25, 0x26, 0x2f, 0x2b, 0x32, 0x1a, 0x26, 0x1e,
    };
    constexpr std::array<std::int16_t, kHuntTargetTypeCount> kMirrorFrameHeights = {
        0x14, 0x12, 0x25, 0x22, 0x2a, 0x28, 0x2f, 0x16, 0x20, 0x1a,
    };
    constexpr std::array<std::uint16_t, kHuntTargetTypeCount> kFrameCounts = {
        5, 5, 6, 9, 9, 8, 9, 10, 12, 12,
    };
    constexpr std::array<std::uint16_t, kHuntTargetTypeCount> kMeatMinLbs = {
        1, 1, 0, 250, 35, 20, 175, 90, 1, 1,
    };
    constexpr std::array<std::uint16_t, kHuntTargetTypeCount> kMeatMaxLbs = {
        2, 1, 0, 519, 59, 29, 354, 119, 3, 1,
    };

    auto solve_frame_width = [](std::size_t pixel_bytes,
                                std::int16_t frame_height,
                                std::uint16_t frame_count) -> std::optional<std::int16_t> {
        if (frame_height <= 0 || frame_count == 0) {
            return std::nullopt;
        }
        const auto height = static_cast<std::size_t>(frame_height);
        if (pixel_bytes == 0 || pixel_bytes % height != 0) {
            return std::nullopt;
        }

        const auto sheet_stride = pixel_bytes / height;
        for (std::size_t candidate = 1; candidate <= sheet_stride; ++candidate) {
            if (Align4(static_cast<std::uint32_t>(candidate * frame_count)) == sheet_stride) {
                return static_cast<std::int16_t>(candidate);
            }
        }

        return std::nullopt;
    };

    auto dump_variant =
        [&](std::uint16_t target_type,
            std::string_view direction,
            std::uint16_t resource_id,
            std::int16_t frame_height,
            std::uint16_t frame_count) {
            const auto pixels = TryLoadResourceBytes(module.get(), kRtRsrc, resource_id);
            std::size_t pixel_bytes = 0;
            std::string bmp_file;
            std::int16_t frame_width = 0;
            std::int16_t sheet_width = 0;

            if (pixels.has_value()) {
                pixel_bytes = pixels->size();
                const auto solved_frame_width =
                    solve_frame_width(pixel_bytes, frame_height, frame_count);
                if (solved_frame_width.has_value()) {
                    frame_width = *solved_frame_width;
                    sheet_width = static_cast<std::int16_t>(
                        Align4(static_cast<std::uint32_t>(frame_width * frame_count)));
                    const auto bmp_name =
                        "hunt_target_" + std::to_string(target_type) + "_" + std::string(direction) +
                        "_bitmap_" + Hex4(resource_id) + ".bmp";
                    const auto bmp_path = bitmap_dir / bmp_name;
                    WriteIndexedBmp(bmp_path, sheet_width, frame_height, palette, *pixels);
                    bmp_file = (std::filesystem::path("bitmaps") / bmp_name).string();
                }
            }

            csv << target_type
                << "," << CsvEscape(DescribeHuntTargetType(target_type))
                << "," << CsvEscape(DescribeHuntTargetBehaviorClass(target_type))
                << "," << CsvEscape(DescribeHuntTargetLabelConfidence(target_type))
                << "," << CsvEscape(DescribeHuntTargetLabelBasis(target_type))
                << "," << CsvEscape(direction)
                << ",0x" << Hex4(resource_id)
                << "," << frame_width
                << "," << frame_height
                << "," << frame_count
                << "," << sheet_width
                << "," << kMeatMinLbs[target_type]
                << "," << kMeatMaxLbs[target_type]
                << "," << pixel_bytes
                << "," << CsvEscape(bmp_file)
                << "\n";
        };

    for (std::uint16_t target_type = 0; target_type < kHuntTargetTypeCount; ++target_type) {
        dump_variant(
            target_type,
            "primary",
            static_cast<std::uint16_t>(options.primary_base_id + target_type),
            kPrimaryFrameHeights[target_type],
            kFrameCounts[target_type]);
        dump_variant(
            target_type,
            "mirror",
            static_cast<std::uint16_t>(options.mirror_base_id + target_type),
            kMirrorFrameHeights[target_type],
            kFrameCounts[target_type]);
    }
}

void RunHuntSoundMode(const HuntSoundOptions& options) {
    ModuleHandle module(options.module_path);

    const auto audio_dir = options.output_directory / "audio";
    std::filesystem::create_directories(audio_dir);

    std::ofstream csv(options.output_directory / "hunt_sound_resources.csv");
    if (!csv) {
        throw std::runtime_error("failed to open hunt_sound_resources.csv for writing");
    }

    csv << "resource_id,state_offset,usage_label,usage_basis,byte_size,is_wave,format_tag,channels,"
           "sample_rate,bits_per_sample,data_bytes,duration_ms,file\n";

    for (std::uint32_t resource_id = options.start_id; resource_id <= options.end_id; ++resource_id) {
        const auto bytes =
            TryLoadResourceBytes(module.get(), kRtRsrc, static_cast<std::uint16_t>(resource_id));
        if (!bytes.has_value()) {
            continue;
        }

        const auto wave = TryParseWaveMetadata(*bytes);
        const auto stem = "hunt_sound_" + Hex4(static_cast<std::uint16_t>(resource_id));
        const auto extension = wave.has_value() ? ".wav" : ".bin";
        const auto file_name = stem + extension;
        WriteBinaryFile(audio_dir / file_name, *bytes);

        csv << "0x" << Hex4(static_cast<std::uint16_t>(resource_id))
            << "," << CsvEscape(DescribeHuntSoundStateOffset(static_cast<std::uint16_t>(resource_id)))
            << "," << CsvEscape(DescribeHuntSoundUsageLabel(static_cast<std::uint16_t>(resource_id)))
            << "," << CsvEscape(DescribeHuntSoundUsageBasis(static_cast<std::uint16_t>(resource_id)))
            << "," << bytes->size()
            << "," << (wave.has_value() ? "true" : "false");

        if (wave.has_value()) {
            csv << ",0x" << Hex4(wave->format_tag)
                << "," << wave->channel_count
                << "," << wave->sample_rate
                << "," << wave->bits_per_sample
                << "," << wave->data_size
                << "," << wave->duration_ms;
        } else {
            csv << ",,,,,,";
        }

        csv << "," << CsvEscape((std::filesystem::path("audio") / file_name).string()) << "\n";
    }
}

void RunStringMode(const StringOptions& options) {
    ModuleHandle module(options.module_path);

    std::ofstream csv(options.output_directory / "strings.csv");
    if (!csv) {
        throw std::runtime_error("failed to open strings.csv for writing");
    }

    csv << "string_id,text\n";

    for (std::uint32_t string_id = options.start_id; string_id <= options.end_id; ++string_id) {
        const auto text = LoadStringById(module.get(), static_cast<std::uint16_t>(string_id));
        if (!text.has_value()) {
            continue;
        }

        csv << "0x" << Hex4(static_cast<std::uint16_t>(string_id))
            << "," << CsvEscape(*text)
            << "\n";

        if (string_id == 0xffffu) {
            break;
        }
    }
}

void RunHuntTableMode(const HuntTableOptions& options) {
    ModuleHandle module(options.module_path);

    constexpr std::array<std::uint16_t, kHuntTargetTypeCount> kRouteSlotByTargetType = {
        2, 3, 10, 0, 1, 6, 4, 5, 7, 9,
    };

    std::ofstream month_csv(options.output_directory / "hunt_spawn_table.csv");
    if (!month_csv) {
        throw std::runtime_error("failed to open hunt_spawn_table.csv for writing");
    }

    month_csv
        << "route_resource_id,route_id,route_name,month_index,month_name";
    for (std::size_t target_type = 0; target_type < kHuntTargetTypeCount; ++target_type) {
        month_csv << ",type_" << target_type << "_" << DescribeHuntTargetType(static_cast<std::uint16_t>(target_type));
    }
    month_csv << ",unused_slot_8\n";

    std::ofstream summary_csv(options.output_directory / "hunt_spawn_summary.csv");
    if (!summary_csv) {
        throw std::runtime_error("failed to open hunt_spawn_summary.csv for writing");
    }

    summary_csv
        << "route_resource_id,route_id,route_name";
    for (std::size_t target_type = 0; target_type < kHuntTargetTypeCount; ++target_type) {
        const auto label = DescribeHuntTargetType(static_cast<std::uint16_t>(target_type));
        summary_csv << ",type_" << target_type << "_" << label << "_total"
                    << ",type_" << target_type << "_" << label << "_nonzero_months";
    }
    summary_csv << ",unused_slot_8_total,unused_slot_8_nonzero_months\n";

    for (const auto route_resource_id : ProbeRouteResourceIds(module.get())) {
        const auto route_bytes = LoadResourceBytes(module.get(), kRouteDescriptorType, route_resource_id);
        if (route_bytes.size() < (kRouteHuntTableOffset + kRouteHuntMonthCount * kRouteHuntMonthStrideBytes)) {
            continue;
        }

        const auto route_id = ReadU16(route_bytes, 0x00);
        const auto route_name =
            LoadStringById(module.get(), static_cast<std::uint16_t>(kRouteNameStringBase + route_id * 0x10u))
                .value_or("");

        std::array<std::uint32_t, kHuntTargetTypeCount> totals{};
        std::array<std::uint32_t, kHuntTargetTypeCount> nonzero_months{};
        std::uint32_t unused_slot_8_total = 0;
        std::uint32_t unused_slot_8_nonzero_months = 0;

        for (std::size_t month_index = 0; month_index < kRouteHuntMonthCount; ++month_index) {
            const auto month_offset = kRouteHuntTableOffset + month_index * kRouteHuntMonthStrideBytes;
            std::array<std::uint16_t, kRouteHuntSlotCount> raw_slots{};
            for (std::size_t slot_index = 0; slot_index < raw_slots.size(); ++slot_index) {
                raw_slots[slot_index] = ReadU16(route_bytes, month_offset + slot_index * 2u);
            }

            month_csv << "0x" << Hex4(route_resource_id)
                      << ",0x" << Hex4(route_id)
                      << "," << CsvEscape(route_name)
                      << "," << month_index
                      << "," << CsvEscape(DescribeMonthName(month_index));

            for (std::size_t target_type = 0; target_type < kHuntTargetTypeCount; ++target_type) {
                const auto value = raw_slots[kRouteSlotByTargetType[target_type]];
                totals[target_type] += value;
                if (value != 0) {
                    nonzero_months[target_type] += 1;
                }
                month_csv << "," << value;
            }

            unused_slot_8_total += raw_slots[8];
            if (raw_slots[8] != 0) {
                unused_slot_8_nonzero_months += 1;
            }
            month_csv << "," << raw_slots[8] << "\n";
        }

        summary_csv << "0x" << Hex4(route_resource_id)
                    << ",0x" << Hex4(route_id)
                    << "," << CsvEscape(route_name);
        for (std::size_t target_type = 0; target_type < kHuntTargetTypeCount; ++target_type) {
            summary_csv << "," << totals[target_type]
                        << "," << nonzero_months[target_type];
        }
        summary_csv << "," << unused_slot_8_total
                    << "," << unused_slot_8_nonzero_months
                    << "\n";
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            PrintUsage();
            return 1;
        }

        const std::string mode = argv[1];
        if (mode == "--help" || mode == "-h") {
            PrintUsage();
            return 0;
        }

        if (mode == "hunt") {
            RunHuntMode(ParseHuntOptions(argc, argv));
            return 0;
        }
        if (mode == "location") {
            RunLocationMode(ParseLocationOptions(argc, argv));
            return 0;
        }
        if (mode == "event") {
            RunEventMode(ParseEventOptions(argc, argv));
            return 0;
        }
        if (mode == "trailui") {
            RunTrailUiMode(ParseTrailUiOptions(argc, argv));
            return 0;
        }
        if (mode == "shop") {
            RunShopMode(ParseShopOptions(argc, argv));
            return 0;
        }
        if (mode == "trailmap") {
            RunTrailMapMode(ParseTrailMapOptions(argc, argv));
            return 0;
        }
        if (mode == "travel") {
            RunTravelMode(ParseTravelOptions(argc, argv));
            return 0;
        }
        if (mode == "rafting") {
            RunRaftingMode(ParseRaftingOptions(argc, argv));
            return 0;
        }
        if (mode == "hunttargets") {
            RunHuntTargetMode(ParseHuntTargetOptions(argc, argv));
            return 0;
        }
        if (mode == "huntsounds") {
            RunHuntSoundMode(ParseHuntSoundOptions(argc, argv));
            return 0;
        }
        if (mode == "hunttable") {
            RunHuntTableMode(ParseHuntTableOptions(argc, argv));
            return 0;
        }
        if (mode == "strings") {
            RunStringMode(ParseStringOptions(argc, argv));
            return 0;
        }

        throw std::runtime_error("unknown mode: " + mode);
    } catch (const std::exception& ex) {
        std::cerr << "error: " << ex.what() << '\n';
        return 1;
    }
}
