#include "main.h"

uintptr_t FindMemoryPattern(std::string_view module, std::string_view pattern, std::string_view mask)
{
    HMODULE handle = GetModuleHandleA(module.data());

    if (!handle)
    {
        return 0;
    }

    MEMORY_BASIC_INFORMATION memoryBasicInfo = {};

    if (!VirtualQuery(handle, &memoryBasicInfo, sizeof(memoryBasicInfo)))
    {
        return 0;
    }

    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(memoryBasicInfo.AllocationBase);

#if defined(_WIN64)
    auto pe = reinterpret_cast<IMAGE_NT_HEADERS64*>(reinterpret_cast<uintptr_t>(dos) + dos->e_lfanew);
#else
    auto pe = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uintptr_t>(dos) + dos->e_lfanew);
#endif

    if (pe->Signature != IMAGE_NT_SIGNATURE)
    {
        return 0;
    }

    uint8_t* now = reinterpret_cast<uint8_t*>(memoryBasicInfo.AllocationBase);
    uint8_t* end = now + pe->OptionalHeader.SizeOfImage;

    while (now < end)
    {
        size_t i = 0;

        for (; i < mask.size(); i++)
        {
            if (&now[i] >= end)
            {
                break;
            }

            if (mask[i] == '?')
            {
                continue;
            }

            if (now[i] != static_cast<uint8_t>(pattern[i]))
            {
                break;
            }
        }

        if (i == mask.size())
        {
            return reinterpret_cast<uintptr_t>(now);
        }

        ++now;
    }

    return 0;
}

void* OnCohtmlCreateSystem(const decltype(hookCohtmlCreateSystem)& hook, void* self, void* edx, CohtmlSystemSettings* systemSettings)
{
    systemSettings->debuggerPort = 9444;
    systemSettings->debuggerEnable = true;

    return hook.call_trampoline(self, edx, systemSettings);
}

void InstallHook()
{
    uintptr_t address = FindMemoryPattern(
        "cohtml.WindowsDesktop.dll",
        "\x55\x8B\xEC\x83\xE4\x00\x83\xEC\x00\x56\x8B\xF1\x8D\x4C\x24\x00\x57\xE8\x00\x00\x00\x00\x8D\x4C\x24\x00\xE8\x00\x00\x00\x00\x8B\x46",
        "xxxxx?xx?xxxxxx?xx????xxx?x????xx"
    );

    if (address)
    {
        hookCohtmlCreateSystem.set_dest(address);
        hookCohtmlCreateSystem.set_cb(&OnCohtmlCreateSystem);
        hookCohtmlCreateSystem.install();
    }
}

BOOL APIENTRY DllMain(HMODULE handle, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(handle);

        InstallHook();
    }

    return TRUE;
}