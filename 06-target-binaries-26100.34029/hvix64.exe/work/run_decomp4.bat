@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript DecompAddr.java "%WORK%\r3.out" 0xfffff80000331feb 0xfffff8000033f7a0 0xfffff80000340651 0xfffff80000340630 0xfffff80000351912 0xfffff8000035dfff 0xfffff80000330f09 0xfffff80000331cef 0xfffff80000333fd9 0xfffff8000023c796 0xfffff800003a68a0 -postScript DisasmRange.java "%WORK%\asm2.txt" 0xfffff800003a7460 0xfffff800003a7800 0xfffff8000033f7c0 0xfffff8000033fa40
