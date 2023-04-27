/**
 * @file markerpos.h
 * @author Vipul Deshpande
 * @brief ESP32 MQTT Library
 * @version 0.1
 * @date 2022-04-05
 *
 * @copyright Copyright (c) 2022
 *
 * Functions to get the crawler coordinates from the Camera over MQTT
 */

#pragma once

#include <ArduinoJson.h>
#include <cstdint>

class MarkerPos
{
public:
  static const char *TOPIC_ROVERPOS;
  static const char *TOPIC_TARGETPOS;

  static void callback(char *topic, uint8_t *payload, unsigned int length);

  MarkerPos() { ; }

  float xRover() const { return _xRover; }               /* Returns the x-coordinate of the crawler at a particular instant */
  float yRover() const { return _yRover; }               /* Returns the y-coordinate of the crawler at a particular instant */
  double getAngle() const { return _angle; }             /* Returns the orientation of the crawler-head wrt the reference axis */
  uint16_t idRover() const { return _idRover; }          /* Returns marker id of the crawler */
  float xTarget() const { return _xTarget; }             /* Returns the x-coordinate of the target to be reached */
  float yTarget() const { return _yTarget; }             /* Returns the y-coordinate of the target to be reached */
  uint32_t timestampRover() const { return _tsRover; }   /* Returns cycle count timestamp of last crawler subscription */
  uint32_t timestampTarget() const { return _tsTarget; } /* Returns cycle count timestamp of last target subscription */

protected:
  static constexpr uint8_t MAX_MSG_SIZE = 128;
  static void invalidate_records();
  static void invalidate_rover_record();
  static void invalidate_target_record();

private:
  static StaticJsonDocument<MAX_MSG_SIZE> _doc;
  static float _xTarget;
  static float _yTarget;
  static float _xRover;
  static float _yRover;
  static double _angle;
  static uint_least16_t _idRover;
  static uint32_t _tsTarget;
  static uint32_t _tsRover;
};

extern MarkerPos markerPos;
