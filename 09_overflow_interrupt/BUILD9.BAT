@ECHO OFF
REM Run in a configured Open Watcom 16-bit C environment.
wcl -q -bt=dos -ms -0 -od -d2 -fe=INTO9.EXE INTO9.C
