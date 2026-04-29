#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace otwin {

enum class FileFormatKind {
    kEmpty,
    kUnknown,
    kBmp,
    kWave,
    kMidi,
    kIcon,
    kDosExecutable,
    kNeExecutable,
    kPeExecutable,
};

struct BmpInfo {
    std::int32_t width = 0;
    std::int32_t height = 0;
    std::uint16_t bits_per_pixel = 0;
    std::uint32_t palette_entries = 0;
};

struct WaveInfo {
    std::uint16_t channels = 0;
    std::uint32_t sample_rate = 0;
    std::uint16_t bits_per_sample = 0;
};

struct ExecutableInfo {
    std::uint32_t new_header_offset = 0;
    std::string header_kind;
};

struct FileProbeResult {
    std::filesystem::path path;
    std::uintmax_t size = 0;
    FileFormatKind kind = FileFormatKind::kUnknown;
    std::optional<BmpInfo> bmp;
    std::optional<WaveInfo> wave;
    std::optional<ExecutableInfo> executable;
    std::string detail;
};

FileProbeResult ProbeFile(const std::filesystem::path& path);
std::vector<FileProbeResult> ProbeDirectory(const std::filesystem::path& path, bool recursive);
std::string DescribeResult(const FileProbeResult& result);
std::string_view ToString(FileFormatKind kind) noexcept;

}  // namespace otwin
