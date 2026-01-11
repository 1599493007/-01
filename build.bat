@echo off
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" "%~dp0星之卡比.vcxproj" /p:Configuration=Debug /p:Platform=Win32 /v:minimal /m
