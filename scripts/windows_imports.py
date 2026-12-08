"""DLL import map used for native Win32 linking."""
groups={
'kernel32':'GetModuleHandleW ExitProcess CreateMutexW GetLastError CloseHandle GetEnvironmentVariableW CreateDirectoryW GetLocalTime Sleep CreateFileW WriteFile SetFilePointerEx SetEndOfFile DeleteFileW GetTickCount64 GlobalLock GlobalUnlock GetPrivateProfileIntW WritePrivateProfileStringW GetPrivateProfileStringW GetFileAttributesW GetModuleFileNameW GetCommandLineW',
'gdi32':'CreateCompatibleDC CreateCompatibleBitmap SelectObject DeleteObject DeleteDC BitBlt StretchBlt SetStretchBltMode CreateSolidBrush CreatePen GetStockObject RoundRect Rectangle MoveToEx LineTo Ellipse SetTextColor SetBkMode SetBkColor CreateFontW CreatePatternBrush GetTextExtentPoint32W CreateDIBSection SaveDC RestoreDC IntersectClipRect',
'shell32':'Shell_NotifyIconW ShellExecuteW SHGetFolderPathW',
'dwmapi':'DwmSetWindowAttribute DwmFlush DwmGetWindowAttribute',
'comdlg32':'GetSaveFileNameW GetOpenFileNameW',
'ole32':'CreateStreamOnHGlobal GetHGlobalFromStream CoInitializeEx CoUninitialize CoCreateInstance CoTaskMemFree',
'msimg32':'AlphaBlend',
'advapi32':'RegOpenKeyExW RegCreateKeyExW RegQueryValueExW RegSetValueExW RegDeleteValueW RegCloseKey',
'winmm':'timeBeginPeriod timeEndPeriod',
'gdiplus':'GdiplusStartup GdiplusShutdown GdipCreateBitmapFromHBITMAP GdipSaveImageToFile GdipDisposeImage GdipSaveImageToStream GdipLoadImageFromFile GdipGetImageWidth GdipGetImageHeight GdipCreateHBITMAPFromBitmap GdipCreateFromHDC GdipDeleteGraphics GdipSetSmoothingMode GdipCreatePath GdipAddPathArc GdipClosePathFigure GdipDeletePath GdipCreateSolidFill GdipDeleteBrush GdipFillPath GdipCreatePen1 GdipDrawPath GdipDrawLineI GdipDeletePen GdipDrawImageRectI GdipSetInterpolationMode GdipCreateBitmapFromScan0 GdipGetImageGraphicsContext'
}
# Additional APIs required by setup, harmless if unused.
groups['shell32'] += ' SHBrowseForFolderW SHGetPathFromIDListW'
groups['kernel32'] += ' CopyFileW MoveFileExW RemoveDirectoryW GetTempPathW GetTempFileNameW GetFullPathNameW'
groups['advapi32'] += ' RegDeleteKeyW'

# Explicit user32 allowlist; never silently treat unknown symbols as Windows imports.
groups['user32'] = 'AdjustWindowRectEx AppendMenuW BeginPaint CallWindowProcW CloseClipboard CreatePopupMenu CreateWindowExW DefWindowProcW DestroyMenu DestroyWindow DispatchMessageW DrawIconEx DrawTextW EmptyClipboard EnableWindow EndPaint EnumDisplayDevicesW EnumDisplayMonitors EnumWindows FillRect GetClientRect GetCursorPos GetDC GetDpiForWindow GetForegroundWindow GetKeyNameTextW GetKeyState GetMessageW GetMonitorInfoW GetSystemMetrics GetWindowRect GetWindowTextLengthW GetWindowTextW InvalidateRect IsDialogMessageW IsIconic IsWindowVisible KillTimer LoadCursorW LoadIconW LoadImageW MapVirtualKeyW MessageBoxW MonitorFromWindow MoveWindow OpenClipboard PostQuitMessage RegisterClassExW RegisterHotKey ReleaseCapture ReleaseDC SendMessageW SetCapture SetClipboardData SetFocus SetForegroundWindow SetProcessDPIAware SetProcessDpiAwarenessContext SetTimer SetWindowDisplayAffinity SetWindowLongPtrW SetWindowPos SetWindowTextW ShowWindow TrackMouseEvent TrackPopupMenu TranslateMessage UnregisterHotKey UpdateWindow'

groups['user32'] += ' GetDisplayConfigBufferSizes QueryDisplayConfig DisplayConfigGetDeviceInfo'
