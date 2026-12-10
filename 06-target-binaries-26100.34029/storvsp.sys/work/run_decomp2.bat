@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
set "_NT_SYMBOL_PATH=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\ghidra-proj" HVEntry -process storvsp.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work" -postScript Decomp.java APPEND 140002490 140006c00 14002aa40 140007e90 140035c10 140024240 140032f6c 14002a0f8 14002a42c 1400256bc 1400289ac 14002cc3c 14002f7a4 140025b14 1400254b0 140025190 140025750 140033f54 140031ef4 140027e68 14002702c 1400287cc 140026dac 140033bcc 1400033b0 140003a30 140009aa0 140009ba0 140009dd0 140009828 140026a80 140009278 140004f00 140006974 14000c0c8 -log "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work\decomp2_log.txt"
