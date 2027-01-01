# Starts Azahar minimized and gives the focus back to the window that had it, so Azahar
# does not get in the way. Needs "Pause emulation when in background" switched off in Azahar.
param([string]$Bin, [string]$App)
Add-Type @'
using System; using System.Runtime.InteropServices;
public class IrokiraWin {
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
}
'@
$before = [IrokiraWin]::GetForegroundWindow()
$p = Start-Process -FilePath $Bin -ArgumentList "`"$App`"" -WindowStyle Minimized -PassThru
# Qt may show or activate the window anyway: minimize it (7 = minimized, not activated) and
# hand the focus back, for a few seconds, because Azahar opens its window in several steps
for ($i = 0; $i -lt 60; $i++) {
    $p.Refresh()
    if ($p.MainWindowHandle -ne 0) {
        [IrokiraWin]::ShowWindow($p.MainWindowHandle, 7) | Out-Null
        if ([IrokiraWin]::GetForegroundWindow() -eq $p.MainWindowHandle -and $before -ne [IntPtr]::Zero) {
            [IrokiraWin]::SetForegroundWindow($before) | Out-Null
        }
    }
    Start-Sleep -Milliseconds 250
}
