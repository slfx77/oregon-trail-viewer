#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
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
constexpr std::uint16_t kRtDialog = 5;
constexpr std::uint32_t kDsSetFont = 0x00000040u;

struct Options {
    std::filesystem::path executable_path;
    std::vector<std::uint16_t> dialog_ids;
};

struct ResourceField {
    enum class Kind {
        kNone,
        kOrdinal,
        kString,
    };

    Kind kind = Kind::kNone;
    std::uint16_t ordinal = 0;
    std::u16string text;
};

struct FontInfo {
    bool present = false;
    std::uint16_t point_size = 0;
    std::uint16_t weight = 0;
    std::uint8_t italic = 0;
    std::uint8_t charset = 0;
    std::u16string typeface;
};

struct ControlInfo {
    std::uint32_t style = 0;
    std::uint32_t ex_style = 0;
    std::int16_t x = 0;
    std::int16_t y = 0;
    std::int16_t cx = 0;
    std::int16_t cy = 0;
    std::uint32_t id = 0;
    ResourceField class_name;
    ResourceField title;
    std::uint16_t extra_bytes = 0;
};

struct DialogInfo {
    bool is_extended = false;
    std::uint16_t item_count = 0;
    std::uint32_t style = 0;
    std::uint32_t ex_style = 0;
    std::int16_t x = 0;
    std::int16_t y = 0;
    std::int16_t cx = 0;
    std::int16_t cy = 0;
    ResourceField menu;
    ResourceField window_class;
    ResourceField title;
    FontInfo font;
    std::vector<ControlInfo> controls;
};

std::wstring ToWide(const std::filesystem::path& path) {
    return path.wstring();
}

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

void PrintUsage() {
    std::cout
        << "otdialogdump - dump Win32 RT_DIALOG resources\n\n"
        << "Usage:\n"
        << "  otdialogdump <exe> <dialog-id> [dialog-id ...]\n\n"
        << "Examples:\n"
        << "  otdialogdump Oregon32.exe 0xea 0xeb 0xec 0xed\n";
}

Options ParseOptions(int argc, char** argv) {
    if (argc < 3) {
        throw std::runtime_error("expected an executable path and at least one dialog id");
    }

    Options options;
    options.executable_path = argv[1];
    for (int index = 2; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--help" || argument == "-h") {
            PrintUsage();
            std::exit(0);
        }
        options.dialog_ids.push_back(ParseResourceId(argument));
    }

    return options;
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

class Reader {
public:
    explicit Reader(const std::vector<std::uint8_t>& data) : data_(data) {}

    std::size_t offset() const {
        return offset_;
    }

    std::size_t remaining() const {
        return data_.size() - offset_;
    }

    std::uint8_t ReadU8() {
        Require(1);
        return data_[offset_++];
    }

    std::uint16_t ReadU16() {
        Require(2);
        const auto value = static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(data_[offset_]) |
            (static_cast<std::uint16_t>(data_[offset_ + 1]) << 8));
        offset_ += 2;
        return value;
    }

    std::int16_t ReadI16() {
        return static_cast<std::int16_t>(ReadU16());
    }

    std::uint32_t ReadU32() {
        Require(4);
        const auto value =
            static_cast<std::uint32_t>(data_[offset_]) |
            (static_cast<std::uint32_t>(data_[offset_ + 1]) << 8) |
            (static_cast<std::uint32_t>(data_[offset_ + 2]) << 16) |
            (static_cast<std::uint32_t>(data_[offset_ + 3]) << 24);
        offset_ += 4;
        return value;
    }

    std::uint16_t PeekU16(std::size_t absolute_offset) const {
        if (absolute_offset + 2 > data_.size()) {
            throw std::runtime_error("resource is truncated");
        }
        return static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(data_[absolute_offset]) |
            (static_cast<std::uint16_t>(data_[absolute_offset + 1]) << 8));
    }

    void Align4() {
        offset_ = (offset_ + 3u) & ~std::size_t{3u};
        if (offset_ > data_.size()) {
            throw std::runtime_error("alignment walked past end of resource");
        }
    }

    ResourceField ReadField() {
        const std::uint16_t marker = ReadU16();
        if (marker == 0x0000) {
            return {};
        }
        if (marker == 0xffff) {
            ResourceField field;
            field.kind = ResourceField::Kind::kOrdinal;
            field.ordinal = ReadU16();
            return field;
        }

        ResourceField field;
        field.kind = ResourceField::Kind::kString;
        field.text.push_back(static_cast<char16_t>(marker));
        while (true) {
            const auto value = ReadU16();
            if (value == 0) {
                break;
            }
            field.text.push_back(static_cast<char16_t>(value));
        }
        return field;
    }

    std::u16string ReadString() {
        std::u16string text;
        while (true) {
            const auto value = ReadU16();
            if (value == 0) {
                break;
            }
            text.push_back(static_cast<char16_t>(value));
        }
        return text;
    }

    void Skip(std::size_t count) {
        Require(count);
        offset_ += count;
    }

