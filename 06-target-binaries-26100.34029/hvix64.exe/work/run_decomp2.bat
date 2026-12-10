@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "OUT=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work\entry.out"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work" -postScript DecompAddr.java "%OUT%" 0xfffff800003a56d0 0xfffff800003a6550 0xfffff800003a7000 0xfffff800003a64d0 0xfffff800003a6520 0xfffff800003a6530 0xfffff800003a6870 0xfffff800003a6760 0xfffff800003a67d0 0xfffff800002ab060 0xfffff800002260c4 0xfffff800003a59da
