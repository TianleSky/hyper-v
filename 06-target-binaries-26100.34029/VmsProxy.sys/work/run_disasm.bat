@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\ghidra-proj" HVEntry -process VmsProxy.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\work" -postScript DisasmEntry.java > "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\work\disasm.log" 2>&1
