@echo off
chcp 1251 > nul
set /p args="Enter arguments(|1| input file. |2| output file. |3...| additional options: "
DinoMov.exe %args%
pause