private:
    void Require(std::size_t count) const {
        if (offset_ + count > data_.size()) {
            throw std::runtime_error("resource is truncated");
        }
    }

    const std::vector<std::uint8_t>& data_;
    std::size_t offset_ = 0;
};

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

std::string FormatHex(std::uint32_t value, unsigned width) {
    std::ostringstream stream;
    stream << "0x" << std::hex << std::setw(static_cast<int>(width)) << std::setfill('0') << value;
    return stream.str();
}

std::string DescribeSystemClassOrdinal(std::uint16_t ordinal) {
    switch (ordinal) {
    case 0x0080:
        return "Button";
    case 0x0081:
        return "Edit";
    case 0x0082:
        return "Static";
    case 0x0083:
        return "ListBox";
    case 0x0084:
        return "ScrollBar";
    case 0x0085:
        return "ComboBox";
    default:
        return "";
    }
}

std::string DescribeField(const ResourceField& field, bool treat_ordinals_as_classes = false) {
    switch (field.kind) {
    case ResourceField::Kind::kNone:
        return "<none>";
    case ResourceField::Kind::kOrdinal: {
        std::ostringstream stream;
        stream << FormatHex(field.ordinal, 4);
        if (treat_ordinals_as_classes) {
            const std::string class_name = DescribeSystemClassOrdinal(field.ordinal);
            if (!class_name.empty()) {
                stream << " (" << class_name << ")";
            }
        }
        return stream.str();
    }
    case ResourceField::Kind::kString:
        return '"' + ToUtf8Lossy(field.text) + '"';
    }
    return "<unknown>";
}

std::string DescribeControlId(std::uint32_t id) {
    switch (id) {
    case 0x1168:
        return "Ford";
    case 0x1169:
        return "Float";
    case 0x116a:
        return "Ferry";
    case 0x116b:
        return "Guide";
    case 0x116c:
        return "Wait";
    case 0x0131:
        return "Help";
    case 0x012d:
        return "Cancel";
    case 0x1162:
        return "RiverStatusText";
    default:
        return "";
    }
}

DialogInfo ParseDialogTemplate(const std::vector<std::uint8_t>& bytes) {
    Reader reader(bytes);
    DialogInfo dialog;

    const bool is_extended = bytes.size() >= 4 &&
        reader.PeekU16(0) == 0x0001 &&
        reader.PeekU16(2) == 0xffff;
    dialog.is_extended = is_extended;

    if (is_extended) {
        reader.ReadU16();   // dlgVer
        reader.ReadU16();   // signature
        reader.ReadU32();   // helpID
        dialog.ex_style = reader.ReadU32();
        dialog.style = reader.ReadU32();
        dialog.item_count = reader.ReadU16();
        dialog.x = reader.ReadI16();
        dialog.y = reader.ReadI16();
        dialog.cx = reader.ReadI16();
        dialog.cy = reader.ReadI16();
        dialog.menu = reader.ReadField();
        dialog.window_class = reader.ReadField();
        dialog.title = reader.ReadField();
        if ((dialog.style & kDsSetFont) != 0) {
            dialog.font.present = true;
            dialog.font.point_size = reader.ReadU16();
            dialog.font.weight = reader.ReadU16();
            dialog.font.italic = reader.ReadU8();
            dialog.font.charset = reader.ReadU8();
            dialog.font.typeface = reader.ReadString();
        }

        for (std::uint16_t index = 0; index < dialog.item_count; ++index) {
            reader.Align4();
            ControlInfo control;
            reader.ReadU32();  // helpID
            control.ex_style = reader.ReadU32();
            control.style = reader.ReadU32();
            control.x = reader.ReadI16();
            control.y = reader.ReadI16();
            control.cx = reader.ReadI16();
            control.cy = reader.ReadI16();
            control.id = reader.ReadU32();
            control.class_name = reader.ReadField();
            control.title = reader.ReadField();
            control.extra_bytes = reader.ReadU16();
            reader.Skip(control.extra_bytes);
            dialog.controls.push_back(control);
        }
        return dialog;
    }

    dialog.style = reader.ReadU32();
    dialog.ex_style = reader.ReadU32();
    dialog.item_count = reader.ReadU16();
    dialog.x = reader.ReadI16();
    dialog.y = reader.ReadI16();
    dialog.cx = reader.ReadI16();
    dialog.cy = reader.ReadI16();
    dialog.menu = reader.ReadField();
    dialog.window_class = reader.ReadField();
    dialog.title = reader.ReadField();
    if ((dialog.style & kDsSetFont) != 0) {
        dialog.font.present = true;
        dialog.font.point_size = reader.ReadU16();
        dialog.font.typeface = reader.ReadString();
    }

    for (std::uint16_t index = 0; index < dialog.item_count; ++index) {
        reader.Align4();
        ControlInfo control;
        control.style = reader.ReadU32();
        control.ex_style = reader.ReadU32();
        control.x = reader.ReadI16();
        control.y = reader.ReadI16();
        control.cx = reader.ReadI16();
        control.cy = reader.ReadI16();
        control.id = reader.ReadU16();
        control.class_name = reader.ReadField();
        control.title = reader.ReadField();
        control.extra_bytes = reader.ReadU16();
        reader.Skip(control.extra_bytes);
        dialog.controls.push_back(control);
    }

    return dialog;
}

