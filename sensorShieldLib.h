/*
  sensorShieldLib.h - Library for communicating sensors values in JSON.
  Created by Lionel Radisson @Makio135, February, 2015.
  Released into the public domain.
*/
#pragma once

#include "Arduino.h"

#define MAX_NUMBER_OF_SENSORS 30

enum SensorType {
	SIMPLE, // simple analog/digital sensor
	INT_PROCESS_VALUE, // sensor with an integer process function 
	FLOAT_PROCESS_VALUE, // sensor with a float process function 
	INT_FUNCTION, // integer function working as sensor
	FLOAT_FUNCTION // float function working as sensor
};

struct sensorStruct {
	String sensorID;
	int pin;
	bool isDigital;
	bool invertValue;
	float sensitivity;
	int value;
	float fValue;
	int min;
	int max;
	SensorType type;
	int (*customInt)(int);
	float (*customFloat)(int);
	int (*customSensorInt)();
	float (*customSensorFloat)();
};

class SensorShield {
	public:
		SensorShield();

		void init();
		void init(Stream &stream);
		void addDigitalSensor(String sensorID, int pin);
		void addDigitalSensor(String sensorID, int pin, int mode);
		void addAnalogSensor(String sensorID, int pin);
		void addFunctionSensor(String sensorID, int(*custFunction)());
		void addFunctionSensor(String sensorID, float(*custFunction)());
		void setSensorSensitivity(String sensorID, float sensitivity);
		void setSensorLimits(String sensorID, int min, int max);
		void setSensorProcess(String sensorID, int(*custFunction)(int));
		void setSensorProcess(String sensorID, float(*custFunction)(int));
		void emitLightOnChange(int ledPin);
		void emitLightOnChange(bool turnLightOn);
		void update();
		void update(bool printJSON);

		int getSensorValue(String sensorID);
		float getSensorFValue(String sensorID);
		bool hasNewValue;
		String JSONMessage;

	private:
		Stream * SensorShieldStream;
		
		int nbSensors;
		int indicatorLedPin;
		bool turnLightOn;

		sensorStruct sensors[MAX_NUMBER_OF_SENSORS];

		void initValues();
		void lightup();
		void createJSON();
		void sendJSON();
};