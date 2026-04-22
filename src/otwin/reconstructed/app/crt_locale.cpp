// Reconstructed OTWIN32 CRT locale/character-class wrappers.
//
// Evidence:
// - tools/ghidra/otwin32/output/small_functions_le20_text.csv
//
// Status:
// - Source notes only. Byte-matched candidates live in
//   src/otwin/reconstructed/matched/semantic_small_functions.cpp.

namespace otwin::reconstructed::app {

constexpr int kDefaultLocale = 0;
constexpr int kMbbLeadByteTypeMask = 4;

using CheckCharacterTypeFn = int (*)(int character, int locale, int character_type);

// 004337c0
//
// CRT multibyte lead-byte predicate. The original wrapper forwards the input
// character with locale 0 and character-type mask 4.
int OtCrtIsMbbLead(int character, CheckCharacterTypeFn check_character_type)
{
    return check_character_type(character, kDefaultLocale, kMbbLeadByteTypeMask);
}

} // namespace otwin::reconstructed::app
