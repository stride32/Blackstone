#pragma once

#include <pch.hpp>

#include "string_utils.hpp"

namespace Blackstone {
    struct SearchData {
        const std::wstring& name;
        HWND result = nullptr;
    };

    inline HWND get_window_by_process(const std::string& process_name) {
        SearchData sdata{ .name = to_wstring(process_name)};

        EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* data = reinterpret_cast<SearchData*>(lParam);

            if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER)) return true;

            DWORD pid = 0;

            GetWindowThreadProcessId(hwnd, &pid);

            if (HANDLE hProc = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, pid)) {
                wchar_t path[MAX_PATH];

                DWORD size = MAX_PATH;

                if (QueryFullProcessImageNameW(hProc, 0, path, &size)) {
                    std::wstring exe(path);

                    if (_wcsicmp(exe.substr(exe.find_last_of(L"\\") + 1).c_str(), data->name.c_str()) == 0) {
                        data->result = hwnd;
                        CloseHandle(hProc);
                        return FALSE;
                    }
                }

                CloseHandle(hProc);
            }

            return TRUE;
        }, reinterpret_cast<LPARAM>(&sdata));

        return sdata.result;
    }
}