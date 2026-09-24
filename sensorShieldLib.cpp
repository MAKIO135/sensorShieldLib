#include "Arduino.h"
#include "HardwareSerial.h"
#include "sensorShieldLib.h"

SensorShield::SensorShield(){}

/////////////////////////////////////////////////////////////////////
void SensorShield::init() {
	// default SensorShieldStream to Serial, 9600 baudrate
	Serial.begin(9600);
	init(Serial);
}

void SensorShield::init(Stream &stream) {
	SensorShieldStream = &stream;
	initValues();
}

void SensorShield::initValues() {
	nbSensors = 0;
	indicatorLedPin = NULL;
	turnLightOn = false;
}

/////////////////////////////////////////////////////////////////////
void SensorShield::addDigitalSensor(String sensorID, int pin) {
	addDigitalSensor(sensorID, pin, INPUT);
}

void SensorShield::addDigitalSensor(String sensorID, int pin, int pinmode) {
	sensors[nbSensors].sensorID = sensorID;
	sensors[nbSensors].pin = pin;
	sensors[nbSensors].value = 0;
	sensors[nbSensors].fValue = 0;
	sensors[nbSensors].sensitivity = 1;
	sensors[nbSensors].type = SIMPLE;
	sensors[nbSensors].isDigital = true;
	
	if(pinmode == INPUT_PULLUP) sensors[nbSensors].invertValue = true;
	else sensors[nbSensors].invertValue = false;
	pinMode(pin, pinmode);

	nbSensors++;
}

void SensorShield::addAnalogSensor(String sensorID, int pin) {
	sensors[nbSensors].sensorID = sensorID;
	sensors[nbSensors].pin = pin;
	sensors[nbSensors].value = 0;
	sensors[nbSensors].fValue = 0;
	sensors[nbSensors].sensitivity = 1;
	sensors[nbSensors].type = SIMPLE;
	sensors[nbSensors].isDigital = false;
	sensors[nbSensors].invertValue = false;
	sensors[nbSensors].min = 0;
	sensors[nbSensors].max = 0;

	nbSensors++;
}

/////////////////////////////////////////////////////////////////////
void SensorShield::addFunctionSensor(String sensorID, int(*custFunction)()) {
	sensors[nbSensors].sensorID = sensorID;
	sensors[nbSensors].value = 0;
	sensors[nbSensors].sensitivity = 1;
	sensors[nbSensors].type = INT_FUNCTION;
	sensors[nbSensors].customSensorInt = custFunction;
	nbSensors++;
}

void SensorShield::addFunctionSensor(String sensorID, float(*custFunction)()) {
	sensors[nbSensors].sensorID = sensorID;
	sensors[nbSensors].fValue = 0;
	sensors[nbSensors].sensitivity = 1;
	sensors[nbSensors].type = FLOAT_FUNCTION;
	sensors[nbSensors].customSensorFloat = custFunction;
	nbSensors++;
}

/////////////////////////////////////////////////////////////////////
void SensorShield::setSensorSensitivity(String sensorID, float _sensitivity) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			sensors[i].sensitivity = _sensitivity;
			return;
		}
	}
}

/////////////////////////////////////////////////////////////////////
void SensorShield::setSensorLimits(String sensorID, int min, int max) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			sensors[i].min = min;
			sensors[i].max = max;
			return;
		}
	}
}

/////////////////////////////////////////////////////////////////////
void SensorShield::setSensorProcess(String sensorID, int(*custFunction)(int)) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			sensors[i].type = INT_PROCESS_VALUE;
			sensors[i].customInt = custFunction;
			return;
		}
	}
}

void SensorShield::setSensorProcess(String sensorID, float(*custFunction)(int)) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			sensors[i].type = FLOAT_PROCESS_VALUE;
			sensors[i].customFloat = custFunction;
			return;
		}
	}
}

/////////////////////////////////////////////////////////////////////
void SensorShield::emitLightOnChange(int ledPin) {
	indicatorLedPin = ledPin;
	pinMode(indicatorLedPin, OUTPUT);
	turnLightOn = true;
	lightup();
}

void SensorShield::emitLightOnChange(bool _turnLightOn) {
	turnLightOn = _turnLightOn;
}

void SensorShield::lightup() {
	digitalWrite(indicatorLedPin, HIGH);
	delay(50);
	digitalWrite(indicatorLedPin, LOW);
}

