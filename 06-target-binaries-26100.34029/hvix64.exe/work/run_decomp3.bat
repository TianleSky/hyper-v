@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript DecompAddr.java "%WORK%\r2.out" 0xfffff8000035c350 0xfffff8000035b1a0 0xfffff8000029d790 0xfffff80000213066 0xfffff800002191a2 0xfffff8000021ddb1 0xfffff80000224a83f 0xfffff80000254830 0xfffff8000025574d 0xfffff80000256287 0xfffff800002567e1 0xfffff80000274c97 0xfffff8000027762d 0xfffff80000280b62 0xfffff80000281774 0xfffff800002b22f3 0xfffff8000031b308 0xfffff8000031bd9b 0xfffff8000031be11 0xfffff8000031c002 0xfffff8000031c168 0xfffff8000032030b 0xfffff80000344c82 0xfffff80000357c32 0xfffff800003636e0 -postScript DisasmRange.java "%WORK%\asm1.txt" 0xfffff800003a6f00 0xfffff800003a7460 0xfffff800003a6600 0xfffff800003a6900 0xfffff800003a6380 0xfffff800003a6550
