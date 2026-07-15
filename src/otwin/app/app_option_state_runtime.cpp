// Canonical product storage for application option-dialog timing state.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

// Original storage at 0x004390E4 is zero-initialized and is updated by the
// application-options dialog before hunt timing code consumes it.
extern "C" int DAT_004390e4 = 0;
