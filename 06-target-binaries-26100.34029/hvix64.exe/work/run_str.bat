@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
set "WORK=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\ghidra-proj" HVEntry -process hvix64.exe -noanalysis -scriptPath "%WORK%" -postScript XrefsToStr.java "%WORK%\strxrefs.txt" 0xfffff8000001256c 0xfffff800000123b5 0xfffff80000012383 0xfffff8000001383b 0xfffff8000001197f 0xfffff800000102f0
