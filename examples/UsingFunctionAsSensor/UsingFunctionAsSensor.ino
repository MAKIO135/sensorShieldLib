/*
 SensorShieldlib
 Lionel Radisson - @Makio135
 ***************************

 Example for using Function as Sensor
 ************************************
 void SensorShield::addFunctionSensor( String sensorID, int( *custFunction )() );
 void SensorShield::addFunctionSensor( String sensorID, float( *custFunction )() );

 .you can use a function as a sensor
 .the function must return a float or an int
*/

#include <sensorShieldLib.h>

SensorShield board;

int secondsPassed() {
  return millis() / 1000 ;
}

void setup() {
  board.init();
  board.addFunctionSensor("seconds", secondsPassed);
}

void loop() {
  board.update(); // {"seconds":15}
}