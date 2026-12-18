# Kairo Junction

Double-click **Kairo Junction.scr** for the live city. Move the mouse or press any key to leave. The file is self-contained and silent. It runs on 64-bit Windows with OpenGL 4.3 or newer. For browser viewing, use **Kairo Live.cmd** instead.

To use it at idle, keep the file in a permanent location. Right-click it in File Explorer and choose **Install**. You may need **Show more options** first. Choose **Kairo Junction** in Screen Saver Settings, set the wait time and select **Apply**. Running the file directly leaves Windows settings alone.

If Windows already uses **C:\Windows\System32\Kairo Junction.scr**, close the preview and copy the new **Kairo Junction.scr** over that file. Confirm replacement and approve the administrator prompt if asked. Select **Preview** in Screen Saver Settings to try the installed version. The screen timeout should be longer than the screen saver wait time.

## Watch live on another device

1. Double-click **Kairo Live.cmd** on the Windows PC. Keep its console open. If Windows asks, allow access only on **Private networks**.
2. The local player opens at [127.0.0.1:8642](http://127.0.0.1:8642/). Give it a few seconds to start. Move the pointer or tap to reveal the controls. On the host PC, toggle **Center street** to move everyone into the intersection or back out to the panorama. Both camera views render at the full broadcast resolution, with a few seconds of broadcast delay.
3. Select **Watch on another device**. Scan the QR code or copy the link to a device on the same local network. Use a current browser with H.264 support. No app is needed on the viewer.
4. Press **Q** in the console to stop. Closing the browser alone does not stop the broadcast. Each launch creates a new link.

- **Day length:** On the host PC, select the clock button, choose a preset or enter **1–1,440 real minutes**, then select **Apply to broadcast**. Kairo jumps to the corresponding time based on the PC clock, measured from local midnight. The crowd and queues refresh for that time without interrupting the broadcast or changing the link. A 24-hour day matches local time; a 2.4-minute day takes 2 minutes and 24 seconds. Each broadcast starts with a 60-minute day.
- **Live, not a loop:** A separate, hidden instance renders the city for everyone watching. Day length changes the plaza clock, sunlight and daily schedules, not the speed of walkers, traffic or Metro countdowns. The stream never captures the desktop, microphone or other windows.
- **Picture:** The default is native 3840 × 2160 with a compatible NVIDIA encoder. Allow about 80 Mbps of reliable local bandwidth per viewer. Without 4K encoding support, the host reports the fallback to 1080p using NVIDIA or CPU encoding. For lighter playback, run `& '.\Kairo Live.cmd' --hd` in PowerShell from this folder. Only a short rolling buffer is held in memory.
- **Motion:** Streaming has no 30 FPS limit. The encoder timestamps real frames rather than manufacturing repeats. The player shows decoded resolution and estimates displayed FPS where the browser provides frame statistics. The station sign measures the host's rendering speed. The two readings can differ depending on the scene, network, device and display refresh rate.
- **Privacy:** Use only on a trusted home LAN. The invitation is an unencrypted HTTP link; anyone on that subnet with the link can watch. Do not forward port 8642 to the internet. If the phone cannot connect, check the Windows Private firewall permission for Node.js and avoid guest Wi-Fi or client isolation.
- **Host setup:** Keep the launcher, screensaver and **Kairo** folder together. Only streaming requires Node.js 22+ with npm. On a fresh copy, first launch downloads the pinned FFmpeg, HLS player and QR packages. Playback then works offline. The normal screensaver needs none of these.
- **Network selection:** The launcher requires one active Windows Private network with a private IPv4 address. With multiple private adapters, set `KAIRO_LAN_IP` to the desired adapter's address before launching. For PC-only viewing, run `node server.cjs --local` in **Kairo\live** after setup.

## What changes

Earlier preview videos show the previous design.

- **Kairo Station (Link A/B):** Green dots lead in on the right; soft red dots lead out on the left. The station shows local time, measured frames per second below the clock, and directional countdowns. The Metro commercial animates the routes at advertising speed and ends with “Ride Kairo.” It does not display station-specific details.
- **Plaza clock:** The two-sided clock in the market garden shows Kairo time. The long hand marks minutes and the short hand moves continuously between the hours. The dial lights up at night.
- **Timetable:** A train arrives here at the top of every real minute, cycling east, north, west and south. Trains ease into and out of each stop. BOARDING lasts 24 seconds. All four lines run eight trains each, with 15 minutes between terminals including intermediate stops and a minute to turn around.
- **Street life:** People, hoverboarders and couriers staying on the same side cut across the plaza instead of joining the crosswalk queue. They look ahead for gaps and sort into separate directions at narrow spots. Hoverboarders get first choice of a clear line, then walkers, then couriers. Riders match slower traffic until they have room to accelerate and can use a clear road shoulder after checking ahead and behind.
- **Crossings:** Couriers may cross on a walk signal if they can clear the road in time. Every third signal cycle uses separate crossings parallel to through traffic, with turns held back.
- **Rush hours:** Traffic builds from 8–10 a.m., 11:45 a.m.–1:30 p.m. and 5–9 p.m. in city time. The streets are quietest from 12:30–6 a.m. At the default speed, each city hour lasts 150 real seconds. Existing groups finish their trips as demand changes.
- **Commuters:** Watch the outbound escalator from 6:30–9 a.m. and the inbound escalator from 4–7 p.m. At peak flow a passenger steps onto every other tread.
- **Shops:** Firepot and Sola Tea serve customers from 8 a.m. to midnight. Staff arrive before opening and leave after the service shutters come down. Street shops have staggered hours, locks and their own lighting circuits.
- **Performances:** Lunch shows run between 11 a.m. and 3 p.m. Evening shows are more frequent from 5–11 p.m. Spectators take pictures and cheer. On dry evenings, look for moths circling the garden lights.
- **Light and weather:** Daytime glass reflects the city. At dusk, shop signs and street lamps switch on in stages, while individual suites follow separate schedules. Vehicle lights stay on. Clear skies give way to passing clouds and rain. After a shower, roads dry gradually, with water lingering in low spots.

The airship has a curved animated display and a glazed passenger cabin. Look for flocks of swifts between the towers and occasional meteor showers behind the clouds at night. For fixed-seed captures, try 8.5 seconds for the airship, 36 for the birds, 80.6 for the first meteor, 230 for rain, 1232 for morning commuters, 2609 for the evening crossing and 3603 for closing time.

The camera glides slowly around one viewpoint at the intersection. Its position, tilt, framing and field of view change at different rates. The motion carries through the sky, buildings and road reflections across the whole desktop.

The screensaver and the default Kairo Live broadcast follow the host PC's minute hand. Each real hour is one city day: **:00 midnight, :15 sunrise, :30 noon, :41 4:24 p.m., :45 sunset**. The station still shows real local time. The sun crosses the space between the towers and can pass behind clouds, buildings or aircraft. Traffic and flights continue through the hour change without rewinding. Each launch varies the traffic and events, not the time of day.

On a single monitor the city fills the screen automatically. The **Single monitor** video and 4K still show how the full width of the three-screen panorama fits on a 16:9 display. The camera reveals more sky above the towers and more pavement in front of you. The very wide lens stretches nearby objects at the edges. On multiple monitors the intersection stays on the primary display. The **Panorama** still includes the full rectangle enclosing all three screens, including areas outside the physical panels.

The two 79-second videos show the same uninterrupted night from different framings. **Single monitor** includes both plazas. **Preview** and the **Moonrise** still bring you closer to the central intersection. The live saver chooses its opening light and event timings each time it starts.

| Approximate time in the videos | What to look for |
| --- | --- |
| 4 seconds | Glowing koi swim above the Firepot and Sola Tea counter on the left. A visitor photographs them. |
| 10 seconds | Two patrol craft chase a third vehicle above the road. |
| 21 seconds | A luminous stingray crosses the avenue. |
| 31 seconds | The original Link 03 globe appears. The current build projects a subway map instead. |
| 42 seconds | Commuters cross the near side of the road. Look for two people sharing one umbrella. |
| 58 seconds | A flower made of light opens above the western roof garden. |
| 64 seconds | A shuttle lands on the pad above the right corner shop. |
| 73 seconds | A patrol car passes through the red light. |

The jellyfish have a separate schedule. The renderer leaves at least 18 seconds of clear air between their appearance and the stingray. In a repeatable capture the first jellyfish reach the moon around 152 seconds, after both preview videos have ended. See **Jellyfish** for this moment. The **Hour** contact sheet shows midnight, dawn, noon and dusk in reading order.

The district has 100 businesses, each with a permanent sign. The vertical signs mix stacked letters, sideways names, emblems worked into the lettering and logos at either end. Look for Skyline's orbital cruiser, the aurora reflected in Neve North's mountain thermal pool, Low Tide East's luminous sea nettles and Blue Zero's suspended citrus drink in an edible membrane. Many of the shops share their emblems and lettering with their films. The 24 main panels rotate through 25 animated campaigns. Each panel releases its current campaign before the next panel takes it. The screens change every 12.6 seconds and the films keep moving through the transitions.

The **Campaigns** video shows a full 12.6 seconds of all 25 films side by side, rendered directly from the billboard shaders. The **Campaigns** still shows the same collection at a larger size.

The street comparison video pairs the earlier build on top with the updated build below. Each pair shows the same simulation time. The first two excerpts show traffic moving toward and across the intersection. The crossing starts at 12 seconds. Only this comparison cuts between excerpts.

## Renderer

The C++17 program builds meshes, the sign lettering and all scene detail locally. It uses the Windows OpenGL driver through opengl32. The scene runs without a game engine, downloaded assets, external renderer, FFmpeg or network connection.

The road uses a second, reflected camera with roughness, puddling and angle-dependent reflectivity. A six-sided view of the surrounding buildings and live displays supplies reflections for curved glass and vehicle paint. It updates one face per frame and omits moving traffic. Separate near and district shadow maps cover the intersection and skyline. Holograms tint nearby pavement but do not cast shadows.

The closest pedestrians have individually shaped jaws, noses and cheeks, with blinking eyes and animated gazes. Watch for a glance at a phone or a hand raised to an earpiece. A heel-to-toe foot roll drives the knee bend. Stride, pace, shoulder rotation and weight shifts vary between people. Nearby walkers anticipate where other people will be, limit changes in velocity and base each footfall on distance traveled. Delayed walkers continue to the edge of the scene or into a lobby. At Kairo Station, passengers ride moving steps through a recessed escalator entrance. Clothing accents light up with the street lamps at dusk and switch off at dawn. Sleeves crease at the elbow and hems follow the knees and the wind. Runners have shorter foot contact, a higher heel lift and bent elbows. Umbrellas appear only in rain and stay fully open while waiting and crossing. Grips follow the moving palm, and some paired commuters share a larger canopy.

At the two corner shops, visitors walk through the lobby and meet outside. Some gesture in conversation, and on occasion a juggler draws a small crowd. Umbrellas appear only during rainfall, not while the road is drying. On the near plazas, customers chat and sip tea while commuters pass through ticket gates. Above them, patio trees, planters and trailing vines follow the contours of the balconies. Behind the glass, desks, sofas, planters, lamps and artwork sit at different depths. Some rooms have seated or walking occupants. Lights switch on and off by room or office suite.

Fourteen vehicle profiles range from a short hatchback and low sports cars to a pickup and a tall delivery van. Nearby vehicles have separate panes of tinted glass, seats, headrests, occupants, steering wheels, mirrors and animated instruments. Headlamps and brake lights illuminate nearby surfaces. Drivers have individual acceleration rates and following distances. Some turn out of the outer lanes. An elevated transparent tube carries express pods across the center of the avenue. Passing aircraft follow straight, level corridors above or below the tube. The rooftop shuttle still lands and takes off. The rail lines in the distance run on level decks. The carriages have rounded metal shells, glazed cabins with passengers, sliding door seams and flexible connections. Rain leaves ripples in the road and wheels kick up spray as they hit puddles. Each street tree sheds petals in short gusts about 26 to 72 seconds apart. A simulated 14 ms shutter uses object motion and distance to soften passing traffic.

The models are designed for the wide intersection view. Faces and clothing still show their procedural construction when magnified, and distant vehicles use simpler interiors. Pedestrians follow generated paths and can overlap in dense groups. Shadows and light scattering are approximations, especially where several headlights overlap.

The renderer combines eight subpixel sampling positions over successive frames. It tracks camera and vehicle motion and uses depth to reject old samples when surfaces become visible. It builds the crowd across multiple CPU cores and checks which surfaces are visible before shading the skyline and sky. The live image renders at native resolution for 3840 x 2160 and 6560 x 2562 displays. Larger desktops scale down above 17 million pixels, 10500 pixels wide or 6400 pixels high. The road reflection uses a lower resolution and is skipped on fully dry roads. At 4K and on large desktops, the live saver targets 30 FPS. The station clock shows the measured rate, which depends on graphics power and display refresh.

## Source and captures

Run **Kairo\build.cmd** with the Visual Studio 2022 C++ desktop workload installed. It rebuilds **Kairo Junction.scr** next to this guide. Close any running copy first.

For a repeatable 4K capture, open PowerShell in the folder containing the screensaver and run

~~~powershell
Start-Process -FilePath '.\Kairo Junction.scr' -WindowStyle Hidden -Wait -ArgumentList '--single 3840 2160 6.16 30 1 frame'
~~~

This creates **frame00000.bmp**. Arguments are width, height, starting seconds, frame rate, frame count and output prefix. Use a new prefix to avoid replacing earlier frames. Use **--single** for the full-width one-screen view, **--desktop** with the virtual desktop aspect ratio for the multi-monitor view or **--render** for a close view of the intersection. For a closer view of the jellyfish, use **--render** with a starting time of **152.45**. Captures use a fixed seed. The Metro timetable starts at the computer's local time and advances at the requested capture frame rate.
