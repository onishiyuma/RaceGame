@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.44 >nul
cl /nologo /utf-8 /EHsc /MT /O2 /I k2EngineLow /I k2EngineLow\ExEngine\bulletPhysics\src diagnostics\ground_probe.cpp /Fo:diagnostics\ground_probe.obj /Fe:diagnostics\ground_probe.exe /link /DEBUG:NONE exlib\x64\Release\BulletCollision_Release.lib exlib\x64\Release\LinearMath_Release.lib
