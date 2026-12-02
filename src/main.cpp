#include <Arduino.h>

//=====================================================================================
// PIN MAPPING
//=====================================================================================

static const int PIN_RSSI = 32;
static const int PIN_CH1 = 23;
static const int PIN_CH2 = 5;
static const int PIN_CH3 = 18;

static const int PIN_CSYNC = 33;

static const int PIN_BUZZER = 27;
static const int PIN_LED_GREEN = 25;
static const int PIN_LED_RED = 26;

static const int PIN_OLED_SDA = 21;
static const int PIN_OLED_CLK = 22;

static const int PIN_BUTTON_UP = 4;
static const int PIN_BUTTON_DOWN = 13;
static const int PIN_BUTTON_SELECT = 14;
static const int PIN_BUTTON_MUTE = 16;

//=====================================================================================
// PARAMETERS
//=====================================================================================

static const uint32_t DWELL_TIME = 30;
static const uint32_t SYNC_WINDOW = 20;

static const int RSSI_SAMPLES = 8;
static const int RSSI_MARGIN = 220;
static const int RSSI_HYSTERESIS = 10;

static const int SYNC_EDGE_MIN = 290;
static const int SYNC_EDGE_MAX = 330;

//=====================================================================================
// SYSTEM STATES
//=====================================================================================

enum SystemState {
  STATE_SCAN,
  STATE_CANDIDATE,
  STATE_ALARM
};

SystemState currentState = STATE_SCAN;
volatile uint32_t syncEdgeCount = 0;

void IRAM_ATTR onSyncEdge() {
  syncEdgeCount++;
}

//=====================================================================================
//  FUNCTIONS
//=====================================================================================

int readAverageRSSI() {
return analogRead(PIN_RSSI); // Placeholder for actual averaging logic FIX LATER
}

//=====================================================================================
//  SETUP AND LOOP
//=====================================================================================

void setup() {
  Serial.begin(115200);

  pinMode(PIN_CH1, OUTPUT);
  pinMode(PIN_CH2, OUTPUT);
  pinMode(PIN_CH3, OUTPUT);

  pinMode(PIN_CSYNC, INPUT);
  pinMode(PIN_BUTTON_UP, INPUT_PULLUP);
  pinMode(PIN_BUTTON_DOWN, INPUT_PULLUP);
  pinMode(PIN_BUTTON_SELECT, INPUT_PULLUP);
  pinMode(PIN_BUTTON_MUTE, INPUT_PULLUP);
  
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT); 
  pinMode(PIN_LED_RED, OUTPUT);

}

void loop() {
  switch (currentState) {
    case STATE_SCAN:
      // Implement scanning logic here
      break;
    case STATE_CANDIDATE:
      // Implement candidate logic here
      break;
    case STATE_ALARM:
      // Implement alarm logic here
      break;
  }
}

