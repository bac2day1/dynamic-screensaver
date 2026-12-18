'use strict';
const { spawn, execFile, execFileSync, spawnSync } = require('node:child_process');
const { randomBytes } = require('node:crypto');
const { readFileSync } = require('node:fs');
const { createServer } = require('node:http');
const { BlockList, isIPv4 } = require('node:net');
const { networkInterfaces } = require('node:os');
const { join } = require('node:path');
const { createInterface } = require('node:readline');
const ffmpeg = require('ffmpeg-static');
const qrCode = require('qrcode-generator');

const port = 8642;
const loopback = '127.0.0.1';
const localUrl = `http://${loopback}:${port}/`;
const invite = `/${randomBytes(16).toString('hex')}/`;
const publish = `/${randomBytes(16).toString('hex')}/`;
const viewers = new BlockList();
const media = new Map();
let initSegment;
const children = new Set();
const servers = [];
let lastUpdate = 0;
let stopping = false;
let renderer;
let camera = 'panorama';
let dayMinutes = 60;

function privateAddress() {
    // Never bind to all interfaces, a public network or a corporate domain.
    const query = `$ErrorActionPreference='Stop'
        Get-NetConnectionProfile | Where-Object NetworkCategory -eq Private |
        ForEach-Object { Get-NetIPAddress -InterfaceIndex $_.InterfaceIndex -AddressFamily IPv4 |
        Where-Object AddressState -eq Preferred | Select-Object -ExpandProperty IPAddress }`;
    const addresses = execFileSync('powershell.exe', ['-NoProfile', '-NonInteractive', '-Command', query],
        { encoding: 'utf8', windowsHide: true }).trim().split(/\s+/);
    const candidates = Object.values(networkInterfaces()).flat().filter(n =>
        n.family === 'IPv4' && !n.internal && addresses.includes(n.address) &&
        /^(10\.|192\.168\.|172\.(1[6-9]|2\d|3[01])\.)/.test(n.address));
    const selected = candidates.find(n => n.address === process.env.KAIRO_LAN_IP) ??
        (!process.env.KAIRO_LAN_IP && candidates.length === 1 ? candidates[0] : null);
    if (!selected || !selected.cidr) {
        throw new Error('Choose one trusted Windows Private network. If several are active, set KAIRO_LAN_IP to its IPv4 address. For this PC only, run node server.cjs --local.');
    }
    viewers.addSubnet(selected.address, Number(selected.cidr.split('/')[1]));
    return selected.address;
}

function stop(error) {
    if (stopping) return;
    stopping = true;
    if (error) {
        console.error('Kairo Live:', error.message);
        process.exitCode = 1;
    }
    for (const server of servers) {
        server.close();
        server.closeAllConnections();
    }
    for (const child of children) child.kill();
    if (process.stdin.isTTY) process.stdin.setRawMode(false);
    process.stdin.pause();
    console.log('Broadcast stopped.');
}

function startChild(file, args, stdio, env = process.env) {
    const proc = spawn(file, args, { windowsHide: true, stdio, env });
    children.add(proc);
    proc.on('error', stop);
    proc.on('exit', (code, signal) => {
        children.delete(proc);
        const reason = code === 0 ? 'closed unexpectedly. Check that the screensaver and launcher are from the same build.' :
            `exited (${signal || code}).`;
        stop(new Error(`${file} ${reason}`));
    });
    return proc;
}

