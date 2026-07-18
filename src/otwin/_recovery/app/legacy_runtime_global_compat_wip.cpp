// Recovery-graph compatibility storage for superseded global names.
//
// Product code binds directly to the canonical startup/audio owners.  Older
// focused recovery probes still name these historical shadows, so the
// exhaustive candidate DLL keeps them in the recovery tree only.  They are
// intentionally absent from the strict Product source graph.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This recovery source must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance = 0;
extern "C" int g_waveAudioAvailable = 0;
extern "C" int g_waveAudioEnabled = 0;
extern "C" int g_midiAudioEnabled = 0;
extern "C" int g_midiPlaybackActive = 0;
