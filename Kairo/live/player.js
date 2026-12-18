'use strict';
const video = document.querySelector('video');
const panel = document.querySelector('main');
const dialog = document.getElementById('invitation');
const day = document.getElementById('day');
const settings = document.getElementById('daySettings');
const minutes = document.getElementById('minutes');
const presets = document.querySelectorAll('#presets button');
const dayError = document.getElementById('dayError');
const applyDay = document.getElementById('applyDay');
const message = document.getElementById('message');
const live = document.getElementById('live');
const action = document.getElementById('action');
const share = document.getElementById('share');
const expand = document.getElementById('expand');
const camera = document.getElementById('camera');
const notice = document.getElementById('notice');
const copy = document.getElementById('copy');
const address = document.getElementById('address');
let idle;
let player;
let retry;
let lastFrame = Date.now();
let noticeTimer;
let previousFrame;
let dayMinutes = 60;

function durationLabel(value) {
    return value % 60 === 0 ? `${value / 60}h` : `${value} min`;
}
async function hostDay(value) {
    applyDay.disabled = true;
    try {
        const response = await fetch('day', value === undefined ? {} : {
            method: 'POST', headers: { 'X-Kairo-Minutes': String(value) }
        });
        if (!response.ok) throw new Error(`Day length unavailable: ${response.status}`);
        dayMinutes = Number(await response.text());
        day.querySelector('span').textContent = `${durationLabel(dayMinutes)} day`;
        day.hidden = false;
        if (value !== undefined) {
            settings.close();
            showNotice(`One Kairo day now lasts ${durationLabel(dayMinutes)}. The stream will catch up shortly.`);
        }
    } catch (error) {
        console.error(error);
        if (settings.open) {
            dayError.textContent = 'Could not change the day length. Check Kairo Live on the host PC.';
            dayError.hidden = false;
        } else showNotice('Day controls unavailable. Check Kairo Live on the host PC.');
    } finally {
        applyDay.disabled = false;
    }
}
function highlightPreset() {
    dayError.hidden = true;
    for (const preset of presets) preset.setAttribute('aria-pressed', String(Number(preset.value) === minutes.valueAsNumber));
}
day.onclick = () => {
    minutes.value = dayMinutes;
    highlightPreset();
    settings.showModal();
    controls();
};
for (const preset of presets) preset.onclick = () => {
    minutes.value = preset.value;
    highlightPreset();
};
minutes.oninput = highlightPreset;
document.getElementById('duration').onsubmit = event => {
    event.preventDefault();
    hostDay(minutes.valueAsNumber);
};
settings.onclose = () => { day.blur(); controls(); };

async function hostCamera(view) {
    camera.disabled = true;
    try {
        const response = await fetch('camera', view ? {
            method: 'POST', headers: { 'X-Kairo-Camera': view }
        } : {});
        if (!response.ok) throw new Error(`Camera unavailable: ${response.status}`);
        const street = (await response.text()) === 'street';
        camera.setAttribute('aria-pressed', String(street));
        camera.hidden = false;
        if (view) showNotice(`${street ? 'Center street' : 'Panorama'} for everyone in a few seconds`);
    } catch (error) {
        console.error(error);
        showNotice('Camera unavailable. Check Kairo Live on this PC.');
    } finally {
        camera.disabled = false;
    }
}
function showNotice(text) {
    notice.textContent = text;
    notice.hidden = false;
    clearTimeout(noticeTimer);
    noticeTimer = setTimeout(() => { notice.hidden = true; }, 3500);
}
camera.onclick = () => {
    hostCamera(camera.getAttribute('aria-pressed') === 'true' ? 'panorama' : 'street');
    camera.blur();
    controls();
};

