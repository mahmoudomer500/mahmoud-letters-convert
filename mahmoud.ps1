# ============================================================
#  mahmoud.ps1  —  controller for mahmoud-letters-convert.exe
#  Usage:
#     mahmoud start          run the converter now
#     mahmoud install        auto-start with Windows + run now
#     mahmoud stop           stop the converter
#     mahmoud status         is it running?
#     mahmoud uninstall      remove auto-start + stop it
#     mahmoud help           this help
# ============================================================

param([string]$Command)

$ErrorActionPreference = 'Stop'
$exe    = Join-Path $PSScriptRoot 'mahmoud-letters-convert.exe'
$task   = 'MahmoudLettersConvertAutoStart'
$proc   = 'mahmoud-letters-convert'
$dir    = $PSScriptRoot

function Test-Admin {
    $id = [Security.Principal.WindowsIdentity]::GetCurrent()
    $pr = New-Object Security.Principal.WindowsPrincipal($id)
    return $pr.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
}

function Invoke-Elevated {
    param([string]$Action)
    $arg = "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`" $Action"
    Start-Process powershell.exe -Verb RunAs -ArgumentList $arg
    exit
}

function Stop-Converter {
    # Best way: press Ctrl+Q, the app quits itself anywhere in the system.
    Add-Type -Name K -Namespace StopKey -MemberDefinition @'
[DllImport("user32.dll")]
public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, System.UIntPtr dwExtraInfo);
'@
    [StopKey.K]::keybd_event(0x11, 0, 0, [System.UIntPtr]::Zero)
    [StopKey.K]::keybd_event(0x51, 0, 0, [System.UIntPtr]::Zero)
    [StopKey.K]::keybd_event(0x51, 0, 2, [System.UIntPtr]::Zero)
    [StopKey.K]::keybd_event(0x11, 0, 2, [System.UIntPtr]::Zero)
    Start-Sleep -Milliseconds 1200

    if (Get-Process $proc -ErrorAction SilentlyContinue) {
        Write-Host 'Ctrl+Q did not respond, forcing close...'
        if (Test-Admin) {
            taskkill /f /im mahmoud-letters-convert.exe | Out-Null
        } else {
            $arg = "-NoProfile -Command `"taskkill /f /im mahmoud-letters-convert.exe`""
            Start-Process powershell.exe -Verb RunAs -ArgumentList $arg
        }
    }
}

function Start-Converter {
    if (Get-Process $proc -ErrorAction SilentlyContinue) {
        Write-Host 'mahmoud-letters-convert is already running.'
        return
    }
    if (-not (Test-Admin)) {
        # needs admin to run as the user expects (Run as administrator)
        Start-Process -FilePath $exe -Verb RunAs
    } else {
        Start-Process -FilePath $exe
    }
    Write-Host 'mahmoud-letters-convert started. Press Ctrl+Q to quit.'
}

function Install-AutoStart {
    if (-not (Test-Admin)) { Invoke-Elevated -Action 'install'; return }

    $action    = New-ScheduledTaskAction -Execute $exe
    $trigger   = New-ScheduledTaskTrigger -AtLogOn
    $settings  = New-ScheduledTaskSettingsSet -StartWhenAvailable -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries
    $principal = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive -RunLevel Highest

    Register-ScheduledTask -TaskName $task -Action $action -Trigger $trigger `
                           -Settings $settings -Principal $principal -Force | Out-Null
    Write-Host "Auto-start installed (task: $task)."

    # remove any duplicate entries if the task was copied before
    if (-not (Get-Process $proc -ErrorAction SilentlyContinue)) {
        Start-Process -FilePath $exe
    }
}

function Uninstall-AutoStart {
    if (Get-ScheduledTask -TaskName $task -ErrorAction SilentlyContinue) {
        if (-not (Test-Admin)) { Invoke-Elevated -Action 'uninstall'; return }
        Unregister-ScheduledTask -TaskName $task -Confirm:$false
    }
    Stop-Converter
    Write-Host 'Auto-start removed and converter stopped.'
}

switch ($Command.ToLower()) {
    'start'     { Start-Converter }
    'install'   { Install-AutoStart }
    'stop'      { Stop-Converter; Write-Host 'mahmoud-letters-convert stopped.' }
    'status'    { if (Get-Process $proc -ErrorAction SilentlyContinue) {
                      Write-Host 'mahmoud-letters-convert is RUNNING.'
                  } else { Write-Host 'mahmoud-letters-convert is NOT running.' } }
    'uninstall' { Uninstall-AutoStart }
    'help'      { Get-Content $PSCommandPath | Select-String '^#  ' | ForEach-Object { $_.Line -replace '^#\s+','' } }
    default     {
        Write-Host "Usage: mahmoud <action>`n"
        Write-Host "  start       run the converter now"
        Write-Host "  install     auto-start with Windows + run now"
        Write-Host "  stop        stop the converter"
        Write-Host "  status      is it running?"
        Write-Host "  uninstall   remove auto-start + stop it"
    }
}