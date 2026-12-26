#include "RoomBuilder.h"
#include <DHT.h>
#include "AlarmRule.h"
#include "DigitalOutput.h"
#include "FanRule.h"
#include "HumiditySensor.h"
#include "LightRule.h"
#include "LightSensor.h"
#include "OledDisplay.h"
#include "PwmLed.h"
#include "SerialLink.h"
#include "SmokeRule.h"
#include "SmokeSensor.h"
#include "TempLedRule.h"
#include "TemperatureSensor.h"
#include "UltrasonicMotionSensor.h"
#include "WifiLink.h"
void buildRoom(Station& st) {
  auto dht = std::make_shared<DHT>(4, DHT11);
  dht->begin();
  Sensor& temp = st.add(std::unique_ptr<Sensor>(new TemperatureSensor(dht)));
  st.add(std::unique_ptr<Sensor>(new HumiditySensor(dht)));
  // Calibrate: put your raw ADC readings for dark and bright here.
  Sensor& light = st.add(std::unique_ptr<Sensor>(new LightSensor(35, 4095, 0)));
  Sensor& motion = st.add(std::unique_ptr<Sensor>(new UltrasonicMotionSensor(16, 34, 100)));

  Actuator& lamp = st.add(std::unique_ptr<Actuator>(new PwmLed("lamp", 25)));
  Actuator& fan = st.add(std::unique_ptr<Actuator>(new DigitalOutput("fan", 27, false)));
  // Change false to true if your buzzer module sounds when the pin is LOW.
  Actuator& alarm = st.add(std::unique_ptr<Actuator>(new DigitalOutput("alarm", 23, false, 60000UL)));

  st.add(std::unique_ptr<Rule>(new LightRule(motion, light, lamp, st.clock())));
  st.add(std::unique_ptr<Rule>(new FanRule(temp, fan)));
  st.add(std::unique_ptr<Rule>(new AlarmRule(temp, alarm)));

  // Extra devices (not in the Smart Room brief)
  Actuator& led2 = st.add(std::unique_ptr<Actuator>(new DigitalOutput("led2", 18, false)));
  st.add(std::unique_ptr<Rule>(new TempLedRule(temp, led2)));
  Actuator& led3 = st.add(std::unique_ptr<Actuator>(new DigitalOutput("led3", 19, false)));
  Actuator& buzzer2 = st.add(std::unique_ptr<Actuator>(new DigitalOutput("buzzer2", 26, false)));

  Sensor& smoke = st.add(std::unique_ptr<Sensor>(new SmokeSensor(36)));
  // 1500 is the smoke limit: tune it from the readings in clean air.
  st.add(std::unique_ptr<Rule>(new SmokeRule(smoke, buzzer2, led3, 1500)));

  st.add(std::unique_ptr<Actuator>(new DigitalOutput("led4", 32, false)));
  st.add(std::unique_ptr<CommLink>(new SerialLink()));
  st.add(std::unique_ptr<CommLink>(new OledDisplay()));
  st.add(std::unique_ptr<CommLink>(new WifiLink("SmartRoom", "room12345")));
}
