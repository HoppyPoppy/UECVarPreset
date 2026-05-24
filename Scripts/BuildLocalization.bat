@echo off
REM Builds UECVarPreset.locres for en and ja.
REM Requires: UE 5.7 editor, and a project with this plugin at Plugins\UECVarPreset
REM Default project: ..\UECVarPresetTest\UECVarPresetTest.uproject

setlocal

set ENGINE_DIR=c:\Engine\Launcher\UE_5.7\Engine
set PROJECT=%~dp0..\..\UECVarPresetTest\UECVarPresetTest.uproject
set CONFIG=%~dp0..\Config\Localization\UECVarPreset.ini

if not exist "%PROJECT%" (
  echo ERROR: Test project not found: %PROJECT%
  echo Copy or link UECVarPreset into YourProject\Plugins\ and set PROJECT env.
  exit /b 1
)

pushd %~dp0..\..\UECVarPresetTest

"%ENGINE_DIR%\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJECT%" ^
  -run=GatherText ^
  -config="%CONFIG%" ^
  -unattended -nopause -NullRHI

set ERR=%ERRORLEVEL%
popd

if %ERR% neq 0 (
  echo GatherText failed with code %ERR%
  exit /b %ERR%
)

echo.
echo Localization build complete.
echo   en: Plugins\UECVarPreset\Content\Localization\UECVarPreset\en\UECVarPreset.locres
echo   ja: Plugins\UECVarPreset\Content\Localization\UECVarPreset\ja\UECVarPreset.locres
exit /b 0
