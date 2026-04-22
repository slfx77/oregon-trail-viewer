// Reconstructed OTWIN32 CRT allocation wrappers.
//
// Evidence:
// - tools/ghidra/otwin32/output/small_functions_le20_text.csv
//
// Status:
// - Source notes only. The byte-matched candidate lives in
//   src/otwin/reconstructed/matched/semantic_small_functions.cpp.

namespace otwin::reconstructed::app {

constexpr int kInvokeNewHandlerOnFailure = 1;

using AllocateBlockFn = void* (*)(unsigned int size, int new_mode);

// 00430a40
//
// CRT operator-new allocation wrapper used by most dynamic allocations in the
// executable. It forwards the requested byte count to the shared allocator with
// the retry/new-handler flag enabled.
void* OtAllocateNewBlock(unsigned int size, AllocateBlockFn allocate_block)
{
    return allocate_block(size, kInvokeNewHandlerOnFailure);
}

} // namespace otwin::reconstructed::app
