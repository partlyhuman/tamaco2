import {Device} from "./Device";

const $ = (str: string) => document.querySelector(str)!!;
const device = new Device();
let previousCo2 = 0;
let lastNotificationTimes = [0, 0, 0];

const LIMIT_YELLOW = 1000;
const LIMIT_RED = 1400;
const NOTIFICATION_REPEAT_MS = 2 * 60 * 1000;

const levelVars = ["--green", "--yellow", "--red"];
const levelColors = levelVars.map(s => window.getComputedStyle(document.body).getPropertyValue(s));
const levelSvgs = levelColors.map(makeSvgCircle);
const levelBars = [$('.level.green'), $('.level.yellow'), $('.level.red')];
const $co2 = $('.co2');

function makeSvgCircle(color: string) {
    return "data:image/svg+xml," + encodeURIComponent(`<svg xmlns="http://www.w3.org/2000/svg" width="100" height="100" viewBox="0 0 100 100"><circle r="50" cx="50" cy="50" fill="${color}"></circle></svg>`);
}

function setFavicon(dataUri: string) {
    const link: HTMLLinkElement =
        window.document.querySelector("link[rel*='icon']") ||
        window.document.createElement("link")
    link.type = "image/svg+xml"
    link.rel = "shortcut icon"
    link.href = dataUri;
    window.document.getElementsByTagName("head")[0].appendChild(link)
}

function toggleFill(el: Element, filled: boolean) {
    if (filled) {
        el.classList.add('filled');
    } else {
        el.classList.remove('filled');
    }
}

function onUpdate(event: Event) {
    const {detail: {co2}} = event as CustomEvent;
    $co2.innerHTML = co2.toString();

    let levelIndex = 0;
    if (co2 >= LIMIT_RED) {
        levelIndex = 2;
    } else if (co2 >= LIMIT_YELLOW) {
        levelIndex = 1;
    }

    for (let i = 0; i < 3; i++) {
        toggleFill(levelBars[i], levelIndex >= i);
    }

    setFavicon(levelSvgs[levelIndex]);
    document.title = `${co2} PPM`;

    // Send notifications when co2 crosses the given boundary and is rising
    if (previousCo2 < LIMIT_RED && co2 >= LIMIT_RED && co2 > previousCo2) {
        sendNotificationRateLimited(levelIndex, "CO2 High", {
            body: `CO2 levels are high (${co2} PPM)! Consider introducing fresh air if possible!`,
            icon: levelSvgs[levelIndex]
        })
    } else if (previousCo2 < LIMIT_YELLOW && co2 >= LIMIT_YELLOW && co2 > previousCo2) {
        sendNotificationRateLimited(levelIndex, "CO2 Elevated", {
            body: `CO2 levels are elevated (${co2} PPM).`,
            icon: levelSvgs[levelIndex]
        });
    }

    previousCo2 = co2;
}

function sendNotificationRateLimited(level: number, title: string, opts: NotificationOptions) {
    const now = Date.now();
    const lastNotificationTime = lastNotificationTimes[level];
    if (now - lastNotificationTime > NOTIFICATION_REPEAT_MS) {
        new Notification(title, opts);
        lastNotificationTimes[level] = now;
    } else {
        console.log(`Would have notified but too spammy (may be crossing threshold repeatedly), ${now - lastNotificationTime} ms since last level ${level} notification`);
    }
}

function showHelp(str: string) {
    $("section.help").innerHTML = str;
}

async function go() {
    if (!("bluetooth" in navigator)) {
        showHelp("Web Bluetooth is required to connect to the TamaCO2. Chrome, Edge, and Opera support Web Bluetooth.");
        return;
    }
    if (!await navigator.bluetooth.getAvailability()) {
        showHelp("Web Bluetooth is supported in your browser but not available. You may not have the proper permissions or a Bluetooth radio, or it is off.")
        return;
    }
    if (!("getDevices" in navigator.bluetooth)) {
        showHelp(`To remember previous pairings, the "New permissions backend for Web Bluetooth" flag must be enabled:
<a href="chrome://flags/#enable-web-bluetooth-new-permissions-backend">chrome://flags/#enable-web-bluetooth-new-permissions-backend</a>.
`);
        // this isn't fatal, don't return
    }
    await Notification.requestPermission();
    await device.pairAndConnect();
    device.addEventListener("update", onUpdate);
}

// Start out with indeterminate colour (otherwise remembers last value from cache)
setFavicon(makeSvgCircle("#808080"));
$("button#connect").addEventListener("click", go);