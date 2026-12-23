**LOG 1 (12/14/2026): arduino day**

All 4 MG90s servos passed the sweep test
All 6 MG996R servos passed the sweep test

Rail voltage: 5.59V at rest, 5.30V minimum with one MG996R sweeping

Issues + Fixes: Short at terminal, flaky alligator clips

**LOG 2 (12/15/2026): esp day**

PROBLEM: Both MG90s & MG996R had choppy movement

-> not power: 5.6V measured

-> not MCU or usb cable: ESP32 didn't keep resetting

-> not wiring: large jumps (0->180) worked smoothly

CAUSE: Timer width was 10 instead of the stated 16, causing uneven steps

FIX: Manually set the timer width to 16

RESULT: A lot smoother than before but still rougher than the Arduino

MEASUREMENTS: 

-> PWM Freq: 50Hz

-> Duty/average-voltage readings unreliable on a multimeter (3–11% duty, 5–25 mV)

-> Signal high level (pin held HIGH): ESP32 3.30 V vs Arduino 4.58 V

^ LOOK INTO TESTING A LVL SHIFTER (74AHCT125)

**LOG 4 (12/17/2026): multiple servos in tandem**

PROBLEM: Servo movement caused by multiple servo motors blocking one another

FIX: Incremented each one in small degrees one by one to avoid using delay and opted for millis()

PROBLEM: ESP32Servo library broke when trying to use 2 servos at once

FIX: Had AI create code to drive the PWM hardware directly

Measured: 2x MG90s, 2x MG996R, voltage rail at 5.485 V (0.105 V sag)

**LOG 5 (12/23/2026): shoulder joint**

PROBLEM: All joints acted as independent servos, rather than actual joints

FIX: Lock 2 servos to one another with one of them being the mirrored version to better simulate an actual joint.

Notes: Tested w/ 4 MG996R on breadboard: J2 (shoulder) sweeps A1/A2 in lockstep (30/150, 0,180) while keeping J1 & J3 independent of everything. Trim will be 0 until arm is fully assembled