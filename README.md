# Kairo Junction

A real-time Windows screensaver that follows one intersection through a full city day every hour. Commuters fill the station, shops open and close, and rain gives way to reflections on the pavement. The city is drawn locally in C++17 and OpenGL, not played from a video.

## Build and run

You'll need 64-bit Windows, an OpenGL 4.3 or newer graphics driver, and Visual Studio 2022 with **Desktop development with C++**.

From PowerShell:

```powershell
git clone https://github.com/bac2day1/dynamic-screensaver.git
cd dynamic-screensaver
.\Kairo\build.cmd
```

Double-click **Kairo Junction.scr** in the project folder to preview it. Move the mouse or press a key to exit. To use it as your Windows screensaver, right-click the file and select **Install**.

## Watch on your home network

The optional **Kairo Live** player streams the rendered city, not your desktop. It requires Node.js 22 or newer with npm on the Windows PC. The screensaver itself doesn't require Node.js or an internet connection.

1. After building, double-click **Kairo Live.cmd**. The first run downloads the streaming tools.
2. In the player, choose **Watch on another device** and scan the QR code on the same trusted network.
3. Press **Q** in the console to stop broadcasting.

The local stream uses unencrypted HTTP. Don't expose it to the internet.

See the [Kairo Junction guide](Kairo%20Junction%20-%20Guide.md) for camera controls, day length, multi-monitor support and capturing stills.
