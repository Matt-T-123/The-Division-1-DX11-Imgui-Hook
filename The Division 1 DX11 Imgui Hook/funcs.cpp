#include <intrin.h>
#include <Windows.h>
#include "funcs.h"
#include <cstdint>
#include <libloaderapi.h>

#define OFF_INDEXMODULE    0x45D2230
#define OFF_RLCLIENT       0x468EB28
#define OFF_VIEWMATRIX     (OFF_RLCLIENT + 0xB28)
#define OFF_CONTROLLER     0x3E42DA8

#define OFF_CAMERA_POS     0x78
#define OFF_CAMERA_YAW     0xC0
#define OFF_CAMERA_PITCH   0xC4

#define OFF_CROSSHAIR_POS  0x31EC
#define OFF_CROSSHAIR_YAW  0x336C
#define OFF_CROSSHAIR_PITCH 0x3348

#define OFF_ENTITY_CROSSHAIR 0x630
#define OFF_ENTITY_POS       0x80
#define OFF_ENTITY_ROT_X     0x48
#define OFF_ENTITY_ROT_Z     0x40

#define OFF_WARP_POS 0x70

uintptr_t weatherAddress = GetModuleBase() + 0x410ACFD;
uintptr_t dayAddr = GetModuleBase() + 0x47D39F5;
uintptr_t nightAddr = GetModuleBase() + 0x47D39F6;

uintptr_t GetModuleBase()
{
    HMODULE hModule = GetModuleHandleA("thedivision.exe");
    if (hModule == nullptr) {
        return 0; 
    }
    return (uintptr_t)hModule;
}

void Godmode() {

}
void InfiniteAmmo() {

}
void RunSaveSettings() {

}
void disableWeather() {
    uintptr_t weatherAddress = GetModuleBase() + 0x410ACFD;
    DWORD oldProtect;
    VirtualProtect((LPVOID)weatherAddress, 1, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(BYTE*)weatherAddress = 0;
    VirtualProtect((LPVOID)weatherAddress, 1, oldProtect, &oldProtect);
}

void changeTime(bool isDay)
{
    uintptr_t dayAddr = GetModuleBase() + 0x47D39F5;
    uintptr_t nightAddr = GetModuleBase() + 0x47D39F6;
    DWORD oldProtectDay, oldProtectNight;

    // Set memory protection, write, then restore for each address
    VirtualProtect((LPVOID)dayAddr, 1, PAGE_EXECUTE_READWRITE, &oldProtectDay);
    VirtualProtect((LPVOID)nightAddr, 1, PAGE_EXECUTE_READWRITE, &oldProtectNight);

    if (isDay) {
        *(BYTE*)nightAddr = 0;
        *(BYTE*)dayAddr = 1;
    } else {
        *(BYTE*)dayAddr = 0;
        *(BYTE*)nightAddr = 1;
    }

    VirtualProtect((LPVOID)dayAddr, 1, oldProtectDay, &oldProtectDay);
    VirtualProtect((LPVOID)nightAddr, 1, oldProtectNight, &oldProtectNight);
}