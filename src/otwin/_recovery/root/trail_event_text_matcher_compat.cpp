// Exhaustive matcher-only compatibility storage for legacy recovery objects.
//
// Product code addresses the canonical primary/secondary buffers as fields of
// g_trailEventRuntimeState.  Several older exact/recovery candidates predate
// that canonical layout and still carry extern array relocations for these two
// historical names.  Keep their link-only storage outside the Product source
// closure; runnable Product code must continue to use the canonical runtime.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This matcher compatibility source must be compiled with 32-bit MSVC."
#endif

extern "C" const char g_trailEventPromptText[0x190] = {0};
extern "C" const char g_trailEventFollowupText[0x190] = {0};
