#include "otwin/probe.h"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace otwin {
namespace {

constexpr std::size_t kProbePrefixBytes = 4096;

std::vector<std::uint8_t> ReadPrefix(const std::filesystem::path& path, std::uintmax_t size) {
    const auto bytes_to_read = static_cast<std::size_t>(std::min<std::uintmax_t>(size, kProbePrefixBytes));

    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        throw std::runtime_error("failed to open file");
    }

    std::vector<std::uint8_t> buffer(bytes_to_read);
    stream.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
    buffer.resize(static_cast<std::size_t>(stream.gcount()));
    return buffer;
}

bool HasBytes(const std::vector<std::uint8_t>& buffer, std::size_t offset, std::size_t count) {
    return offset <= buffer.size() && count <= (buffer.size() - offset);
}

std::uint16_t ReadU16(const std::vector<std::uint8_t>& buffer, std::size_t offset) {
    return static_cast<std::uint16_t>(buffer[offset]) |
           (static_cast<std::uint16_t>(buffer[offset + 1]) << 8U);
}

std::uint32_t ReadU32(const std::vector<std::uint8_t>& buffer, std::size_t offset) {
    return static_cast<std::uint32_t>(buffer[offset]) |
           (static_cast<std::uint32_t>(buffer[offset + 1]) << 8U) |
           (static_cast<std::uint32_t>(buffer[offset + 2]) << 16U) |
           (static_cast<std::uint32_t>(buffer[offset + 3]) << 24U);
}

std::int32_t ReadS32(const std::vector<std::uint8_t>& buffer, std::size_t offset) {
    return static_cast<std::int32_t>(ReadU32(buffer, offset));
}

bool StartsWith(const std::vector<std::uint8_t>& buffer, std::initializer_list<std::uint8_t> signature) {
    return buffer.size() >= signature.size() &&
           std::equal(signature.begin(), signature.end(), buffer.begin());
}

bool HasSignatureAt(const std::vector<std::uint8_t>& buffer,
                    std::size_t offset,
                    std::initializer_list<std::uint8_t> signature) {
    return HasBytes(buffer, offset, signature.size()) &&
           std::equal(signature.begin(), signature.end(), buffer.begin() + static_cast<std::ptrdiff_t>(offset));
}

BmpInfo ParseBmpInfo(const std::vector<std::uint8_t>& buffer) {
    BmpInfo info{};
    info.width = ReadS32(buffer, 18);
    info.height = ReadS32(buffer, 22);
    info.bits_per_pixel = ReadU16(buffer, 28);
    info.palette_entries = ReadU32(buffer, 46);
    if (info.palette_entries == 0 && info.bits_per_pixel <= 8) {
        info.palette_entries = static_cast<std::uint32_t>(1U) << info.bits_per_pixel;
    }
    return info;
}

WaveInfo ParseWaveInfo(const std::vector<std::uint8_t>& buffer) {
    WaveInfo info{};
    info.channels = ReadU16(buffer, 22);
    info.sample_rate = ReadU32(buffer, 24);
    info.bits_per_sample = ReadU16(buffer, 34);
    return info;
}

ExecutableInfo ParseExecutableInfo(const std::vector<std::uint8_t>& buffer, FileFormatKind& kind) {
    ExecutableInfo info{};
    if (!HasBytes(buffer, 0x3c, 4)) {
        info.header_kind = "MZ";
        return info;
    }

    info.new_header_offset = ReadU32(buffer, 0x3c);
    if (!HasBytes(buffer, info.new_header_offset, 4)) {
        info.header_kind = "MZ";
        return info;
    }

    const auto header_offset = static_cast<std::size_t>(info.new_header_offset);
    if (HasSignatureAt(buffer, header_offset, {'P', 'E', 0x00, 0x00})) {
        kind = FileFormatKind::kPeExecutable;
        info.header_kind = "PE";
        return info;
    }

    if (buffer[header_offset] == 'N' && buffer[header_offset + 1] == 'E') {
        kind = FileFormatKind::kNeExecutable;
        info.header_kind = "NE";
        return info;
    }

    info.header_kind = "MZ";
    return info;
}

std::int32_t AbsoluteHeight(std::int32_t height) {
    return height < 0 ? -height : height;
}

}  // namespace

