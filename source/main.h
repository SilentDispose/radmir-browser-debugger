#pragma once

#include <kthook/kthook.hpp>

struct CohtmlSystemSettings
{
    char reserved1[0x48];

    int debuggerPort;
    bool debuggerEnable;

    char reserved2[0x0B];
};

kthook::kthook_simple<void*(__fastcall*)(void*, void*, CohtmlSystemSettings*)> hookCohtmlCreateSystem;