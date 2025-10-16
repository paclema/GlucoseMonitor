# Glucose Monitor
# =================

A simple glucose monitor using an ESP8266 (Wemos D1 Mini) and a MAX30102 sensor.

The sensor in amazon:
https://www.amazon.de/dp/B09M87934Q

Solder the jumper pad on the back side to use 3v3 on LED

Tutorial for the sensor:
https://lastminuteengineers.com/max30102-pulse-oximeter-heart-rate-sensor-arduino-tutorial/

## Progress so far:

It is not even close to a working glucose monitor, the sensor is not able to measure stable values for heart rate or SpO2 yet, wich makes it impossible to estimate any glucose values.

## Libraries tested:

- [MAX30105 by SparkFun](https://github.com/sparkfun/SparkFun_MAX3010x_Sensor_Library)
 -> not really smooth results
- [MAX3010x-Sensor-Library](https://github.com/devxplained/MAX3010x-Sensor-Library) -> improved filters
- [Arduino-MAX30100](https://github.com/oxullo/Arduino-MAX30100) -> �Initializing pulse oximeter..FAILED!

## Other references:

- https://github.com/eminemirhansener/Arduino-Based-Non-Invasive-Glucometer
- https://github.com/Nirvan98/non-invasive-glucometer/tree/main
- https://ijece.iaescore.com/index.php/IJECE/article/view/20527/13686