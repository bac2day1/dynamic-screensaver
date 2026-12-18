<h1 align="center"><img src="docs/images/kairo-junction.jpg" alt="Kairo Junction — a real-time city for Windows. An airship crosses the moon above a neon intersection." width="100%"></h1>

<p align="center">
  <strong>One intersection. A whole city day in an hour.</strong><br>
  A Windows screensaver drawn live on your GPU, right down to the hands on the plaza clock.
</p>

<p align="center">
  <a href="#build-and-run"><strong>Build and run</strong></a> &nbsp; · &nbsp;
  <a href="#kairo-live"><strong>Watch on another device</strong></a> &nbsp; · &nbsp;
  <a href="Kairo%20Junction%20-%20Guide.md"><strong>Full guide</strong></a> &nbsp; · &nbsp;
  <a href="LICENSE"><strong>AGPL-3.0</strong></a>
</p>

## From sunrise to the last bowl of ramen

![Four views of the avenue at 06:04, 10:12, 17:23 and 22:12, from a glowing ray at sunrise to jellyfish in the rain](docs/images/one-day.jpg)

At **:15** on your clock, the sun rises in Kairo. At **:30** it’s noon. By **:45**, the night shift is taking over. When the hour turns, the city rolls straight through midnight. The cars don’t jump back to their starting positions.

- **Morning rush.** Commuters pour up the escalators. Firepot and Sola Tea open at eight, and the breakfast crowd gathers under the lanterns.
- **Lunch on the plaza.** A juggler draws a semicircle of spectators. Some cheer, others pull out their phones. Hoverboarders look for a clear line through the crowd.
- **After dark.** Apartment windows light up one by one. Moths circle the garden lamps. At midnight the food counters shutter and the staff head home.

> **Look up.** A giant luminous ray sometimes glides between the towers. On another visit you might catch a patrol chase, a flock of swifts or a shower of meteors.

## Two clocks, four lines, 32 trains

![The brass-trimmed Kairo plaza clock beside a close-up of the holographic rail map, boarding status and countdowns](docs/images/two-clocks.jpg)

**The plaza clock keeps Kairo time.** Both faces have working hour and minute hands. **The station keeps your time.** Its hologram shows your PC’s local clock, live train positions and a countdown to the next arrival.

At the top of **every real minute**, a train pulls into Kairo Station. Arrivals rotate east, north, west and south. Watch the countdown hit zero, change to **BOARDING**, then follow the train as it eases away.

## When it rains, watch the road

![Commuters shelter under umbrellas while red and blue signs reflect across a rain-soaked crossing](docs/images/evening-rain.jpg)

- **The storm leaves a trace.** The umbrellas are gone, but the asphalt is still wet. Headlights stretch across puddles and tires kick up spray as the road dries.
- **Traffic has rules.** Couriers wait for a crossing they can finish. Hoverboarders check the road ahead and behind before hopping off the curb. Fourteen vehicle designs share the streets below the express tube.
- **The skyline has tenants.** Garden balconies spill over the facades. Behind the glass are furnished rooms. Outside, 100 businesses have their own signs and 24 billboards rotate through 25 animated campaigns.

## Kairo Live

![Wide nighttime panorama with the market on the left, the glass express tube overhead and Kairo Station on the right](docs/images/panorama.jpg)

**Put the skyline across your monitors or take the street view to the couch.** The native saver supports 4K and mixed-orientation desktops. The optional browser player shares the same live city with phones, tablets and computers on your home network.

- **Direct the camera.** Switch everyone between Panorama and Center street. Both views render at full stream resolution, up to 4K with a compatible NVIDIA encoder.
- **Set the pace of the sun.** Make a day last anywhere from one minute to 24 hours. Try **2.4 minutes** for a sunrise-to-sunrise tour in 2:24. People, traffic and train countdowns stay at normal speed.
- **Share just the city.** Scan a QR code to join. Kairo streams its own rendered frames, never your desktop, microphone or other windows.

## Build and run

**64-bit Windows** · **OpenGL 4.3+** · **Visual Studio 2022** with **Desktop development with C++**

The silent, standalone saver builds its city, signs and effects locally in C++17 and OpenGL. No video loop, game engine, asset downloads or internet connection required to run it.

From PowerShell:

```powershell
git clone https://github.com/bac2day1/dynamic-screensaver.git
cd dynamic-screensaver
.\Kairo\build.cmd
```

Double-click **Kairo Junction.scr** in the project folder to preview it. Move the mouse or press a key to exit. To use it as your Windows screensaver, right-click the file and select **Install**.

### Start a local broadcast

Only the Windows host needs **Node.js 22+ and npm**. Viewers just need a browser with H.264 support.

1. After building, double-click **Kairo Live.cmd**. The first run downloads the streaming tools.
2. In the player, choose **Watch on another device** and scan the QR code on the same trusted network.
3. Press **Q** in the console to stop broadcasting.

> [!IMPORTANT]
> Use a trusted private network. The invitation uses unencrypted HTTP. Don’t expose the stream to the internet.

### Catch a specific moment

All the pictures above came from the renderer. To capture the luminous jellyfish at 4K, run this from the project folder after building:

```powershell
Start-Process -FilePath '.\Kairo Junction.scr' -WindowStyle Hidden -Wait -ArgumentList '--render 3840 2160 152.45 30 1 jellyfish'
```

Open **jellyfish00000.bmp**. The [guide](Kairo%20Junction%20-%20Guide.md#source-and-captures) covers other camera angles, capture times and multi-monitor framing.

## Community and license

- [Report a bug or suggest a feature](https://github.com/bac2day1/dynamic-screensaver/issues/new/choose). For a visual glitch, include the camera view and Kairo time.
- [Contribute a change](CONTRIBUTING.md) or [report a security issue privately](SECURITY.md).
- Kairo Junction and Kairo Live are licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`). Third-party dependencies retain their own licenses.