function controls() {
    clearTimeout(idle);
    document.body.classList.remove('resting');
    if (!dialog.open && !settings.open && panel.hidden) {
        idle = setTimeout(() => document.body.classList.add('resting'), 3200);
    }
}
for (const event of ['pointermove', 'pointerdown', 'keydown', 'focusin']) {
    document.addEventListener(event, controls);
}
function status(text, button) {
    message.textContent = text;
    panel.hidden = false;
    live.hidden = true;
    action.hidden = !button;
    if (button) action.textContent = button;
    controls();
}
function reconnect(reason) {
    if (retry) return;
    status(reason);
    if (player) player.destroy();
    player = null;
    video.removeAttribute('src');
    video.load();
    retry = setTimeout(connect, 2200);
}
async function play() {
    try {
        await video.play();
    } catch (error) {
        if (error.name === 'NotAllowedError') status('The city is ready.', 'Play live');
        else if (error.name !== 'AbortError') reconnect('Playback interrupted. Reconnecting…');
    }
}
async function connect() {
    const manifest = 'live.m3u8';
    try {
        const response = await fetch(manifest, { cache: 'no-store' });
        if (response.status === 404 || response.status === 403) {
            status('This link has expired. Scan the new code on the host PC.');
            return;
        }
        if (!response.ok || (await response.text()).split('#EXTINF:').length < 5) {
            status('The city is warming up…');
            retry = setTimeout(connect, 1000);
            return;
        }
    } catch {
        status('Waiting for Kairo Live on the host PC…');
        retry = setTimeout(connect, 2500);
        return;
    }
    retry = null;
    lastFrame = Date.now();
    if (location.hostname === '127.0.0.1') {
        hostCamera();
        hostDay();
        invitation().catch(error => console.error(error));
    }
    if (video.canPlayType('application/vnd.apple.mpegurl')) {
        video.src = manifest;
        play();
    } else if (window.Hls && Hls.isSupported()) {
        player = new Hls({ liveSyncDurationCount: 4, liveMaxLatencyDurationCount: 8, backBufferLength: 4 });
        player.on(Hls.Events.ERROR, (_, data) => {
            if (data.fatal) reconnect('Stream interrupted. Reconnecting…');
        });
        player.on(Hls.Events.MANIFEST_PARSED, play);
        player.loadSource(manifest);
        player.attachMedia(video);
    } else {
        status('Use a current browser with H.264 video support, such as Edge, Chrome or Safari.');
    }
}
function updateRate() {
    if (video.paused || document.hidden || !video.videoHeight) {
        previousFrame = null;
        return;
    }
    const resolution = video.videoHeight === 2160 ? '4K' : `${video.videoHeight}p`;
    let label = `Live · ${resolution}`;
    const stats = video.getVideoPlaybackQuality?.();
    if (stats) {
        const now = performance.now();
        const frames = stats.totalVideoFrames - stats.droppedVideoFrames;
        if (previousFrame && frames > previousFrame.frames && now - previousFrame.time > 1000) {
            const fps = Math.round((frames - previousFrame.frames) * 1000 / (now - previousFrame.time));
            label += ` · ${fps} FPS`;
        }
        previousFrame = { time: now, frames };
    }
    live.textContent = label;
}
setInterval(updateRate, 2000);
video.addEventListener('playing', () => {
    lastFrame = Date.now();
    panel.hidden = true;
    if (!previousFrame) updateRate();
    live.hidden = false;
    controls();
});
video.addEventListener('pause', () => {
    if (!document.hidden && !retry && panel.hidden) status('Playback paused.', 'Play live');
});
document.addEventListener('visibilitychange', () => {
    if (document.hidden || retry || (!player && !video.hasAttribute('src'))) return;
    // Mobile browsers may suspend a background tab beyond the live window.
    if (Date.now() - lastFrame > 6000) reconnect('Returning to the live city…');
    else if (video.paused) play();
});
video.addEventListener('timeupdate', () => { lastFrame = Date.now(); });
video.addEventListener('error', () => {
    if (!player && video.hasAttribute('src')) reconnect('Stream interrupted. Reconnecting…');
});
setInterval(() => {
    if (!document.hidden && !retry && action.hidden && (player || video.hasAttribute('src')) && Date.now() - lastFrame > 10000)
        reconnect('Connection lost. Reconnecting…');
}, 2000);
action.onclick = play;
expand.hidden = !document.fullscreenEnabled && !video.webkitEnterFullscreen;
expand.onclick = async () => {
    if (document.fullscreenElement) await document.exitFullscreen();
    else if (document.fullscreenEnabled) await document.documentElement.requestFullscreen();
    else video.webkitEnterFullscreen();
    expand.blur();
    controls();
};
document.addEventListener('fullscreenchange', () => {
    expand.title = document.fullscreenElement ? 'Exit full screen' : 'Full screen';
    expand.setAttribute('aria-label', expand.title);
});
async function invitation() {
    share.hidden = true;
    if (dialog.open) dialog.close();
    const response = await fetch('invite.txt');
    if (response.status === 204) return;
    if (!response.ok) throw new Error('Could not load the LAN invite.');
    address.href = address.textContent = await response.text();
    dialog.querySelector('img').src = 'invite.gif';
    share.hidden = false;
}
share.onclick = () => {
    copy.textContent = 'Copy link';
    dialog.showModal();
    controls();
};
dialog.onclose = () => { share.blur(); controls(); };
copy.onclick = async () => {
    try {
        await navigator.clipboard.writeText(address.href);
        copy.textContent = 'Copied';
    } catch {
        copy.textContent = 'Select the link above to copy it';
    }
};
connect();
