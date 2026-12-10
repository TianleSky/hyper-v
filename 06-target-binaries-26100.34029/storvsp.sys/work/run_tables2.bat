@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
set "_NT_SYMBOL_PATH=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
del "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work\tables.txt" 2>nul
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\ghidra-proj" HVEntry -process storvsp.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work" -postScript DumpTables.java 14001f000 140021000 140037000 140039400 -log "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work\tables_log.txt"
