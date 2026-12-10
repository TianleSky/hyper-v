@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work" -postScript DumpJumps.java -postScript DecompAddr.java entry.out ffffff800003a56d0 ffffff800003a6550 ffffff800003a7000 ffffff800003a64d0 ffffff800003a6520 ffffff800003a6530 ffffff800003a6870 ffffff800003a6760 ffffff800003a67d0
