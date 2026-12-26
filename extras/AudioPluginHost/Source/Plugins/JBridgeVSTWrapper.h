#pragma once

// jBridge 32-bit-to-64-bit VST2 bridging hooks for Performer (Windows x64).
// Force-included so JUCE's VST2 host wrapper picks up these overrides without
// patching modules/juce_audio_processors_headless/format_types/juce_VSTPluginFormatImpl.h.

#if defined (__cplusplus) && defined (_M_AMD64)

#ifndef JUCE_VST_WRAPPER_LOAD_CUSTOM_MAIN
 #define JUCE_VST_WRAPPER_LOAD_CUSTOM_MAIN \
    if (moduleMain == nullptr) \
    { \
        if (module.getNativeHandle() == nullptr && file.existsAsFile()) \
        { \
            DynamicLibrary proxyModule (WindowsRegistry::getValue ("HKEY_LOCAL_MACHINE\\Software\\JBridge\\Proxy64", "")); \
            if (proxyModule.getNativeHandle() != nullptr) \
                *((unsigned __int64*) &customMain) = 0xfffffffffffffffe; \
        } \
        return customMain != nullptr; \
    }
#endif // JUCE_VST_WRAPPER_LOAD_CUSTOM_MAIN

#ifndef JUCE_VST_WRAPPER_INVOKE_MAIN
 #define JUCE_VST_WRAPPER_INVOKE_MAIN \
    typedef Vst2::AEffect* (VSTCALLBACK *PFNBRIDGEMAIN) (Vst2::audioMasterCallback audiomaster_, char* pszPluginPath); \
    if (module->moduleMain) \
    { \
        effect = module->moduleMain (audioMaster); \
    } \
    else if ((unsigned __int64) (module->customMain) == 0xfffffffffffffffe) \
    { \
        PFNBRIDGEMAIN jBridgeMain = nullptr; \
        if (module->module.getNativeHandle() == nullptr) \
            module->module.open (WindowsRegistry::getValue ("HKEY_LOCAL_MACHINE\\Software\\JBridge\\Proxy64", "")); \
        if (module->module.getNativeHandle() != nullptr) \
            jBridgeMain = (PFNBRIDGEMAIN) (module->module.getFunction ("BridgeMain")); \
        char plug32bitPath[_MAX_PATH]; \
        plug32bitPath[0] = 0; \
        strncpy_s (plug32bitPath, module->file.getFullPathName().toRawUTF8(), _TRUNCATE); \
        if (jBridgeMain) \
            effect = (Vst2::AEffect*) (jBridgeMain (audioMaster, plug32bitPath)); \
    }
#endif // JUCE_VST_WRAPPER_INVOKE_MAIN

#endif // defined (__cplusplus) && defined (_M_AMD64)
