Parking Distance Alert (Level 1 – Embedded Systems & IoT)

An ultrasonic sensor measures distance and a buzzer beeps faster as an object gets closer, like a car's parking sensor.

Tinkercad Simulation: https://www.tinkercad.com/things/cTWPCSycOzQ-parking-distance-simple-circuit?sharecode=IxBG_xTLZoQp1Apt_vecXWUB2dKQiDpd8dZ9nLkAcxs

What it does
Sensor: HC-SR04 ultrasonic distance sensor (TRIG → D7, ECHO → D6).
Interval: distance is measured every 60 ms (the HC-SR04 needs about 60 ms between pings), using millis() instead of delay().
Output: buzzer on D8, driven with tone().
Distance	Buzzer
> 100 cm or no echo	Silent
100 → 10 cm	Short beeps, from one every 600 ms down to one every 80 ms
≤ 10 cm	Continuous tone
Debug: distance is printed over Serial at 9600 baud.
Wiring

Wiring diagram

HC-SR04 / Buzzer	Arduino Uno
HC-SR04    VCC	     5V
HC-SR04    GND	    GND
HC-SR04    TRIG	     D7
HC-SR04    ECHO	     D6
Buzzer      +	       D8
Buzzer      –	      GND


How to run
Open the Tinkercad link above (or build the circuit from the wiring table in Tinkercad Circuits with an Arduino Uno R3, an ultrasonic distance sensor and a piezo buzzer).
Open the Code panel, switch to Text, and paste the contents of parking_distance_alert.ino.
Click Start Simulation, then click the ultrasonic sensor and move the object closer and farther away.
Open the Serial Monitor to see distance readings and listen for the beep rate changing.

To run on real hardware, wire the same pins, upload parking_distance_alert.ino from Arduino IDE (board: Arduino Uno), and open Serial Monitor at 9600 baud.

Decisions
60 ms interval: shorter intervals can pick up echoes from the previous ping.
Echo timeout of 30 ms: limits range to about 5 m and stops pulseIn() from blocking for too long when nothing is in front of the sensor.
Non-blocking beeps: tone(pin, freq, duration) plus millis() timing means the buzzer never freezes sensor reads.
Linear mapping from distance to beep period: simple, predictable, and easy to tune with the constants at the top of the file.
Silent beyond 100 cm: a parking aid should stay quiet until an object is relevant.



parking_distance_alert.ino – Arduino code
docs/wiring.svg – wiring diagram
docs/tinkercad-circuit.png – screenshot of the Tinkercad circuit


