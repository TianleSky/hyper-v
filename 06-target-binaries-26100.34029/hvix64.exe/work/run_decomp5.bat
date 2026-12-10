@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript DecompAddr.java "%WORK%\r4.out" 0xfffff800003a4930 0xfffff8000035d240 0xfffff800003a6980 0xfffff800003a6781 0xfffff80000340630 -postScript XrefWalk.java "%WORK%\xrefs2.txt" 0xfffff80000340630 0xfffff8000033f860 0xfffff800003a4930 -postScript DisasmRange.java "%WORK%\asm3.txt" 0xfffff800003a6900 0xfffff800003a6f00
