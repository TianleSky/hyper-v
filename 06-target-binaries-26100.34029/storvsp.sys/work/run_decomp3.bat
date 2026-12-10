@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
set "_NT_SYMBOL_PATH=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\ghidra-proj" HVEntry -process storvsp.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work" -postScript Decomp.java OVERWRITE 140003a30 1400033b0 140004f00 140006974 14002a704 14000c1d0 14000c1f0 14000bf70 140033bcc 1400289ac 140006b70 140006c60 -log "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work\decomp3_log.txt"
