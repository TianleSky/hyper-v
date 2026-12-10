@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript XrefWalk.java "%WORK%\xrefs.txt" 0xfffff800002aafbc 0xfffff800002806e0 0xfffff800002812ec 0xfffff80000212f3c 0xfffff800002564b0 0xfffff8000031b2f0 0xfffff800002190b0 0xfffff80000256280 0xfffff800002771d4 0xfffff800003202ec 0xfffff80000344900 0xfffff80000357b34 0xfffff80000363654 -postScript DisasmRange.java "%WORK%\asm1.txt" 0xfffff800003a6f00 0xfffff800003a7460 0xfffff800003a6600 0xfffff800003a6900 0xfffff800003a6380 0xfffff800003a6550
