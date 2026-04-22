// Reconstructed OTWIN32 import thunks.
//
// Evidence:
// - tools/ghidra/otwin32/output/small_functions_le20_text.csv
//
// Status:
// - Source notes only. Byte-matched candidates live in
//   src/otwin/reconstructed/matched/semantic_small_functions.cpp.

namespace otwin::reconstructed::app {

using OpenFileNameDialogFn = int (*)(void* open_file_name);
using RuntimeUnwindFn = void (*)(
    void* frame,
    void* target_ip,
    void* exception_record,
    void* return_value);

// 00430550
//
// Import thunk for COMDLG32 GetOpenFileNameA. The original function is a single
// indirect jump through the import address table.
int OtImportGetOpenFileNameA(void* open_file_name, OpenFileNameDialogFn get_open_file_name)
{
    return get_open_file_name(open_file_name);
}

// 00430556
//
// Import thunk for COMDLG32 GetSaveFileNameA. This shares the same six-byte
// import-jump shape as the open-file dialog thunk.
int OtImportGetSaveFileNameA(void* open_file_name, OpenFileNameDialogFn get_save_file_name)
{
    return get_save_file_name(open_file_name);
}

// 00436a38
//
// Import thunk for KERNEL32 RtlUnwind used by compiler/runtime exception
// support. The thunk itself does not contain application logic.
void OtImportRtlUnwind(
    void* frame,
    void* target_ip,
    void* exception_record,
    void* return_value,
    RuntimeUnwindFn rtl_unwind)
{
    rtl_unwind(frame, target_ip, exception_record, return_value);
}

} // namespace otwin::reconstructed::app
