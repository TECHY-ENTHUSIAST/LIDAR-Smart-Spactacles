/*
 * LiDAR-Based Smart Guidance Spectacles
 * Reference / Starter ESP32 Obstacle-to-Haptic Controller
 *
 * NOTE: Starter reference firmware aligned with the Team SolveX hardware
 * architecture (ESP32 + UART LiDAR + Transistor/Flyback-Diode Haptic Driver).
 * Adjust UART RX/TX pins, baud rate, and PWM pin for your exact LiDAR module
 * (e.g., TFmini-S 9-byte protocol at 115200 baud) before flashing to hardware.
 */

#include <Arduino.h>

// UART2 pins for LiDAR module (ESP32 HardwareSerial)
constexpr int LIDAR_RX_PIN = 16;
constexpr int LIDAR_TX_PIN = 17;
constexpr uint32_t LIDAR_BAUD = 115200;

// Haptic motor driver gate/base pin (drives NPN transistor / logic MOSFET + flyback diode)
constexpr int HAPTIC_PWM_PIN = 25;
constexpr uint8_t PWM_CHANNEL = 0;
constexpr uint32_t PWM_FREQ_HZ = 200;
constexpr uint8_t PWM_RESOLUTION_BITS = 8;

// Distance thresholds in centimeters
constexpr uint16_t DIST_HAZARD_CM = 50;
constexpr uint16_t DIST_NEAR_CM = 100;
constexpr uint16_t DIST_CAUTION_CM = 180;
constexpr uint16_t MIN_VALID_CM = 10;
constexpr uint16_t MAX_VALID_CM = 1200;

HardwareSerial LidarSerial(2);

uint16_t filteredDistanceCm = MAX_VALID_CM;
unsigned long lastFrameMs = 0;
unsigned long lastPulseToggleMs = 0;
bool pulseState = false;

// Reads a standard 9-byte TFmini/TF-Luna LiDAR UART frame:
// [0]=0x59, [1]=0x59, [2]=Dist_L, [3]=Dist_H, [4..7]=Strength/Temp, [8]=Checksum
bool readLidarDistanceCm(uint16_t &distanceCm) {
  while (LidarSerial.available() >= 9) {
    if (LidarSerial.read() != 0x59) continue;
    if (LidarSerial.peek() != 0x59) continue;
    LidarSerial.read(); // consume second 0x59 header byte

    uint8_t payload[7];
    if (LidarSerial.readBytes(payload, 7) != 7) return false;

    uint16_t sum = 0x59 + 0x59;
    for (int i = 0; i < 6; ++i) sum += payload[i];
    if ((sum & 0xFF) != payload[6]) continue;

    uint16_t dist = static_cast<uint16_t>(payload[0]) | (static_cast<uint16_t>(payload[1]) << 8);
    if (dist >= MIN_VALID_CM && dist <= MAX_VALID_CM) {
      distanceCm = dist;
      return true;
    }
  }
  return false;
}

void setHapticDuty(uint8_t duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcWrite(HAPTIC_PWM_PIN, duty);
#else
  ledcWrite(PWM_CHANNEL, duty);
#endif
}

void updateHapticFeedback(uint16_t distanceCm, bool sensorFresh) {
  if (!sensorFresh || distanceCm > DIST_CAUTION_CM) {
    pulseState = false;
    setHapticDuty(0);
    return;
  }

  if (distanceCm <= DIST_HAZARD_CM) {
    // Immediate obstacle: continuous strong haptic alert
    setHapticDuty(235);
    return;
  }

  unsigned long intervalMs = (distanceCm <= DIST_NEAR_CM) ? 140 : 320;
  uint8_t activeDuty = (distanceCm <= DIST_NEAR_CM) ? 190 : 130;

  unsigned long now = millis();
  if (now - lastPulseToggleMs >= intervalMs) {
    lastPulseToggleMs = now;
    pulseState = !pulseState;
    setHapticDuty(pulseState ? activeDuty : 0);
  }
}

void setup() {
  Serial.begin(115200);
  LidarSerial.begin(LIDAR_BAUD, SERIAL_8N1, LIDAR_RX_PIN, LIDAR_TX_PIN);

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcAttach(HAPTIC_PWM_PIN, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
#else
  ledcSetup(PWM_CHANNEL, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
  ledcAttachPin(HAPTIC_PWM_PIN, PWM_CHANNEL);
#endif

  setHapticDuty(0);
  Serial.println("LiDAR Smart Spectacles reference controller initialized.");
}

void loop() {
  uint16_t rawCm = 0;
  if (readLidarDistanceCm(rawCm)) {
    // Simple exponential smoothing to damp transient hand/head motion jitter
    filteredDistanceCm = static_cast<uint16_t>((filteredDistanceCm * 3 + rawCm) / 4);
    lastFrameMs = millis();

    Serial.print("dist_cm=");
    Serial.println(filteredDistanceCm);
  }

  bool sensorFresh = (millis() - lastFrameMs) < 500;
  updateHapticFeedback(filteredDistanceCm, sensorFresh);
  delay(15);
}
