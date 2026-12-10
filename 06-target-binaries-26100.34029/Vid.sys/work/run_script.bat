@echo off
REM usage: run_script.bat <ScriptName.java> [optional second script]
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\Vid.sys\ghidra-proj" HVEntry -process Vid.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\Vid.sys\work" -postScript %1 %2
