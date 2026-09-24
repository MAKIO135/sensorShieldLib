# SensorShieldLib  
Easily monitor sensors and communicate values in JSON on changes.
___
![SensorShield](SensorShield.jpg)

___
### Example:

![Example](examples/SensorShield101/SensorShieldLib.png)

```cpp
#include <sensorShieldLib.h>

SensorShield board;

void setup() {
	board.init(); // initialises and starts Serial

	board.addDigitalSensor("btn1", 2);
	board.addDigitalSensor("btn2", 8, INPUT_PULLUP);
	board.addAnalogSensor("pot1", A0);
}

void loop() {
	board.update();
}
```
On `board.update();`, the lib checks sensors values and if any changed from previous `loop`, outputs JSON on Serial 9600 bds: `{"btn1":1,"btn2":0,"pot1":768}`

___
### Features
- A SensorShield class:
```cpp
SensorShield board;
```
- Simple initialisation:
```cpp
board.init();
```
- Support initialisation with different Stream:
```cpp
Serial.begin(115200);
board.init(Serial);
```
```
- Easy digital/analog sensor attach:
```cpp
board.addDigitalSensor("btn1", 2);
board.addAnalogSensor("pot1", A0);
```
- Support INPUT\_PULLUP pinMode for digital sensors:
```cpp
board.addDigitalSensor("btn2", 8, INPUT_PULLUP);
```
- Use an int or float function as a sensor:
```cpp
int secondsPassed() {
	return millis() / 1000 ;
}
//...
board.addFunctionSensor("seconds", secondsPassed);
```
- Link a function with a sensor to compute its value instead of only reading its pin:
```cpp
float multBy2(int value) {
	return value * 2;
}
//...
board.addAnalogSensor("pot1", A0);
board.setSensorProcess("pot1", multBy2);
```
- Set minimun change needed on sensor value before updating its value and sending JSON:
```cpp
board.setSensorSensitivity("pot1", 10);
```
- Set limit values of interest for a particular sensor:
```cpp
board.setSensorLimits("pot1", 150, 850);
```
- Possibility to add a visual signal when sending JSON with a LED ...:
```cpp
board.emitLightOnChange(13);
```
- ... And to turn it ON/OFF if desired:
```cpp
board.emitLightOnChange(false);
```
- Reads all sensors on update and automatically send JSON on changes:
```cpp
void loop() {
	board.update();
}
```
- Public access to boolean `hasNewValue`:
```cpp
if(board.hasNewValue == true) { ...... }
```
- Public access to String `JSONMessage`:
```cpp
String s = board.JSONMessage;
```
