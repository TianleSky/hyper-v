@echo off
rem 强制 Java 21 —— 系统 JAVA_HOME 是 Java 8，Ghidra 12.1.4 不认
set "JAVA_HOME=D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1"
set "PATH=%JAVA_HOME%\bin;%PATH%"
cd /d "D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC"
call support\launch.bat bg jdk Ghidra "" "" ghidra.GhidraRun
