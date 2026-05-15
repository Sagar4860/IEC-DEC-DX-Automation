//dara_models.h

#ifndef DATA_MODELS_H
#define DATA_MODELS_H

struct SensorNode {
  float temperature = 0.0;
  float humidity = 0.0;
  bool valid = false;
};

struct PowerData {
  float voltage = 0.0;
  float current = 0.0;
  float power = 0.0;
  float energy = 0.0;
  bool valid = false;
};

struct WaterData {
  float distance_cm = 0.0;
  float level_percent = 0.0;
  bool valid = false;
};

struct PredictionData {
  float predicted_temp = 0.0;
  float predicted_rh = 0.0;
  bool valid = false;
};

struct SystemReadings {
  SensorNode ambient;
  SensorNode after_iec;
  SensorNode after_dec;
  SensorNode after_dx;

  PowerData power;
  WaterData water;
  PredictionData prediction;
  float pressure = 0.0;
  float altitude = 0.0;
  bool pressure_valid = false;

  unsigned long timestamp = 0;
};

extern SystemReadings readings;

#endif