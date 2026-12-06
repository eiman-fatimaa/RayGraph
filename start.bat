@echo off
cd /d "%~dp0"
start "Beam Routing Server" cmd /k "cd /d ""%~dp0"" && node server.js"
timeout /t 3 /nobreak >nul
start "" "http://127.0.0.1:8080"
