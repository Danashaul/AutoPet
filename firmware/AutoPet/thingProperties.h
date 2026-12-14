#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include <Arduino_NetworkConfigurator.h>
#include "configuratorAgents/agents/BLEAgent.h"
#include "configuratorAgents/agents/SerialAgent.h"
void onFeedScheduleChange();
void onManualFeedChange();

String last_Fed;
String message_log;
int food_level;
CloudSchedule feed_schedule;
bool manual_feed;
bool status_light;

KVStore kvStore;
BLEAgentClass BLEAgent;
SerialAgentClass SerialAgent;
WiFiConnectionHandler ArduinoIoTPreferredConnection;
NetworkConfiguratorClass NetworkConfigurator(ArduinoIoTPreferredConnection);

void initProperties(){
  NetworkConfigurator.addAgent(BLEAgent);
  NetworkConfigurator.addAgent(SerialAgent);
  NetworkConfigurator.setStorage(kvStore);
  // For changing the default reset pin uncomment and set your preferred pin. Use DISABLE_PIN for disabling the reset procedure.
  //NetworkConfigurator.setReconfigurePin(your_pin);
  ArduinoCloud.setConfigurator(NetworkConfigurator);

  ArduinoCloud.addProperty(last_Fed, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(message_log, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(food_level, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(feed_schedule, READWRITE, ON_CHANGE, onFeedScheduleChange);
  ArduinoCloud.addProperty(manual_feed, READWRITE, ON_CHANGE, onManualFeedChange);
  ArduinoCloud.addProperty(status_light, READ, ON_CHANGE, NULL);

}
