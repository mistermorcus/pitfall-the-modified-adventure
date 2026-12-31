#define WIN32_LEAN_AND_MEAN
#include <windows.h>

/* The retail executable imports WINMM at process startup but loads WAIL32
   later.  This small proxy therefore provides the early, byte-identical-EXE
   bootstrap.  Every multimedia call is forwarded to the real system DLL. */

/* x86 stdcall stack sizes come from the i686 WinMM import library.
   A missing optional export must neither abort startup nor jump to NULL.
   Return the API family's failure value and pop exactly its arguments. */
#define FORWARDED_FUNCTIONS(X) \
    X(CloseDriver, 12, 0) \
    X(DefDriverProc, 20, 0) \
    X(DriverCallback, 28, 0) \
    X(DrvGetModuleHandle, 4, 0) \
    X(GetDriverModuleHandle, 4, 0) \
    X(NotifyCallbackData, 20, 0) \
    X(OpenDriver, 12, 0) \
    X(PlaySound, 12, 0) \
    X(PlaySoundA, 12, 0) \
    X(PlaySoundW, 12, 0) \
    X(SendDriverMessage, 16, 0) \
    X(WOW32DriverCallback, 28, 0) \
    X(WOW32ResolveMultiMediaHandle, 24, 0) \
    X(WOWAppExit, 4, 0) \
    X(aux32Message, 20, 8) \
    X(auxGetDevCapsA, 12, 8) \
    X(auxGetDevCapsW, 12, 8) \
    X(auxGetNumDevs, 0, 0) \
    X(auxGetVolume, 8, 8) \
    X(auxOutMessage, 16, 8) \
    X(auxSetVolume, 8, 8) \
    X(joy32Message, 20, 8) \
    X(joyConfigChanged, 4, 8) \
    X(joyGetDevCapsA, 12, 8) \
    X(joyGetDevCapsW, 12, 8) \
    X(joyGetNumDevs, 0, 0) \
    X(joyGetPos, 8, 8) \
    X(joyGetPosEx, 8, 8) \
    X(joyGetThreshold, 8, 8) \
    X(joyReleaseCapture, 4, 8) \
    X(joySetCapture, 16, 8) \
    X(joySetThreshold, 8, 8) \
    X(mci32Message, 20, 0) \
    X(mciDriverNotify, 12, 0) \
    X(mciDriverYield, 4, 0) \
    X(mciExecute, 4, 0) \
    X(mciFreeCommandResource, 4, 0) \
    X(mciGetCreatorTask, 4, 0) \
    X(mciGetDeviceIDA, 4, 0) \
    X(mciGetDeviceIDFromElementIDA, 8, 0) \
    X(mciGetDeviceIDFromElementIDW, 8, 0) \
    X(mciGetDeviceIDW, 4, 0) \
    X(mciGetDriverData, 4, 0) \
    X(mciGetErrorStringA, 12, 0) \
    X(mciGetErrorStringW, 12, 0) \
    X(mciGetYieldProc, 8, 0) \
    X(mciLoadCommandResource, 12, 0) \
    X(mciSendCommandA, 16, 274) \
    X(mciSendCommandW, 16, 274) \
    X(mciSendStringA, 16, 274) \
    X(mciSendStringW, 16, 274) \
    X(mciSetDriverData, 8, 0) \
    X(mciSetYieldProc, 12, 0) \
    X(mid32Message, 20, 0) \
    X(midiConnect, 12, 8) \
    X(midiDisconnect, 12, 8) \
    X(midiInAddBuffer, 12, 8) \
    X(midiInClose, 4, 8) \
    X(midiInGetDevCapsA, 12, 8) \
    X(midiInGetDevCapsW, 12, 8) \
    X(midiInGetErrorTextA, 12, 8) \
    X(midiInGetErrorTextW, 12, 8) \
    X(midiInGetID, 8, 8) \
    X(midiInGetNumDevs, 0, 0) \
    X(midiInMessage, 16, 8) \
    X(midiInOpen, 20, 8) \
    X(midiInPrepareHeader, 12, 8) \
    X(midiInReset, 4, 8) \
    X(midiInStart, 4, 8) \
    X(midiInStop, 4, 8) \
    X(midiInUnprepareHeader, 12, 8) \
    X(midiOutCacheDrumPatches, 16, 8) \
    X(midiOutCachePatches, 16, 8) \
    X(midiOutClose, 4, 8) \
    X(midiOutGetDevCapsA, 12, 8) \
    X(midiOutGetDevCapsW, 12, 8) \
    X(midiOutGetErrorTextA, 12, 8) \
    X(midiOutGetErrorTextW, 12, 8) \
    X(midiOutGetID, 8, 8) \
    X(midiOutGetNumDevs, 0, 0) \
    X(midiOutGetVolume, 8, 8) \
    X(midiOutLongMsg, 12, 8) \
    X(midiOutMessage, 16, 8) \
    X(midiOutOpen, 20, 8) \
    X(midiOutPrepareHeader, 12, 8) \
    X(midiOutReset, 4, 8) \
    X(midiOutSetVolume, 8, 8) \
    X(midiOutShortMsg, 8, 8) \
    X(midiOutUnprepareHeader, 12, 8) \
    X(midiStreamClose, 4, 8) \
    X(midiStreamOpen, 24, 8) \
    X(midiStreamOut, 12, 8) \
    X(midiStreamPause, 4, 8) \
    X(midiStreamPosition, 12, 8) \
    X(midiStreamProperty, 12, 8) \
    X(midiStreamRestart, 4, 8) \
    X(midiStreamStop, 4, 8) \
    X(mixerClose, 4, 8) \
    X(mixerGetControlDetailsA, 12, 8) \
    X(mixerGetControlDetailsW, 12, 8) \
    X(mixerGetDevCapsA, 12, 8) \
    X(mixerGetDevCapsW, 12, 8) \
    X(mixerGetID, 12, 8) \
    X(mixerGetLineControlsA, 12, 8) \
    X(mixerGetLineControlsW, 12, 8) \
    X(mixerGetLineInfoA, 12, 8) \
    X(mixerGetLineInfoW, 12, 8) \
    X(mixerGetNumDevs, 0, 0) \
    X(mixerMessage, 16, 8) \
    X(mixerOpen, 20, 8) \
    X(mixerSetControlDetails, 12, 8) \
    X(mmDrvInstall, 12, 0) \
    X(mmGetCurrentTask, 0, 0) \
    X(mmTaskBlock, 4, 0) \
    X(mmTaskCreate, 12, 2) \
    X(mmTaskSignal, 4, 0) \
    X(mmTaskYield, 0, 0) \
    X(mmioAdvance, 12, 257) \
    X(mmioAscend, 12, 257) \
    X(mmioClose, 8, 257) \
    X(mmioCreateChunk, 12, 257) \
    X(mmioDescend, 16, 257) \
    X(mmioFlush, 8, 257) \
    X(mmioGetInfo, 12, 257) \
    X(mmioInstallIOProcA, 12, 0) \
    X(mmioInstallIOProcW, 12, 0) \
    X(mmioOpenA, 12, 0) \
    X(mmioOpenW, 12, 0) \
    X(mmioRead, 12, -1) \
    X(mmioRenameA, 16, 257) \
    X(mmioRenameW, 16, 257) \
    X(mmioSeek, 12, -1) \
    X(mmioSendMessage, 16, 0) \
    X(mmioSetBuffer, 16, 257) \
    X(mmioSetInfo, 12, 257) \
    X(mmioStringToFOURCCA, 8, 0) \
    X(mmioStringToFOURCCW, 8, 0) \
    X(mmioWrite, 12, -1) \
    X(mmsystemGetVersion, 0, 0) \
    X(mod32Message, 20, 0) \
    X(mxd32Message, 20, 0) \
    X(sndPlaySoundA, 8, 0) \
    X(sndPlaySoundW, 8, 0) \
    X(tid32Message, 20, 0) \
    X(timeBeginPeriod, 4, 97) \
    X(timeEndPeriod, 4, 97) \
    X(timeGetDevCaps, 8, 97) \
    X(timeGetSystemTime, 8, 0) \
    X(timeGetTime, 0, 0) \
    X(timeKillEvent, 4, 97) \
    X(timeSetEvent, 20, 0) \
    X(waveInAddBuffer, 12, 8) \
    X(waveInClose, 4, 8) \
    X(waveInGetDevCapsA, 12, 8) \
    X(waveInGetDevCapsW, 12, 8) \
    X(waveInGetErrorTextA, 12, 8) \
    X(waveInGetErrorTextW, 12, 8) \
    X(waveInGetID, 8, 8) \
    X(waveInGetNumDevs, 0, 0) \
    X(waveInGetPosition, 12, 8) \
    X(waveInMessage, 16, 8) \
    X(waveInOpen, 24, 8) \
    X(waveInPrepareHeader, 12, 8) \
    X(waveInReset, 4, 8) \
    X(waveInStart, 4, 8) \
    X(waveInStop, 4, 8) \
    X(waveInUnprepareHeader, 12, 8) \
    X(waveOutBreakLoop, 4, 8) \
    X(waveOutClose, 4, 8) \
    X(waveOutGetDevCapsA, 12, 8) \
    X(waveOutGetDevCapsW, 12, 8) \
    X(waveOutGetErrorTextA, 12, 8) \
    X(waveOutGetErrorTextW, 12, 8) \
    X(waveOutGetID, 8, 8) \
    X(waveOutGetNumDevs, 0, 0) \
    X(waveOutGetPitch, 8, 8) \
    X(waveOutGetPlaybackRate, 8, 8) \
    X(waveOutGetPosition, 12, 8) \
    X(waveOutGetVolume, 8, 8) \
    X(waveOutMessage, 16, 8) \
    X(waveOutOpen, 24, 8) \
    X(waveOutPause, 4, 8) \
    X(waveOutPrepareHeader, 12, 8) \
    X(waveOutReset, 4, 8) \
    X(waveOutRestart, 4, 8) \
    X(waveOutSetPitch, 8, 8) \
    X(waveOutSetPlaybackRate, 8, 8) \
    X(waveOutSetVolume, 8, 8) \
    X(waveOutUnprepareHeader, 12, 8) \
    X(waveOutWrite, 12, 8) \
    X(wid32Message, 20, 0) \
    X(winmmSetDebugLevel, 4, 0) \
    X(wod32Message, 20, 0)

