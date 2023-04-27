/**
 * Marker Positions Library
 *
 * Functions to get the crawler coordinates from the camera over MQTT
 *
 * Authors: Vipul Deshpande
 * Last Updated: 2022-04-06
 */

#include <Arduino.h>
#include <markerpos.h>
#include <MQTTClient.h>  // S.a.: https://github.com/knolleary/pubsubclient

const char *MarkerPos::TOPIC_ROVERPOS = "embsys/crawlerlab/rover";
const char *MarkerPos::TOPIC_TARGETPOS = "embsys/crawlerlab/target";
// const char *MarkerPos::TOPIC_ROVERPOS = "crawlerlab/eliteUnicorn/rover";
// const char *MarkerPos::TOPIC_TARGETPOS = "crawlerlab/eliteUnicorn/target";

StaticJsonDocument<MarkerPos::MAX_MSG_SIZE> MarkerPos::_doc;
float MarkerPos::_xTarget = 0.0F;
float MarkerPos::_yTarget = 0.0F;
float MarkerPos::_xRover = 0.0F;
float MarkerPos::_yRover = 0.0F;
double MarkerPos::_angle = 0.0;
uint_least16_t MarkerPos::_idRover;
uint32_t MarkerPos::_tsTarget;
uint32_t MarkerPos::_tsRover;

void MarkerPos::callback(char *topic, uint8_t *payload, unsigned int length)
{
  // Create zero terminated string from binary payload.  General message size
  // at version 2022-04-06 was less than 64.  Do not let the msg buffer
  // overrun.
  if ((length > MAX_MSG_SIZE) || (topic == NULL) || (payload == NULL))
  {
    // Prevent buffer overrun
    invalidate_records();
    Serial.println(F("\n MarkerPos::callback: Oops\nOut of bounce message rejected"));
    return;
  }
  char json_msg[length + 1];
  memcpy(json_msg, payload, length);
  json_msg[length] = '\0';

  // Extraction of JSON data
  if (strcmp(topic, TOPIC_ROVERPOS) == 0)
  {
    // Record example: {"object": "rover", "id": 5, "x": 245, "y": 351, "angle": 321}
    deserializeJson(_doc, json_msg);
    // Value of object must be 'rover'
    const char *object = _doc["object"];
    if (strcmp(object, "rover") != 0)
    {
      invalidate_rover_record();
      Serial.println(F("\n MarkerPos::callback: Oops\nIllegal rover record received"));
    }
    _idRover = _doc["id"];
    _xRover = _doc["x"];
    _yRover = _doc["y"];
    _angle = _doc["angle"];
    _tsRover = ESP.getCycleCount();
    _doc.clear();
    Serial.printf("rover: (%u: %.1f, %.1f, %.1f)\n", _idRover, _xRover, _yRover, _angle);
  }
  else if (strcmp(topic, TOPIC_TARGETPOS) == 0)
  {
    // Record example: {"object": "target", "x": 405, "y": 293}
    deserializeJson(_doc, json_msg);
    // Value of object must be 'target'
    const char *object = _doc["object"];
    if (strcmp(object, "target") != 0)
    {
      invalidate_target_record();
      Serial.println(F("\n MarkerPos::callback: Oops\nIllegal target record received"));
    }
    _xTarget = _doc["x"];
    _yTarget = _doc["y"];
    _tsTarget = ESP.getCycleCount();
    _doc.clear();
    Serial.printf("target: (%.1f, %.1f)\n", _xTarget, _yTarget);
  }
}

void MarkerPos::invalidate_records()
{
  invalidate_rover_record();
  invalidate_target_record();
}

void MarkerPos::invalidate_rover_record()
{
  _xRover = _yRover = 0.0F;
  _angle = 0.0;
  _idRover = 0;
  _tsRover = 0;
}

void MarkerPos::invalidate_target_record()
{
  _xTarget = _yTarget = 0.0F;
  _tsTarget = 0;
}

MarkerPos markerPos = MarkerPos();
