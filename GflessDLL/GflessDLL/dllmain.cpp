#include "GameStructures/TNTNewServerSelectWidget2.h"
#include "GameStructures/TCharacterSelectWidget.h"
#include "NosmallDisabler.h"
#include <Windows.h>
#include <memory>
#include <string>

namespace {

std::string readSetting(HANDLE pipe, const std::string& processId, const char* setting)
{
    const std::string request = processId + " " + setting;
    DWORD transferred = 0;
    if (!WriteFile(pipe, request.data(), static_cast<DWORD>(request.size()), &transferred, nullptr) ||
        transferred != request.size())
        return {};

    char reply[255];
    if (!ReadFile(pipe, reply, sizeof(reply), &transferred, nullptr))
        return {};
    return std::string(reply, transferred);
}

int readIndex(HANDLE pipe, const std::string& processId, const char* setting, char lastIndex)
{
    const auto value = readSetting(pipe, processId, setting);
    if (value.size() != 1 || value.front() < '0' || value.front() > lastIndex)
        return -1;
    return value.front() - '0';
}

template <typename Ready>
bool waitFor(Ready ready)
{
    constexpr ULONGLONG timeoutMs = 20000;
    const auto started = GetTickCount64();
    do {
        if (ready())
            return true;
        Sleep(250);
    } while (GetTickCount64() - started < timeoutMs);
    return false;
}

template <typename Select>
bool waitForServerScreen(Select select)
{
    return waitFor([&] {
        auto* widget = TNTNewServerSelectWidget2::getInstance();
        return widget && widget->isVisible() && select(*widget);
    });
}

void selectGameAccount(int language, const std::string& server, int channel, int character)
{
    if (!waitForServerScreen([&](auto& widget) { return widget.selectLanguage(language); }))
        return;

    // Give the client time to refresh its server list for the selected region.
    Sleep(2000);
    if (!waitForServerScreen([&](auto& widget) { return widget.selectServer(server); }))
        return;

    Sleep(1000);
    if (!waitForServerScreen([&](auto& widget) { return widget.selectChannel(channel); }))
        return;

    if (character < 0)
        return;

    TCharacterSelectWidget* widget = nullptr;
    if (!waitFor([&] {
        widget = TCharacterSelectWidget::getInstance();
        return widget && widget->isVisible();
    }))
        return;

    Sleep(500);
    widget->clickCharacterButton(character);
    Sleep(1000);
    widget->clickStartButton();
}

} // namespace

int main()
{
    constexpr auto pipeName = "\\\\.\\pipe\\GflessClient";
    auto handle = CreateFileA(pipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (handle == INVALID_HANDLE_VALUE && WaitNamedPipeA(pipeName, 20000))
        handle = CreateFileA(pipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
        return EXIT_FAILURE;

    std::unique_ptr<void, decltype(&CloseHandle)> pipe(handle, CloseHandle);
    DWORD mode = PIPE_READMODE_BYTE | PIPE_WAIT;
    if (!SetNamedPipeHandleState(pipe.get(), &mode, nullptr, nullptr))
        return EXIT_FAILURE;

    const auto pid = std::to_string(GetCurrentProcessId());
    if (readSetting(pipe.get(), pid, "DisableNosmall") == "1")
        NosmallDisabler::Initialize();

    if (readSetting(pipe.get(), pid, "AutoLogin") != "1")
        return EXIT_SUCCESS;

    const auto language = readIndex(pipe.get(), pid, "ServerLanguage", '5');
    const auto server = readSetting(pipe.get(), pid, "Server");
    const auto channel = readIndex(pipe.get(), pid, "Channel", '8');
    const auto character = readIndex(pipe.get(), pid, "Character", '4');
    pipe.reset();

    if (language >= 0 && !server.empty() && server != "-" && channel >= 0 && character >= 0)
        selectGameAccount(language, server, channel, character - 1);

    return EXIT_SUCCESS;
}

DWORD WINAPI DllStart(LPVOID param)
{
    FreeLibraryAndExitThread((HMODULE)param, main());
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    HANDLE hThread;

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        hThread = CreateThread(NULL, NULL, DllStart, hModule, NULL, NULL);
        if (hThread != NULL) CloseHandle(hThread);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