function broadcast() {
    const nvenc = ['-c:v', 'h264_nvenc', '-preset', 'p5', '-tune', 'hq', '-profile:v', 'high'];
    function supports(size) {
        const probe = spawnSync(ffmpeg, ['-v', 'error', '-f', 'lavfi', '-i', `color=s=${size}:r=30,format=nv12`,
            '-frames:v', '1', ...nvenc, '-f', 'null', '-'],
            { windowsHide: true, timeout: 12000, encoding: 'utf8' });
        if (probe.error) throw probe.error;
        if (probe.status !== 0) console.warn(`NVIDIA ${size} unavailable:`, probe.stderr.trim());
        return probe.status === 0;
    }
    const uhd = !process.argv.includes('--hd') && supports('3840x2160');
    const size = uhd ? '3840x2160' : '1920x1080';
    const hardware = uhd || supports(size);
    const codec = hardware ? nvenc : ['-c:v', 'libx264', '-preset', 'veryfast', '-tune', 'zerolatency', '-sc_threshold', '0'];
    const sink = localUrl.slice(0, -1) + publish;
    // Keep --stream as the sole argument: older savers treat extra arguments
    // as a full-screen launch and exit when the browser takes focus.
    renderer = startChild(join(__dirname, '..', '..', 'Kairo Junction.scr'), ['--stream'],
        ['pipe', 'pipe', 'pipe'], { ...process.env, KAIRO_STREAM_SIZE: size });
    renderer.stdin.on('error', stop);
    renderer.stdout.on('error', stop);
    const log = createInterface({ input: renderer.stderr });
    let ready = false;
    log.on('line', line => {
        if (stopping) return;
        if (ready) return console.log(line);
        if (line !== `Kairo Live: ${size}`) {
            stop(new Error('Incompatible screensaver. Update Kairo Junction.scr and Kairo Live together.'));
            return;
        }
        ready = true;
        // Inherit the pipe directly. Relaying every 12 MB frame in JS limits 4K throughput.
        startChild(ffmpeg, [
            '-nostdin', '-hide_banner', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'nv12',
            '-s', size, '-framerate', '60', '-i', 'pipe:0',
            // Timestamp each real frame. The raw format's nominal rate does not pace playback.
            '-vf', 'settb=1/1000,setpts=(RTCTIME-RTCSTART)/1000', '-fps_mode', 'vfr', '-enc_time_base', '1:1000',
            ...codec, '-colorspace', 'bt709', '-color_primaries', 'bt709', '-color_trc', 'bt709',
            '-an', '-b:v', uhd ? '60M' : '18M', '-maxrate', uhd ? '72M' : '22M',
            '-bufsize', uhd ? '90M' : '32M', '-g', '240', '-force_key_frames', 'expr:gte(t,n_forced)',
            ...(hardware ? ['-forced-idr', '1'] : []), '-bf', '0', '-f', 'hls', '-hls_time', '1', '-hls_list_size', '6',
            // Preserve individual frame times without remuxing video in the browser.
            '-hls_segment_type', 'fmp4', '-hls_fmp4_init_filename', 'init.mp4',
            '-hls_flags', 'independent_segments+omit_endlist', '-method', 'PUT',
            '-hls_segment_filename', `${sink}%09d.m4s`, `${sink}live.m3u8`
        ], [renderer.stdout, 'ignore', 'inherit']);
        renderer.stdout.destroy();
        console.log(`Rendering ${size} at the native rate (${hardware ? 'NVIDIA' : 'CPU'}). Press Q or Ctrl+C to stop.`);
    });
}

// FFmpeg publishes only to loopback. Share a bounded rolling window, not files on disk.
function receive(req, res) {
    const name = req.url.slice(publish.length);
    if (req.method !== 'PUT' || !/^(live\.m3u8|init\.mp4|\d{9}\.m4s)$/.test(name)) {
        res.writeHead(404).end();
        return;
    }
    let size = 0;
    const parts = [];
    req.on('data', chunk => {
        size += chunk.length;
        if (size > 16 * 1024 * 1024) return req.destroy();
        parts.push(chunk);
    });
    req.on('end', () => {
        if (!req.complete) return;
        if (name === 'init.mp4') initSegment = Buffer.concat(parts);
        else {
            if (name === 'live.m3u8') lastUpdate = Date.now();
            media.delete(name);
            media.set(name, Buffer.concat(parts));
            while (media.size > 11) media.delete(media.keys().next().value);
        }
        res.writeHead(200).end();
    });
    req.on('error', stop);
}