#define DECLARE_STUB(name, bytes, failure) \
    void *real_##name; \
    extern void missing_##name(void); \
    __asm__(".text\n.globl _proxy_" #name "\n" \
            "_proxy_" #name ": jmp *_real_" #name "\n" \
            "_missing_" #name ": movl $" #failure ", %eax\n" \
            "ret $" #bytes "\n");
FORWARDED_FUNCTIONS(DECLARE_STUB)

static BOOL bind_real_winmm(void) {
    char path[MAX_PATH];
    HMODULE module;
    UINT length = GetSystemDirectoryA(path, MAX_PATH);
    if (!length || length > MAX_PATH - sizeof("\\winmm.dll")) return FALSE;
    lstrcatA(path, "\\winmm.dll");
    module = LoadLibraryA(path);
    if (!module) return FALSE;
#define BIND_SLOT(name, bytes, failure) \
    real_##name = (void *)GetProcAddress(module, #name); \
    if (!real_##name) real_##name = (void *)missing_##name;
    FORWARDED_FUNCTIONS(BIND_SLOT)
#undef BIND_SLOT
    return TRUE;
}

static BOOL load_pitmod(HINSTANCE instance) {
    char path[MAX_PATH], *cursor;
    if (!GetModuleFileNameA(instance, path, MAX_PATH)) return FALSE;
    cursor = path + lstrlenA(path);
    while (cursor > path && cursor[-1] != '\\' && cursor[-1] != '/') --cursor;
    lstrcpyA(cursor, "PITMOD.DLL");
    return LoadLibraryA(path) != NULL;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        if (!bind_real_winmm()) return FALSE;
        if (!load_pitmod(instance)) return FALSE;
    }
    return TRUE;
}
