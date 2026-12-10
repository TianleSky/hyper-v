@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript DecompAddr.java "%WORK%\r5.out" 0xfffff8000035c480 0xfffff800002c714c 0xfffff800002c77c8 0xfffff800002c1d34 0xfffff8000035aecc 0xfffff800002d9d04 0xfffff8000022b490 0xfffff800002ef01c 0xfffff800002fdb74 0xfffff80000285a90 0xfffff80000285af0
