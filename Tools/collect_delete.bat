@echo off
rem Moves the files named in _delete\LIST.txt into the folder _delete. Nothing is deleted for good.
py "%~dp0collect_delete.py" %*
pause
