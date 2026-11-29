# Wiring Checklist

This guide describes the signal connections used by the current project sketches. Confirm the labels on your exact boards before connecting power.

## 1. Motor shield and UNO

- Seat the HW-130 / L293D shield correctly on the Arduino UNO.
- Connect the four motors to the shield outputs.

| Shield output | Sketch variable | Intended position |
|---|---|---|
| M1 | motor1 | Front right |
| M2 | motor2 | Front left |
| M3 | motor3 | Rear left |
| M4 | motor4 | Rear right |

These are the intended positions in the current code. Confirm them against your actual chassis.

## 2. NodeMCU-to-UNO connection

The sketches communicate at 9600 baud.

| NodeMCU | UNO | Purpose |
|---|---|---|
| TX / GPIO1 | D2 | Sends commands to UNO |
| GND | GND | Shared ground |

The UNO code declares:

`SoftwareSerial espSerial(2, 10);`

This means:
- D2 is the UNO receive pin.
- D10 is the UNO transmit pin.

The current project only sends commands from NodeMCU to UNO, so D10 is left unconnected.

Do not connect a 5 V UNO output directly to an ESP8266 input.

## 3. Motor power

- Use the motor-power input provided by your exact motor shield.
- Check the motor and shield voltage/current ratings before choosing a supply.
- Do not power the motors through the UNO 5 V pin.
- Do not assume that a power bank's 9 V or 12 V mode is suitable for your hardware.
- Have an experienced adult check the power arrangement before the first test.

## 4. Before switching on

- Disconnect power before changing connections.
- Check for loose wires or exposed wire strands.
- Keep the wheels clear of the floor during the first test.
- Keep hands and loose objects away from the wheels and gears.
- Stop and disconnect power if anything behaves unexpectedly or becomes unusually hot.

## 5. Quick test

1. Upload both sketches.
2. Power the NodeMCU and UNO/shield.
3. Connect to the `RobotCar` Wi-Fi network.
4. Open `http://192.168.4.1`.
5. Tap one direction button once.
6. Tap STOP.

If the UNO does not respond, recheck NodeMCU TX → UNO D2 and the shared GND.