function listen(address, assets) {
    const host = address === loopback;
    const prefix = host ? '/' : invite;
    const server = createServer((req, res) => {
        res.setHeader('Cache-Control', 'no-store');
        res.setHeader('Cross-Origin-Resource-Policy', 'same-origin');
        res.setHeader('Referrer-Policy', 'no-referrer');
        res.setHeader('X-Content-Type-Options', 'nosniff');
        res.setHeader('Content-Security-Policy', "default-src 'self'; img-src 'self' data:; media-src 'self' blob:; worker-src 'self' blob:; frame-ancestors 'none'; base-uri 'none'");
        const remote = req.socket.remoteAddress;
        if (req.headers.host !== `${address}:${port}` ||
            (!host && (!isIPv4(remote) || !viewers.check(remote)))) return res.writeHead(403).end();
        if (host && req.url.startsWith(publish)) return receive(req, res);
        if (host && (req.url === '/camera' || req.url === '/day')) {
            const day = req.url === '/day';
            if (req.method === 'POST') {
                if (req.headers.origin !== `http://${address}:${port}`) return res.writeHead(403).end();
                if (!renderer?.stdin.writable) return res.writeHead(503).end();
                if (day) {
                    const value = req.headers['x-kairo-minutes'];
                    const minutes = Number(value);
                    if (!/^\d{1,4}(\.\d{1,3})?$/.test(value) || minutes < 1 || minutes > 1440)
                        return res.writeHead(400).end();
                    renderer.stdin.write(`D${Math.round(minutes * 60000)}\n`);
                    dayMinutes = minutes;
                } else {
                    const view = req.headers['x-kairo-camera'];
                    if (view !== 'panorama' && view !== 'street') return res.writeHead(400).end();
                    renderer.stdin.write(view === 'street' ? 'S' : 'P');
                    camera = view;
                }
            } else if (req.method !== 'GET') return res.writeHead(405).end();
            return res.writeHead(200, { 'Content-Type': 'text/plain' }).end(day ? String(dayMinutes) : camera);
        }
        if (!req.url.startsWith(prefix) || !['GET', 'HEAD'].includes(req.method)) return res.writeHead(404).end();
        const name = req.url.slice(prefix.length).split('?')[0];
        const send = (type, body) => res.writeHead(200, { 'Content-Type': type, 'Content-Length': body.length }).end(body);
        if (assets.has(name)) return send(...assets.get(name));
        if (host && name === 'invite.txt') return res.writeHead(204).end();
        if (name === 'live.m3u8' && !lastUpdate) return res.writeHead(204).end();
        if (name === 'live.m3u8' && Date.now() - lastUpdate > 8000) return res.writeHead(503).end();
        if (name === 'init.mp4' && initSegment) return send('video/mp4', initSegment);
        if (media.has(name)) return send(name === 'live.m3u8' ? 'application/vnd.apple.mpegurl' : 'video/mp4', media.get(name));
        res.writeHead(404).end();
    });
    servers.push(server);
    return new Promise((resolve, reject) => {
        server.once('error', reject);
        server.listen(port, address, () => {
            server.removeListener('error', reject);
            server.on('error', stop);
            resolve();
        });
    });
}

async function main() {
    const address = process.argv.includes('--local') ? null : privateAddress();
    const assets = new Map([
        ['', ['text/html; charset=utf-8', readFileSync(join(__dirname, 'index.html'))]],
        ['live.css', ['text/css', readFileSync(join(__dirname, 'live.css'))]],
        ['player.js', ['text/javascript', readFileSync(join(__dirname, 'player.js'))]],
        ['hls.js', ['text/javascript', readFileSync(require.resolve('hls.js/dist/hls.light.min.js'))]]
    ]);
    const local = new Map(assets);
    if (address) {
        const url = `http://${address}:${port}${invite}`;
        const qr = qrCode(0, 'M');
        qr.addData(url);
        qr.make();
        local.set('invite.gif', ['image/gif', Buffer.from(qr.createDataURL(7).split(',')[1], 'base64')]);
        local.set('invite.txt', ['text/plain', Buffer.from(url)]);
        await listen(address, assets);
        console.log(`Private LAN: ${url}`);
    }
    await listen(loopback, local);
    console.log(`This PC: ${localUrl}`);
    broadcast();
    const started = Date.now();
    setInterval(() => {
        if (Date.now() - (lastUpdate || started) > (lastUpdate ? 20000 : 60000))
            stop(new Error('No fresh video from the renderer. See the encoder output above.'));
    }, 2000).unref();
    if (!process.argv.includes('--no-open')) {
        execFile('rundll32.exe', ['url.dll,FileProtocolHandler', localUrl], err => {
            if (err) console.error(`Open ${localUrl} in your browser.`, err.message);
        });
    }
    if (process.stdin.isTTY) process.stdin.setRawMode(true);
    process.stdin.on('data', key => {
        if (['q', 'Q', '\x03'].includes(key.toString().trim())) stop();
    });
}
for (const signal of ['SIGINT', 'SIGTERM', 'SIGBREAK']) process.once(signal, () => stop());
main().catch(stop);