/////////////////////////////////////////////////////////////////////
void SensorShield::update(bool printJSON) {
	hasNewValue = false;
	int tmpValue;
	float fTmpValue;

	for (int i = 0; i < nbSensors; ++i) {
		switch(sensors[i].type){
			case SIMPLE :
				if(sensors[i].isDigital == true) {
					if(sensors[i].invertValue == true) {
						tmpValue = 1 - digitalRead(sensors[i].pin);
					}
					else {
						tmpValue = digitalRead(sensors[i].pin);
					}

					if(abs(sensors[i].value - tmpValue) >= sensors[i].sensitivity) {
						sensors[i].value = tmpValue;
						hasNewValue = true;
					}
				}
				else {
					tmpValue = analogRead(sensors[i].pin);

					if(abs(sensors[i].value - tmpValue) >= sensors[i].sensitivity) {
						sensors[i].value = tmpValue;
						
						if(sensors[i].min == sensors[i].max) {
							hasNewValue = true;
						}
						else if(sensors[i].value >= sensors[i].min && sensors[i].value <= sensors[i].max) {
							hasNewValue = true;
						}
					}
				}
				break;

			case INT_PROCESS_VALUE :
				if(sensors[i].isDigital == true) {
					tmpValue = digitalRead(sensors[i].pin);
					tmpValue = (*(sensors[i].customInt))(tmpValue);

					if(abs(sensors[i].value - tmpValue) >= sensors[i].sensitivity) {
						sensors[i].value = tmpValue;
						hasNewValue = true;
					}
				}
				else {
					tmpValue = analogRead(sensors[i].pin);
					tmpValue = (*(sensors[i].customInt))(tmpValue);

					if(abs(sensors[i].value - tmpValue) >= sensors[i].sensitivity) {
						sensors[i].value = tmpValue;
						
						if(sensors[i].value >= sensors[i].min && sensors[i].value <= sensors[i].max) {
							hasNewValue = true;
						}
					}
				}
				break;

			case FLOAT_PROCESS_VALUE :
				if(sensors[i].isDigital == true) {
					tmpValue = digitalRead(sensors[i].pin);
					fTmpValue = (*(sensors[i].customFloat))(tmpValue);

					if(abs(sensors[i].fValue - fTmpValue) >= sensors[i].sensitivity) {
						sensors[i].fValue = fTmpValue;
						hasNewValue = true;
					}
				}
				else {
					tmpValue = analogRead(sensors[i].pin);
					fTmpValue = (*(sensors[i].customFloat))(tmpValue);

					if(abs(sensors[i].fValue - fTmpValue) >= sensors[i].sensitivity) {
						sensors[i].fValue = fTmpValue;
						
						if(sensors[i].fValue >= sensors[i].min && sensors[i].fValue <= sensors[i].max) {
							hasNewValue = true;
						}
					}
				}
				break;

			case INT_FUNCTION :
				tmpValue = (*(sensors[i].customSensorInt))();

				if(abs(sensors[i].value - tmpValue) >= sensors[i].sensitivity) {
					sensors[i].value = tmpValue;
					
					hasNewValue = true;
				}
				break;

			case FLOAT_FUNCTION :
				fTmpValue = (*(sensors[i].customSensorFloat))() ;

				if(abs(sensors[i].fValue - fTmpValue) >= sensors[i].sensitivity) {
					sensors[i].fValue = fTmpValue;
					
					hasNewValue = true;
				}
				break;
		}
	}
	
	if(hasNewValue) {
		createJSON();
		if(printJSON) sendJSON();
	}
}
void SensorShield::update() {
	update(true);
}

void SensorShield::createJSON() {
	JSONMessage = "{";
	for (int i = 0; i < nbSensors; ++i) {
		if(i != 0) JSONMessage += ",";
		
		JSONMessage += "\"" + sensors[i].sensorID + "\":";

		if(sensors[i].type == 0
			|| sensors[i].type == 1
			|| sensors[i].type == 3){
			JSONMessage += String(sensors[i].value);
		}
		else if(sensors[i].type == 2
			|| sensors[i].type == 4){
			JSONMessage += String(sensors[i].fValue);
		}
	}
	JSONMessage += "}";
}

void SensorShield::sendJSON() {
	SensorShieldStream->println(JSONMessage);

	if(turnLightOn && indicatorLedPin != NULL) lightup();
}

/////////////////////////////////////////////////////////////////////
int SensorShield::getSensorValue(String sensorID) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			return sensors[i].value;
		}
	}
}
float SensorShield::getSensorFValue(String sensorID) {
	for (int i = 0; i < nbSensors; ++i) {
		if(sensors[i].sensorID == sensorID) {
			return sensors[i].fValue;
		}
	}
}
