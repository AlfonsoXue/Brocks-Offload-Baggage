# 啟動 PNSS 自動勾選.exe

`啟動 PNSS 自動勾選.bat` 的 Windows 執行檔版本，功能與原 bat 一致。

原 bat：

```bat
@echo off
cd /d "%~dp0"
start "" powershell.exe -NoProfile -ExecutionPolicy Bypass -STA -WindowStyle Hidden -File "%~dp0PNSS_AutoSelect.ps1"
```

exe 做的事完全相同：

| bat | exe |
| --- | --- |
| `cd /d "%~dp0"` | 工作目錄設為 exe 所在資料夾 |
| `powershell.exe -NoProfile -ExecutionPolicy Bypass -STA -WindowStyle Hidden -File "…\PNSS_AutoSelect.ps1"` | 用完全相同的參數啟動 Windows PowerShell 5.1 |
| `start ""` | 不等待 PowerShell，啟動後立即結束 |

小差異（只影響啟動當下，不影響程式功能）：

- 雙擊時不會閃出黑色命令列視窗。
- 找不到 `PNSS_AutoSelect.ps1` 或無法啟動 PowerShell 時會跳出錯誤訊息（bat 會靜默失敗）。

## 使用方式

把 `啟動 PNSS 自動勾選.exe` 放進「2_PNSS自動勾選工具 PNSS Auto-Select」資料夾，
與 `PNSS_AutoSelect.ps1`、`pnss_automation.js` 放在一起，雙擊即可。
exe 只是啟動器，`PNSS_AutoSelect.ps1` / `pnss_automation.js` 之後更新時不需要重新編譯 exe。

- 不需要系統管理員權限（manifest 設為 `asInvoker`）。
- 僅支援 64 位元 Windows 10 / 11。
- exe 未經數位簽章：第一次執行時 Windows SmartScreen 可能顯示「Windows 已保護您的電腦」，
  按「其他資訊」→「仍要執行」即可。公司若以 AppLocker / 防毒限制未簽章的 exe，需請 IT 放行。

## 重新編譯

在 Linux（Ubuntu/Debian）：

```bash
sudo apt-get install gcc-mingw-w64-x86-64 binutils-mingw-w64-x86-64
./build.sh
```

檔案：

- `launcher.c` — 啟動器原始碼（Unicode API，路徑含中文可正常運作）
- `resource.rc` / `app.manifest` — 版本資訊與 manifest
- `build.sh` — 編譯腳本
