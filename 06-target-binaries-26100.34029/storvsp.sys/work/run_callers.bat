@echo off
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
set "GHIDRA_HEADLESS_MAXMEM=1500M"
set "_NT_SYMBOL_PATH=D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\analyzeHeadless.bat "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\ghidra-proj" HVEntry -process storvsp.sys -noanalysis -scriptPath "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work" -postScript GetCallers.java 140002490 140006b70 14000c0c8 14002a0f8 14002a42c 14002a6dc 140025054 1400256bc 140024560 1400245ec 140024e8c 140026ca8 140026d14 1400283d8 1400289ac 14000c01c 14000c170 14002b530 140032ca8 140032a9c 140009e30 140005160 14000be20 14000be40 14000be60 14000be80 14002cc3c 14002f7a4 14002db30 14002d098 14002d2cc 14002d554 140031104 140008440 14000f484 14002b010 140035c10 14003231c 140029b14 140029b88 140026b1c 140026448 140026098 140031eb8 140032a5c 140024520 140034ae4 -log "D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys\work\callers_log.txt"
