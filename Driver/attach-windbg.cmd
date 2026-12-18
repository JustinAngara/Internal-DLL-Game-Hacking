@echo off
rem ==========================================================================
rem attach-windbg.cmd - resume kernel debugging after a host reboot.
rem
rem Launches the HOST WinDbg kernel listener on the VMware named-pipe serial
rem port. Run this on the host; power on the debug-enabled VM any time before
rem or after (the 'reconnect' flag makes WinDbg wait and auto-attach, and it
rem survives guest reboots / bugchecks).
rem
rem Guest side is already persistent (bcdedit /debug on + serial dbgsettings,
rem Secure Boot off, VMware serial port on \\.\pipe\com_1) - nothing to redo
rem there. This script is the one piece that doesn't survive a host reboot.
rem
rem Usage:  attach-windbg.cmd           (default pipe \\.\pipe\com_1)
rem         attach-windbg.cmd com_2     (override pipe name suffix)
rem ==========================================================================
setlocal

rem --- named pipe (must match the VM's Serial Port setting) ---
set "PIPE=com_1"
if not "%~1"=="" set "PIPE=%~1"
set "PIPEPATH=\\.\pipe\%PIPE%"

rem --- locate windbg.exe (classic debugger from the WDK/SDK) ---
set "WINDBG="
for %%P in (
  "C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\windbg.exe"
  "C:\Program Files\Windows Kits\10\Debuggers\x64\windbg.exe"
) do if exist %%~P set "WINDBG=%%~P"

if not defined WINDBG (
  echo [attach-windbg] ERROR: windbg.exe not found under the Windows Kits Debuggers folder.
  echo                 Install the "Debugging Tools for Windows" feature from the Windows SDK/WDK.
  exit /b 1
)

rem --- symbols: Microsoft public symbol server (cached in C:\symbols) + the
rem     Erebus build output, so driver symbols resolve once a PDB is emitted ---
set "EREBUS_REL=%~dp0Erebus-CheatDriver\build\Release"
set "_NT_SYMBOL_PATH=srv*C:\symbols*https://msdl.microsoft.com/download/symbols;%EREBUS_REL%"

echo [attach-windbg] windbg : %WINDBG%
echo [attach-windbg] pipe   : %PIPEPATH%
echo [attach-windbg] symbols: %_NT_SYMBOL_PATH%
echo [attach-windbg] Listening (reconnect) - boot the debug-enabled VM to attach.

start "" "%WINDBG%" -k com:pipe,port=%PIPEPATH%,resets=0,reconnect

endlocal
