// const BLEUUID SERVICE_CO2("51eac985-d651-4576-baa9-f77454bf653b");
// const BLEUUID CHARACTERISTIC_CO2("5d276399-fdec-4810-9b8e-a39d5a27aaa2");
// const BLEUUID CHARACTERISTIC_TEMP("5d276399-fdec-4810-9b8e-a39d5a27aaa3");
// const BLEUUID CHARACTERISTIC_REL_HUMID("5d276399-fdec-4810-9b8e-a39d5a27aaa4");
// const BLEUUID CHARACTERISTIC_USER_DESCRIPTION((uint16_t)0x2901);
const SERVICE_CO2 = "51eac985-d651-4576-baa9-f77454bf653b"
const CHARACTERISTIC_CO2 = "5d276399-fdec-4810-9b8e-a39d5a27aaa2";
const CHARACTERISTIC_TEMP = "5d276399-fdec-4810-9b8e-a39d5a27aaa3";
const CHARACTERISTIC_REL_HUMID = "5d276399-fdec-4810-9b8e-a39d5a27aaa4";

async function delay(ms: number) {
    return new Promise(resolve => setTimeout(resolve, ms));
}

export class Device implements EventTarget {
    private device: BluetoothDevice | undefined;
    private service: BluetoothRemoteGATTService | undefined;
    private co2Characteristic: BluetoothRemoteGATTCharacteristic | undefined;
    private eventMap: Map<string, Set<EventListenerOrEventListenerObject>> = new Map();

    private _co2 = 0;
    public get co2() {
        return this._co2;
    }

    private updateCo2(data: DataView) {
        this._co2 = data.getUint16(0, true);
        this.dispatchUpdate();
    }

    constructor() {
        this.onDisconnected = this.onDisconnected.bind(this);
        this.onCharacteristicValueChanged = this.onCharacteristicValueChanged.bind(this);
        // Try and disconnect cleanly
        window.addEventListener("beforeunload", () => {
            this.disconnect();
        });
    }

    public async pairAndConnect() {
        try {
            // Enable these two to remember previous pairings:
            // chrome://flags/#enable-experimental-web-platform-features
            // chrome://flags/#enable-web-bluetooth-new-permissions-backend
            const pairedDevices: BluetoothDevice[] | undefined = await navigator.bluetooth.getDevices();
            if (!pairedDevices || pairedDevices.length === 0) {
                throw new Error("Nothing previously paired");
            }
            if (pairedDevices.length > 1) {
                console.warn("Paired with multiple devices, attempting to connect to first one.");
            }
            this.device = pairedDevices[0];
            console.log("Attempting reconnect with previously paired", this.device.name);
            await this.connect();
            return;
            // for (let retry = 0; retry < 3; retry++) {
            //     try {
            //         await this.connect();
            //         return;
            //     } catch (e) {
            //         console.log("Error in attempt", retry, e);
            //         await delay(1000);
            //     }
            // }
        } catch (e) {
            console.log("Error with getDevices:", e);
        }
        console.log("Normal pairing process");
        await this.pair();
        await this.connect();
    }

    public async pair() {
        this.device = await navigator.bluetooth.requestDevice({
            filters: [{services: [SERVICE_CO2]}],
        });
        if (!this.device) {
            throw "No device selected";
        }
        console.log("Paired with", this.device.name);
        this.device.addEventListener('gattserverdisconnected', this.onDisconnected);
    }

    public async connect() {
        if (!this.device || !this.device.gatt) {
            throw new Error("Device not found, try pairing");
        }
        await this.device.gatt.connect();
        document.body.classList.add('connected');

        this.device.addEventListener('gattserverdisconnected', this.onDisconnected);
        this.service = await this.device.gatt.getPrimaryService(SERVICE_CO2);

        this.co2Characteristic = await this.service.getCharacteristic(CHARACTERISTIC_CO2);
        await this.co2Characteristic.startNotifications();
        this.co2Characteristic.addEventListener('characteristicvaluechanged', this.onCharacteristicValueChanged);

        // Get initial value right away
        // this.updateCo2(await this.co2Characteristic.readValue());
    }

    private dispatchUpdate() {
        this.dispatchEvent(new CustomEvent('update', {
            detail: {
                co2: this.co2,
            }
        }));
    }

    private onCharacteristicValueChanged(event: Event) {
        const target = event.target as BluetoothRemoteGATTCharacteristic;
        if (!target || !target.value || target.uuid !== CHARACTERISTIC_CO2) {
            return;
        }
        this.updateCo2(target.value);
    }

    disconnect() {
        this.device?.gatt?.disconnect();
        this.device = undefined;
    }

    private onDisconnected() {
        document.body.classList.remove('connected');
        console.log('Device disconnected.');
    }

    addEventListener(type: string, callback: EventListenerOrEventListenerObject, options?: boolean | AddEventListenerOptions): void {
        this.eventMap.set(type, (this.eventMap.get(type) ?? new Set()).add(callback));
    }

    dispatchEvent(event: Event): boolean {
        this.eventMap.get(event.type)?.forEach(listener => {
            if ('handleEvent' in listener) {
                listener.handleEvent(event);
            } else if (typeof listener === 'function') {
                listener(event);
            }
        });
        return true;
    }

    removeEventListener(type: string, callback: EventListenerOrEventListenerObject, options?: boolean | EventListenerOptions): void {
        this.eventMap.get(type)?.delete(callback);
    }
}