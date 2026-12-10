@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmdynmem.dll\ghidra-proj" HVEntry -process vmdynmem.dll -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmdynmem.dll\work" -postScript CombinedDump.java "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmdynmem.dll/work" 2>&1
