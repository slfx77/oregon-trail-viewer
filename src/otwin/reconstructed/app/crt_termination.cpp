// Reconstructed OTWIN32 CRT termination wrappers.
//
// Evidence:
// - tools/ghidra/otwin32/output/small_functions_le20_text.csv
//
// Status:
// - Source notes only. Byte-matched candidates live in
//   src/otwin/reconstructed/matched/semantic_small_functions.cpp.

namespace otwin::reconstructed::app {

constexpr int kDoNotReturnToCaller = 0;
constexpr int kNormalExit = 0;
constexpr int kQuickExit = 1;

using DoExitFn = void (*)(int exit_code, int quick_exit, int return_to_caller);

// 00430eb0
//
// CRT normal-exit wrapper. It forwards the process exit code to the shared CRT
// termination routine with quick-exit disabled.
void OtCrtExit(int exit_code, DoExitFn do_exit)
{
    do_exit(exit_code, kNormalExit, kDoNotReturnToCaller);
}

// 00430ed0
//
// CRT quick-exit wrapper. Same termination backend as OtCrtExit, but with the
// quick-exit flag enabled.
void OtCrtQuickExit(int exit_code, DoExitFn do_exit)
{
    do_exit(exit_code, kQuickExit, kDoNotReturnToCaller);
}

} // namespace otwin::reconstructed::app
