/**
 * @file main.cpp
 * @author Vipul Deshpande
 * @author Michael Hoffmann (michael.hoffmann@fh-dortmund.de)
 * @brief Template für das Crawler-Praktikum
 * @version 0.1
 * @date 2022-04-06
 *
 * @copyright Copyright (c) 2022
 *
 */
#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <OPT3101.h>
#include <PubSubClient.h>
#include <markerpos.h>

// WiFi connection settings
const char *SSID = "YOUR_SSID";
const char *PASSWORD = "YOUR_PWD";

// MQTT broker settings
constexpr uint16_t MQTT_PORT = 1883;
const char *MQTT_SERVER = "YOUR_BROKER";
const char *MQTT_USERNAME = "MQTT_USER";
const char *MQTT_PASSWORD = "MQTT_PWD";

static WiFiClient _wifi_client;
static PubSubClient _client(_wifi_client);

constexpr uint8_t LED_BOARD = 2; // change here the pin of the board to V2

void taskOne(void *parameter);
void taskTwo(void *parameter);

static void mqtt_client_setup();
static void print_PubSubClient_error(int client_state);

void setup()
{
  // Begin with serial setup to provide message output.
  delay(1000U);
  Serial.begin(9600UL);
  delay(10U);
  Serial.println("");

  // I/O setup
  pinMode(LED_BOARD, OUTPUT);
  // TODO: You should init the motor drivers here.

  // WiFi setup
  Serial.printf("Making contact to WiFi '%s' ", SSID);
  WiFi.begin(SSID, PASSWORD);
  for (int i = 1; true; i++)
  {
    if (WiFi.status() == WL_CONNECTED)
      break;
    delay(500U);
    if (i % 10)
      Serial.print(F("."));
    else
      Serial.printf("(%is)", i / 2);
  }
  Serial.printf("\nConnected to WiFi '%s'\n", SSID);
  Serial.print(F("Now I am client "));
  Serial.println(WiFi.localIP());

  // MQTT client setup
  mqtt_client_setup();

#if 0
  xTaskCreate(
      taskOne,   /* Task function. */
      "TaskOne", /* String with name of task. */
      8192,      /* Stack size in bytes. */
      NULL,      /* Parameter passed as input of the task */
      1,         /* Priority of the task. */
      NULL);     /* Task handle. */

  delay(10U);
  xTaskCreate(
      taskTwo,   /* Task function. */
      "TaskTwo", /* String with name of task. */
      8192,      /* Stack size in bytes. */
      NULL,      /* Parameter passed as input of the task */
      1,         /* Priority of the task. */
      NULL);     /* Task handle. */
#endif
}

void loop()
{
  // Connection breakdowns happen sometimes and have to be handled
  int client_state = _client.state();
  if (client_state != MQTT_CONNECTED)
  {
    Serial.println(F("\n loop(): Oops"));
    print_PubSubClient_error(client_state);
    if ((client_state == MQTT_CONNECTION_TIMEOUT) ||
        (client_state == MQTT_CONNECTION_LOST) ||
        (client_state == MQTT_DISCONNECTED))
    {
      Serial.println(F("Trying to reconnect .."));
      mqtt_client_setup();
    }
  }
  // This must be done regularly
  _client.loop();
}

static void mqtt_client_setup()
{
  Serial.printf("Making contact to MQTT broker '%s' ", MQTT_SERVER);
  _client.setServer(MQTT_SERVER, MQTT_PORT);
  _client.setCallback(markerPos.callback);
  String client_id = "CrawlerLab-";
  client_id += String(random(0xffff), HEX);
  if (_client.connect(client_id.c_str(), MQTT_USERNAME, MQTT_PASSWORD))
  {
    Serial.printf("-> Done\nMy id is '%s'. Connected as user '%s'\n", client_id.c_str(), MQTT_USERNAME);
    Serial.printf("Subscribing topic '%s' ", MarkerPos::TOPIC_ROVERPOS);
    if (_client.subscribe(MarkerPos::TOPIC_ROVERPOS) == false)
    {
      Serial.println(F("-> Failed\nRebooting system .."));
      delay(1000U);
      ESP.restart();
    }
    Serial.println(F("-> Done"));
    Serial.printf("Subscribing topic '%s' ", MarkerPos::TOPIC_TARGETPOS);
    if (_client.subscribe(MarkerPos::TOPIC_TARGETPOS) == false)
    {
      Serial.println(F("-> Failed\nRebooting system .."));
      delay(1000U);
      ESP.restart();
    }
    Serial.println(F("-> Done"));
  }
  else
  {
    // Not connected to MQTT broker
    Serial.println(F("-> Failed\nRebooting system .."));
    delay(1000U);
    ESP.restart();
  }
}

static void print_PubSubClient_error(int client_state)
{
  // Print error info
  Serial.print(F("Mqtt client state turned to "));
  switch (client_state)
  {
  case MQTT_CONNECTION_TIMEOUT:
    Serial.println(F("'MQTT_CONNECTION_TIMEOUT'"));
    break;
  case MQTT_CONNECTION_LOST:
    Serial.println(F("'MQTT_CONNECTION_LOST'"));
    break;
  case MQTT_CONNECT_FAILED:
    Serial.println(F("'MQTT_CONNECT_FAILED'"));
    break;
  case MQTT_DISCONNECTED:
    Serial.println(F("'MQTT_DISCONNECTED'"));
    break;
  case MQTT_CONNECT_BAD_PROTOCOL:
    Serial.println(F("'MQTT_CONNECT_BAD_PROTOCOL'"));
    break;
  case MQTT_CONNECT_BAD_CLIENT_ID:
    Serial.println(F("'MQTT_CONNECT_BAD_CLIENT_ID'"));
    break;
  case MQTT_CONNECT_UNAVAILABLE:
    Serial.println(F("'MQTT_CONNECT_UNAVAILABLE'"));
    break;
  case MQTT_CONNECT_BAD_CREDENTIALS:
    Serial.println(F("'MQTT_CONNECT_BAD_CREDENTIALS'"));
    break;
  case MQTT_CONNECT_UNAUTHORIZED:
    Serial.println(F("'MQTT_CONNECT_UNAUTHORIZED'"));
    break;
  default:
    // XXX: This is really severe.  But didn't this give too much power to the function?
    Serial.println(F("'UNKNOWN BY LIBRARY'"));
    delay(1000U);
    ESP.restart();
    break;
  }
}

#if 0
void taskOne(void *parameter)
{
  Serial.println("Hello from task 1");
  markerPos.begin();
  // example of a task that executes for some time and then is deleted
  for (;;)
  {
    // Switch on the LED
    digitalWrite(LED_BOARD, HIGH);
    // Pause the task for 1000ms
    // delay(1000); //This delay doesn't give a chance to the other tasks to execute
    vTaskDelay(1000 / portTICK_PERIOD_MS); // this pauses the task, so others can execute
    // Switch off the LED
    digitalWrite(LED_BOARD, LOW);
    // Pause the task again for 500ms
    vTaskDelay(500 / portTICK_PERIOD_MS);
    // Keep MQTT connection alive
    markerPos.stayConnected();
  }
  Serial.println("Ending task: 1");
  vTaskDelete(NULL);
}

void taskTwo(void *parameter)
{
  Serial.println("Hello from task 2");
  // create an endless loop so the task executes forever
  for (;;)
  {
    // Serial.println("Hello from task: 2");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
  Serial.println("Ending task 2"); // should not reach this point but in case...
  vTaskDelete(NULL);
}
#endif
