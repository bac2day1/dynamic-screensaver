@echo off
setlocal
pushd "%~dp0Kairo\live"
where node.exe >nul 2>&1
if errorlevel 1 (
    echo Kairo Live needs Node.js 22 or newer on this PC. Install it from https://nodejs.org/
    pause
    exit /b 1
)
if not exist "node_modules\ffmpeg-static\ffmpeg.exe" (
    echo Installing the local video tools for first use...
    set NODE_USE_SYSTEM_CA=1
    call npm.cmd ci --no-audit --no-fund
    if errorlevel 1 (
        echo Could not install the video tools. Check the internet connection.
        pause
        exit /b 1
    )
)
node.exe server.cjs %*
if errorlevel 1 pause
popd