FileProbeResult ProbeFile(const std::filesystem::path& path) {
    FileProbeResult result{};
    result.path = path;

    std::error_code error;
    result.size = std::filesystem::file_size(path, error);
    if (error) {
        throw std::runtime_error("failed to read file size");
    }

    if (result.size == 0) {
        result.kind = FileFormatKind::kEmpty;
        return result;
    }

    const auto buffer = ReadPrefix(path, result.size);

    if (HasBytes(buffer, 0, 54) && StartsWith(buffer, {'B', 'M'})) {
        result.kind = FileFormatKind::kBmp;
        result.bmp = ParseBmpInfo(buffer);
        return result;
    }

    if (HasBytes(buffer, 0, 36) &&
        buffer[0] == 'R' && buffer[1] == 'I' && buffer[2] == 'F' && buffer[3] == 'F' &&
        buffer[8] == 'W' && buffer[9] == 'A' && buffer[10] == 'V' && buffer[11] == 'E') {
        result.kind = FileFormatKind::kWave;
        if (HasBytes(buffer, 12, 24) &&
            buffer[12] == 'f' && buffer[13] == 'm' && buffer[14] == 't' && buffer[15] == ' ') {
            result.wave = ParseWaveInfo(buffer);
        }
        return result;
    }

    if (HasBytes(buffer, 0, 4) && StartsWith(buffer, {'M', 'T', 'h', 'd'})) {
        result.kind = FileFormatKind::kMidi;
        return result;
    }

    if (HasBytes(buffer, 0, 4) && buffer[0] == 0x00 && buffer[1] == 0x00 &&
        buffer[2] == 0x01 && buffer[3] == 0x00) {
        result.kind = FileFormatKind::kIcon;
        return result;
    }

    if (HasBytes(buffer, 0, 2) && StartsWith(buffer, {'M', 'Z'})) {
        result.kind = FileFormatKind::kDosExecutable;
        result.executable = ParseExecutableInfo(buffer, result.kind);
        return result;
    }

    result.kind = FileFormatKind::kUnknown;
    return result;
}

std::vector<FileProbeResult> ProbeDirectory(const std::filesystem::path& path, bool recursive) {
    std::vector<FileProbeResult> results;

    const auto collect_file = [&results](const std::filesystem::path& file_path) {
        try {
            results.push_back(ProbeFile(file_path));
        } catch (const std::exception& exception) {
            FileProbeResult failed{};
            failed.path = file_path;
            failed.kind = FileFormatKind::kUnknown;
            failed.detail = std::string("probe error: ") + exception.what();
            results.push_back(std::move(failed));
        }
    };

    std::error_code error;
    if (recursive) {
        for (std::filesystem::recursive_directory_iterator it(path, error), end; it != end; it.increment(error)) {
            if (error) {
                throw std::runtime_error("failed while walking directory");
            }

            std::error_code entry_error;
            if (it->is_regular_file(entry_error)) {
                collect_file(it->path());
            }
        }
    } else {
        for (std::filesystem::directory_iterator it(path, error), end; it != end; it.increment(error)) {
            if (error) {
                throw std::runtime_error("failed while walking directory");
            }

            std::error_code entry_error;
            if (it->is_regular_file(entry_error)) {
                collect_file(it->path());
            }
        }
    }

    std::sort(results.begin(), results.end(), [](const FileProbeResult& left, const FileProbeResult& right) {
        return left.path.generic_string() < right.path.generic_string();
    });

    return results;
}

std::string DescribeResult(const FileProbeResult& result) {
    if (!result.detail.empty()) {
        return result.detail;
    }

    std::ostringstream stream;
    switch (result.kind) {
        case FileFormatKind::kEmpty:
            return "empty file";
        case FileFormatKind::kUnknown:
            return "unknown format";
        case FileFormatKind::kBmp:
            if (result.bmp.has_value()) {
                const auto& info = result.bmp.value();
                stream << "BMP " << info.width << "x" << AbsoluteHeight(info.height)
                       << ", " << info.bits_per_pixel << "bpp";
                if (info.palette_entries > 0) {
                    stream << ", palette " << info.palette_entries;
                }
                return stream.str();
            }
            return "BMP";
        case FileFormatKind::kWave:
            if (result.wave.has_value()) {
                const auto& info = result.wave.value();
                stream << "WAVE " << info.channels << "ch, " << info.sample_rate
                       << " Hz, " << info.bits_per_sample << "-bit";
                return stream.str();
            }
            return "WAVE";
        case FileFormatKind::kMidi:
            return "Standard MIDI";
        case FileFormatKind::kIcon:
            return "Windows icon";
        case FileFormatKind::kDosExecutable:
            if (result.executable.has_value()) {
                stream << "MZ executable";
                if (result.executable->new_header_offset != 0 &&
                    result.executable->header_kind != "MZ") {
                    stream << ", next header " << result.executable->header_kind
                           << " @ 0x" << std::hex << result.executable->new_header_offset;
                }
                return stream.str();
            }
            return "MZ executable";
        case FileFormatKind::kNeExecutable:
        case FileFormatKind::kPeExecutable:
            if (result.executable.has_value()) {
                stream << result.executable->header_kind << " executable"
                       << " @ 0x" << std::hex << result.executable->new_header_offset;
                return stream.str();
            }
            return result.kind == FileFormatKind::kNeExecutable ? "NE executable" : "PE executable";
    }

    return "unknown format";
}

std::string_view ToString(FileFormatKind kind) noexcept {
    switch (kind) {
        case FileFormatKind::kEmpty:
            return "empty";
        case FileFormatKind::kUnknown:
            return "unknown";
        case FileFormatKind::kBmp:
            return "bmp";
        case FileFormatKind::kWave:
            return "wave";
        case FileFormatKind::kMidi:
            return "midi";
        case FileFormatKind::kIcon:
            return "icon";
        case FileFormatKind::kDosExecutable:
            return "mz";
        case FileFormatKind::kNeExecutable:
            return "ne";
        case FileFormatKind::kPeExecutable:
            return "pe";
    }

    return "unknown";
}

}  // namespace otwin
