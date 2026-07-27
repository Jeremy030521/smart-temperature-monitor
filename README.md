# Smart Temperature Monitoring and Data Logging System

**Author:** GUANYU WANG

An Arduino-based temperature monitoring and data logging system built with a TMP36 sensor, LCD display, LED indicators, buzzer alert, EEPROM storage, and Serial Monitor CSV output.

## Features

- Reads temperature from a TMP36 analogue temperature sensor
- Converts ADC readings into Celsius values
- Displays live temperature and system status on a 16x2 LCD
- Uses green/red LED indicators for NORMAL and HIGH states
- Activates a buzzer when high temperature persists
- Reduces false alarms with averaging and two-reading debounce logic
- Stores readings in EEPROM and streams CSV logs over Serial Monitor

## Hardware

| Component | Connection / Pin | Purpose |
| --- | --- | --- |
| Arduino Uno R3 | A0; digital pins 2-5, 8-12; 5 V; GND | Main controller, ADC input, output control, Serial Monitor, EEPROM logging |
| TMP36 temperature sensor | Signal to A0; +Vs to 5 V; GND to GND | Measures temperature through analogue voltage output |
| LCD 16x2 | RS-12, E-11, D4-5, D5-4, D6-3, D7-2 | Displays live temperature and NORMAL/HIGH status |
| Potentiometer | Ends to 5 V and GND; wiper to LCD V0 | Adjusts LCD contrast |
| Red LED | Digital pin 8 through 220-ohm resistor | Visual warning during HIGH status |
| Green LED | Digital pin 9 through 220-ohm resistor | Visual indicator during NORMAL status |
| Piezo buzzer | Digital pin 10 and GND | Audio warning during HIGH status |
| 220-ohm resistors | LED/backlight current-limiting paths | Protects output components by limiting current |

## Circuit

The circuit separates sensing, display, alerting, and logging so each subsystem can be tested independently. The TMP36 output is connected to `A0`, the LCD runs in 4-bit mode, and the alarm output uses a red LED plus buzzer.

![Circuit and Serial Output](assets/figure-6.png)

| Subsystem | Component Pin / Line | Arduino / Circuit Connection | Purpose |
| --- | --- | --- | --- |
| Sensor input | TMP36 +Vs | Arduino 5 V | Powers the temperature sensor |
| Sensor input | TMP36 GND | Arduino GND | Completes the sensor circuit ground |
| Sensor input | TMP36 Vout | Arduino A0 | Sends analogue temperature voltage for ADC conversion |
| LCD display | LCD RS | Arduino digital pin 12 | Register-select control line |
| LCD display | LCD E | Arduino digital pin 11 | Enable control line |
| LCD display | LCD D4 | Arduino digital pin 5 | LCD data line |
| LCD display | LCD D5 | Arduino digital pin 4 | LCD data line |
| LCD display | LCD D6 | Arduino digital pin 3 | LCD data line |
| LCD display | LCD D7 | Arduino digital pin 2 | LCD data line |
| LCD contrast | Potentiometer wiper | LCD V0 | Adjusts LCD contrast |
| Normal indicator | Green LED | Arduino digital pin 9 with 220-ohm resistor | Turns on during NORMAL status |
| High alert | Red LED | Arduino digital pin 8 with 220-ohm resistor | Turns on during HIGH status |
| High alert | Piezo buzzer | Arduino digital pin 10 and GND | Sounds when the status is HIGH |
| Shared reference | Output return paths | Arduino GND | Common ground for LEDs, buzzer, LCD, and sensor |

## How It Works

The Arduino samples the TMP36 every two seconds. Each cycle averages 10 analogue readings, converts the averaged ADC value into voltage, and applies the TMP36 conversion formula:

```text
temperature = (voltage - 0.5) * 100.0
```

The alarm only switches to HIGH after two consecutive readings at or above `30.0 C`. This debounce rule prevents one sudden slider movement or noisy reading from triggering a false alarm.

## How to Run

1. Recreate the circuit in Tinkercad or on physical Arduino hardware.
2. Open `src/temperature_monitor.ino` in the Arduino IDE or Tinkercad code editor.
3. Start the simulation or upload the sketch to the board.
4. Open Serial Monitor at `9600` baud.
5. Adjust the TMP36 input and watch the LCD, LEDs, buzzer, EEPROM address, and CSV output.

## Test Scenarios

| Test ID | Scenario | Procedure | Expected Result |
| --- | --- | --- | --- |
| T1 | Normal low temperature | Hold around 20-22 C for at least 10 seconds | Green LED on, alarm inactive, LCD shows NORMAL, CSV logs every 2 seconds |
| T2 | Gradual warm-up | Raise from 22 C toward 28-29 C | Status remains NORMAL with no false trigger near the threshold |
| T3 | Threshold crossing | Push past 30 C and hold 31-32 C for two consecutive readings | Second high reading activates red LED, buzzer, and HIGH LCD status |
| T4 | Sustained high temperature | Hold around 33-35 C for 15-20 seconds | Alarm remains active and CSV records keep logging HIGH |
| T5 | Cool-down recovery | Lower from 35 C back below 25 C | Red LED and buzzer stop, green LED resumes, LCD returns to NORMAL |

## Results

### Gradual Warm-Up

![Gradual warm-up below threshold](assets/figure-5.png)

### Threshold Crossing

![High-temperature threshold crossing](assets/figure-4.png)

### Sustained High Temperature

![Sustained high-temperature records](assets/figure-3.png)

### Cool-Down Recovery

![Cool-down recovery](assets/figure-2.png)

## Project Structure

```text
.
├── README.md
├── assets/
│   ├── figure-2.png
│   ├── figure-3.png
│   ├── figure-4.png
│   ├── figure-5.png
│   └── figure-6.png
└── src/
    └── temperature_monitor.ino
```

## References

- Analog Devices. TMP35/TMP36/TMP37 low voltage temperature sensors. https://www.analog.com/media/en/technical-documentation/data-sheets/TMP35_36_37.pdf
- Arduino UNO R3 documentation. https://docs.arduino.cc/hardware/uno-rev3/
- Arduino `analogRead()` reference. https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/
- Arduino EEPROM guide. https://docs.arduino.cc/learn/programming/eeprom-guide/
- Arduino LiquidCrystal library. https://docs.arduino.cc/libraries/liquidcrystal/
- Tinkercad Circuits. https://www.tinkercad.com/circuits
