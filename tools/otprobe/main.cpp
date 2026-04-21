#include "otwin/probe.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void PrintUsage() {
    std::cout
        << "otprobe - inspect Oregon Trail binaries and asset files\n\n"
        << "Usage:\n"
        << "  otprobe <path> [--shallow] [--summary-only]\n\n"
        << "Options:\n"
        << "  --shallow       Do not recurse into subdirectories\n"
        << "  --summary-only  Print only grouped counts for directories\n"
        << "  --help          Show this help text\n";
}

std::string DisplayPath(const std::filesystem::path& path, const std::filesystem::path& root) {
    if (root.empty()) {
        return path.generic_string();
    }

    std::error_code error;
    const auto relative = std::filesystem::relative(path, root, error);
    if (error) {
        return path.generic_string();
    }

    return relative.generic_string();
}

void PrintResult(const otwin::FileProbeResult& result, const std::filesystem::path& root) {
    std::cout << std::left << std::setw(8) << otwin::ToString(result.kind)
              << " " << DisplayPath(result.path, root)
              << " :: " << otwin::DescribeResult(result) << '\n';
}

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            PrintUsage();
            return 1;
        }

        std::filesystem::path input_path;
        bool recursive = true;
        bool summary_only = false;

        for (int index = 1; index < argc; ++index) {
            const std::string argument = argv[index];
            if (argument == "--help" || argument == "-h") {
                PrintUsage();
                return 0;
            }

            if (argument == "--shallow") {
                recursive = false;
                continue;
            }

            if (argument == "--summary-only") {
                summary_only = true;
                continue;
            }

            if (!input_path.empty()) {
                throw std::runtime_error("only one input path may be provided");
            }

            input_path = argument;
        }

        if (input_path.empty()) {
            throw std::runtime_error("missing input path");
        }

        std::error_code error;
        if (!std::filesystem::exists(input_path, error) || error) {
            throw std::runtime_error("input path does not exist");
        }

        if (std::filesystem::is_directory(input_path, error) && !error) {
            const auto results = otwin::ProbeDirectory(input_path, recursive);
            if (!summary_only) {
                for (const auto& result : results) {
                    PrintResult(result, input_path);
                }
            }

            std::map<otwin::FileFormatKind, std::size_t> counts;
            for (const auto& result : results) {
                ++counts[result.kind];
            }

            std::cout << '\n'
                      << "Summary for " << input_path.generic_string() << ":\n";
            for (const auto& [kind, count] : counts) {
                std::cout << "  " << std::setw(8) << std::left << otwin::ToString(kind)
                          << " " << count << '\n';
            }

            return 0;
        }

        const auto result = otwin::ProbeFile(input_path);
        PrintResult(result, {});
        return 0;
    } catch (const std::exception& exception) {
        std::cerr << "otprobe: " << exception.what() << '\n';
        return 1;
    }
}
