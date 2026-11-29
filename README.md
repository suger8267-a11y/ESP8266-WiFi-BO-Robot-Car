# ESP8266 Wi-Fi BO Robot Car

A four-motor robot car controlled through a phone or computer browser. The ESP8266 NodeMCU creates a Wi-Fi network and hosts a control page. It sends movement commands to an Arduino UNO, which controls the motor driver shield.

## Hardware

- ESP8266 NodeMCU
- Arduino UNO
- HW-130 / L293D motor shield compatible with the Adafruit Motor Shield V1 interface
- Four BO geared DC motors
- Suitable chassis and motor power supply
- Jumper wires

**Important:** This project uses `AFMotor.h`, which is intended for a V1-style motor shield. It is not directly compatible with the Adafruit Motor Shield V2.

## Repository structure

```text
firmware/
  arduino_uno/
    arduino_uno.ino
  nodemcu/
    nodemcu.ino
docs/
  wiring.md
README.md
```

## Motor mapping in the sketch

| Shield output | Intended position |
|---|---|
| M1 | Front right |
| M2 | Front left |
| M3 | Rear left |
| M4 | Rear right |

Confirm that these positions match your actual chassis.

## Serial wiring

| NodeMCU | Arduino UNO |
|---|---|
| TX / GPIO1 | D2 |
| GND | GND |

The UNO sketch uses `SoftwareSerial espSerial(2, 10)`. D2 receives commands; D10 is the transmit pin and is not connected in this project.

Do not connect a 5 V UNO output directly to an ESP8266 input.

See [docs/wiring.md](docs/wiring.md) for the wiring checklist.

## Software setup

### Arduino UNO

1. Open `firmware/arduino_uno/arduino_uno.ino`.
2. Install a V1-compatible Adafruit Motor Shield library that provides `AFMotor.h`.
3. Select Arduino Uno in Arduino IDE.
4. Upload the sketch.

### ESP8266 NodeMCU

1. Open `firmware/nodemcu/nodemcu.ino`.
2. Install ESP8266 board support in Arduino IDE.
3. Select your NodeMCU board.
4. Upload the sketch.

## Connecting to the car

1. Power the NodeMCU and UNO/motor shield.
2. Connect your phone or computer to:

   - Wi-Fi: `RobotCar`
   - Password: `robot123`

3. Open `http://192.168.4.1`.

## Controls

| Button | Command | Action |
|---|---|---|
| Up | F | Forward |
| Down | B | Backward |
| Left | L | Left |
| Right | R | Right |
| STOP | S | Release all motor outputs |

Each button sends a command when tapped. The current controller does not use press-and-hold operation.

**Security note:** The Wi-Fi credentials are visible in this public repository. Change the default password before using the car in a shared environment.

## Power and safety

- Check the ratings of the exact motors and shield before selecting a power supply.
- Do not power the motors through the UNO's 5 V pin.
- Disconnect power before changing wiring.
- Keep wheels clear of the floor during the first test.
- Keep hands and loose objects away from moving parts.
- Ask an experienced adult to check the power connections before testing.

## Troubleshooting

- **Wi-Fi not visible:** Check NodeMCU power.
- **Control page not opening:** Connect to `RobotCar` and visit `http://192.168.4.1`.
- **Car not moving:** Check TX-to-D2, common GND, motor power, and shield compatibility.
- **Wrong direction:** Power off and check motor orientation and wiring.
- **Upload failure:** Check board selection and COM port.

## References

- [ESP8266 Arduino Core](https://arduino-esp8266.readthedocs.io/en/stable/)
- [Adafruit Motor Shield V1 library](https://github.com/adafruit/Adafruit-Motor-Shield-library)
- [Adafruit V1 library installation](https://learn.adafruit.com/adafruit-motor-shield/library-install)
- [Arduino power supply guidance](https://support.arduino.cc/hc/en-us/articles/360018922259-What-power-supply-can-I-use-with-my-Arduino-board)
