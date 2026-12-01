# Automatic Solar Panel Cleaning System

Wi-Fi-controlled solar panel cleaning robot using an ESP8266 NodeMCU, L298N motor driver, BO motors and a relay-controlled DC water pump.

## Features

- ESP8266 creates its own Wi-Fi access point.
- Mobile-friendly control page hosted by the ESP8266.
- Manual forward, backward, left and right controls.
- Separate pump ON/OFF controls.
- Automatic cleaning mode with timed forward/reverse movement.
- STOP ALL command stops motors and pump.
- Status page shows movement, pump and cycle state.

## Hardware assumed

- ESP8266 NodeMCU development board
- L298N dual H-bridge motor driver
- Two BO motors or two motor groups
- DC water pump
- 1-channel relay module suitable for the pump voltage/current
- Suitable separate motor/pump power supplies
- Common ground between NodeMCU and motor-driver logic supply where required

## Pin mapping

| NodeMCU | ESP8266 GPIO | Connect to |
|---|---:|---|
| D1 | GPIO5 | L298N IN1 |
| D2 | GPIO4 | L298N IN2 |
| D5 | GPIO14 | L298N IN3 |
| D6 | GPIO12 | L298N IN4 |
| D7 | GPIO13 | Relay IN |

Keep the L298N ENA and ENB jumpers fitted for full-speed operation. If you remove the jumpers to use PWM speed control, the sketch must be changed and the enable pins wired accordingly.

## Wiring notes

1. Connect the left motor group to L298N OUT1/OUT2.
2. Connect the right motor group to L298N OUT3/OUT4.
3. Connect NodeMCU D1/D2/D5/D6 to L298N IN1/IN2/IN3/IN4.
4. Connect the relay input to NodeMCU D7.
5. Power motors from a motor supply connected to the L298N motor supply input; do not power motors from the NodeMCU 3.3 V pin.
6. Power the pump from a supply matching the pump rating, routed through the relay contacts (COM and NO for normally-off operation).
7. Use a suitable regulated supply for the NodeMCU. Join grounds where required by the driver/relay input circuit.
8. Check the relay module's input logic and set `RELAY_ACTIVE_LOW` in the sketch accordingly.

**Electrical safety:** Disconnect power while wiring. Never connect the pump or motor supply directly to an ESP8266 GPIO. Verify relay contact ratings, motor-driver current limits, polarity and supply voltage before use. Keep water away from exposed electronics. Use a fuse and enclosure.

## Arduino IDE setup

1. Install Arduino IDE.
2. In Preferences, add this ESP8266 board package URL:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Open Boards Manager and install **esp8266 by ESP8266 Community**.
4. Select **Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)**.
5. Select the correct COM port.
6. Open `code/solar_cleaning_robot.ino` and upload it.
7. Open Serial Monitor at 115200 baud.

## Phone control

1. Power the robot.
2. Connect your phone to Wi-Fi network `SolarCleaner`.
3. Password: `cleanpanel123`
4. Open `http://192.168.4.1` in your phone browser.
5. Use the buttons. Press **STOP ALL** to stop the robot and pump.

Change the AP name/password in the sketch before public demonstrations.

## Calibration and limitations

- `LEG_TIME_MS` controls how long the robot travels before reversing.
- `CLEANING_TIME_MS` controls the total automatic cycle duration.
- Begin with the robot wheels lifted and test motor directions.
- If one motor runs opposite to the other, swap that motor's two output wires or invert its direction logic.
- Timed reversal is an approximation. The report mentions sensors/timers but does not identify an actual limit-switch model or wiring. This sketch does not detect physical panel edges. Do not run it unattended on a real panel or roof.
- Add normally-closed limit switches at both travel ends, emergency-stop hardware and suitable mechanical protection before unattended operation.
- The sketch controls movement and the relay pump only. It does not implement solar voltage measurement, battery charging, inverter control, a 200 W AC output, scheduled RTC operation or cloud notifications; those require additional specified hardware and code.

## GitHub upload

Create a new public or private repository on GitHub, for example `automatic-solar-panel-cleaning-system`.

Then from this project folder:

```bash
git init
git add .
git commit -m "Add ESP8266 solar panel cleaning robot control code"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/automatic-solar-panel-cleaning-system.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username. Alternatively, use GitHub's **Add file → Upload files** page and upload the extracted project folder contents.

## Project structure

```text
Automatic-Solar-Panel-Cleaning-System/
├── README.md
├── code/
│   └── solar_cleaning_robot.ino
├── circuit/
├── documentation/
│   └── project_details.md
└── images/
```

## Project Gallery

The following photographs show the development and implementation of the Automatic Solar Panel Cleaning System.

![Project Photo 1](images/IMG_5743.jpeg)

![Project Photo 2](images/IMG_5744.jpeg)

![Project Photo 3](images/IMG_5745.jpeg)

![Project Photo 4](images/IMG_5746.jpeg)

![Project Photo 5](images/IMG_5747.jpeg)

![Project Photo 6](images/IMG_5748.jpeg)

![Project Photo 7](images/IMG_5749.jpeg)

![Project Photo 8](images/IMG_5750.jpeg)

![Project Photo 9](images/IMG_5751.jpeg)

![Project Photo 10](images/IMG_5752.jpeg)

![Project Photo 11](images/IMG_5753.jpeg)

![Project Photo 12](images/IMG_5754.jpeg)

![Project Photo 13](images/IMG_5755.jpeg)

![Project Photo 14](images/IMG_5756.jpeg)

![Project Photo 15](images/IMG_5757.jpeg)


## Hardware Connections

The ESP8266 NodeMCU acts as the main controller of the solar panel cleaning robot.

| Component | ESP8266 NodeMCU Pin |
|---|---|
| L298N IN1 | D1 |
| L298N IN2 | D2 |
| L298N IN3 | D5 |
| L298N IN4 | D6 |
| Pump Relay IN | D7 |

### Motor Driver Connections

- Connect the two BO motors to the L298N motor output terminals.
- Keep ENA and ENB jumpers fitted for full-speed operation.
- Connect the motor driver's control inputs to the corresponding NodeMCU pins listed above.

### Water Pump Connections

- The water pump is controlled through a relay module.
- Connect the relay input to D7.
- Use a suitable external power supply for the pump.

### Power Supply

- Use suitable external supplies for the motors and water pump.
- Ensure the required common ground connections are made.
- Do not power motors or the pump directly from the ESP8266 GPIO pins.