void PrintDialogSummary(std::uint16_t dialog_id, const DialogInfo& dialog) {
    std::cout << "Dialog " << FormatHex(dialog_id, 4) << '\n';
    std::cout << "  template: " << (dialog.is_extended ? "extended" : "standard") << '\n';
    std::cout << "  title: " << DescribeField(dialog.title) << '\n';
    std::cout << "  class: " << DescribeField(dialog.window_class, true) << '\n';
    std::cout << "  menu: " << DescribeField(dialog.menu) << '\n';
    std::cout << "  rect: (" << dialog.x << ", " << dialog.y << ") "
              << dialog.cx << "x" << dialog.cy << '\n';
    std::cout << "  style: " << FormatHex(dialog.style, 8)
              << " ex_style: " << FormatHex(dialog.ex_style, 8) << '\n';
    if (dialog.font.present) {
        std::cout << "  font: " << dialog.font.point_size << "pt "
                  << DescribeField(ResourceField{
                         .kind = ResourceField::Kind::kString,
                         .text = dialog.font.typeface})
                  << '\n';
    }
    std::cout << "  controls: " << dialog.controls.size() << '\n';

    std::cout << "  action controls:\n";
    bool printed_action = false;
    for (const auto& control : dialog.controls) {
        const std::string action_name = DescribeControlId(control.id);
        if (action_name.empty()) {
            continue;
        }
        printed_action = true;
        std::cout << "    - " << action_name
                  << " id=" << FormatHex(control.id, 4)
                  << " class=" << DescribeField(control.class_name, true)
                  << " title=" << DescribeField(control.title)
                  << '\n';
    }
    if (!printed_action) {
        std::cout << "    (none)\n";
    }

    std::cout << "  all controls:\n";
    for (const auto& control : dialog.controls) {
        std::cout << "    - id=" << FormatHex(control.id, 4);
        const std::string action_name = DescribeControlId(control.id);
        if (!action_name.empty()) {
            std::cout << " (" << action_name << ")";
        }
        std::cout << " class=" << DescribeField(control.class_name, true)
                  << " title=" << DescribeField(control.title)
                  << " rect=(" << control.x << ", " << control.y << ") "
                  << control.cx << "x" << control.cy
                  << " style=" << FormatHex(control.style, 8)
                  << '\n';
    }
    std::cout << '\n';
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
            for (const auto dialog_id : options.dialog_ids) {
                const auto bytes = LoadResourceBytes(module, kRtDialog, dialog_id);
                const DialogInfo dialog = ParseDialogTemplate(bytes);
                PrintDialogSummary(dialog_id, dialog);
            }
        } catch (...) {
            FreeLibrary(module);
            throw;
        }

        FreeLibrary(module);
        return 0;
    } catch (const std::exception& exception) {
        std::cerr << "otdialogdump: " << exception.what() << '\n';
        PrintUsage();
        return 1;
    }
}
