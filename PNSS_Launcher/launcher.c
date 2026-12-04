/*
 * 啟動 PNSS 自動勾選.exe
 *
 * Windows 執行檔版本的「啟動 PNSS 自動勾選.bat」，行為與原 bat 相同：
 *
 *   @echo off
 *   cd /d "%~dp0"
 *   start "" powershell.exe -NoProfile -ExecutionPolicy Bypass -STA -WindowStyle Hidden -File "%~dp0PNSS_AutoSelect.ps1"
 *
 *   - 工作目錄設為 exe 所在資料夾（= cd /d "%~dp0"）
 *   - 以相同參數啟動 PowerShell 執行同資料夾的 PNSS_AutoSelect.ps1
 *   - 不等待 PowerShell 結束，啟動後立即結束（= start ""）
 *
 * 與 bat 的差異只有：
 *   - exe 是視窗程式，雙擊時不會閃出黑色命令列視窗。
 *   - 找不到 PNSS_AutoSelect.ps1 或無法啟動 PowerShell 時，會跳出錯誤訊息
 *     （bat 在這種情況下會靜默失敗）。
 *
 * 全程使用 Unicode (W) API，資料夾路徑含中文也可正常運作。
 */
#define WIN32_LEAN_AND_MEAN
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <wchar.h>

#define SCRIPT_NAME L"PNSS_AutoSelect.ps1"
#define APP_TITLE   L"PNSS 自動勾選工具 PNSS Auto-Select"
#define BIG         32768

static void fail(const wchar_t *msg, const wchar_t *detail)
{
    wchar_t text[BIG + 512];
    _snwprintf(text, BIG + 511, L"%ls\n\n%ls", msg, detail ? detail : L"");
    text[BIG + 511] = L'\0';
    MessageBoxW(NULL, text, APP_TITLE, MB_OK | MB_ICONERROR);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, LPWSTR cmdLine, int nShow)
{
    (void)hInst; (void)hPrev; (void)cmdLine; (void)nShow;

    /* %~dp0：exe 所在資料夾（含結尾反斜線） */
    static wchar_t dir[BIG];
    DWORD n = GetModuleFileNameW(NULL, dir, BIG);
    if (n == 0 || n >= BIG) { fail(L"無法取得程式所在位置。\nCannot determine the program folder.", NULL); return 1; }
    wchar_t *slash = wcsrchr(dir, L'\\');
    if (!slash) { fail(L"無法取得程式所在位置。\nCannot determine the program folder.", dir); return 1; }
    slash[1] = L'\0';

    static wchar_t script[BIG];
    if (_snwprintf(script, BIG, L"%ls%ls", dir, SCRIPT_NAME) < 0) { fail(L"路徑太長。\nPath too long.", dir); return 1; }

    if (GetFileAttributesW(script) == INVALID_FILE_ATTRIBUTES) {
        fail(L"找不到 PNSS_AutoSelect.ps1。\n請確認此程式與 PNSS_AutoSelect.ps1、pnss_automation.js 放在同一個資料夾。\n\n"
             L"PNSS_AutoSelect.ps1 not found.\nKeep this program in the same folder as PNSS_AutoSelect.ps1 and pnss_automation.js.",
             script);
        return 1;
    }

    /* 與 bat 相同使用 powershell.exe（Windows PowerShell 5.1）。
       優先使用系統目錄下的完整路徑，避免執行到同資料夾或 PATH 中的同名程式；
       找不到時才退回由 PATH 搜尋 powershell.exe（同 bat 的行為）。 */
    static wchar_t ps[MAX_PATH + 64];
    static wchar_t sysdir[MAX_PATH];
    const wchar_t *app = NULL;
    UINT sl = GetSystemDirectoryW(sysdir, MAX_PATH);
    if (sl > 0 && sl < MAX_PATH) {
        _snwprintf(ps, MAX_PATH + 63, L"%ls\\WindowsPowerShell\\v1.0\\powershell.exe", sysdir);
        ps[MAX_PATH + 63] = L'\0';
        if (GetFileAttributesW(ps) != INVALID_FILE_ATTRIBUTES) app = ps;
    }

    static wchar_t cmd[BIG];
    if (_snwprintf(cmd, BIG,
                   L"\"%ls\" -NoProfile -ExecutionPolicy Bypass -STA -WindowStyle Hidden -File \"%ls\"",
                   app ? app : L"powershell.exe", script) < 0) {
        fail(L"路徑太長。\nPath too long.", script);
        return 1;
    }

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof si);
    ZeroMemory(&pi, sizeof pi);
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;   /* PowerShell 主控台視窗一開始就隱藏 */

    /* lpCurrentDirectory = dir  →  cd /d "%~dp0" */
    if (!CreateProcessW(app, cmd, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, dir, &si, &pi)) {
        wchar_t err[64];
        _snwprintf(err, 63, L"Error code %lu", GetLastError());
        err[63] = L'\0';
        fail(L"無法啟動 Windows PowerShell。\nCannot start Windows PowerShell.", err);
        return 1;
    }

    /* start ""：不等待，直接結束 */
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 0;
}
