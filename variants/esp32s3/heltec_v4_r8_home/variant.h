// Home base node: Heltec WiFi LoRa 32 V4.3 R8 with a BME680 on the GNSS connector.
// Copy of ../heltec_v4_r8/variant.h; only the block at the end differs (no GPS).

#define VEXT_ENABLE 40 // active low, powers the oled display and the lora antenna boost
#define VEXT_ON_VALUE LOW
#define BUTTON_PIN 0

#define BATTERY_PIN 1 // A battery voltage measurement pin, voltage divider connected here to measure battery voltage
#define ADC_CHANNEL ADC1_GPIO1_CHANNEL
#define ADC_ATTENUATION ADC_ATTEN_DB_2_5 // lower dB for high resistance voltage divider
#define ADC_MULTIPLIER 4.9 * 1.035

#define USE_SX1262
#define LORA_DIO0 -1 // a No connect on the SX1262 module
#define LORA_RESET 12
#define LORA_DIO1 14 // SX1262 IRQ
#define LORA_DIO2 13 // SX1262 BUSY
#define LORA_DIO3    // Not connected on PCB, but internally on the TTGO SX1262, if DIO3 is high the TCXO is enabled

#define LORA_SCK 9
#define LORA_MISO 11
#define LORA_MOSI 10
#define LORA_CS 8

#define SX126X_CS LORA_CS
#define SX126X_DIO1 LORA_DIO1
#define SX126X_BUSY LORA_DIO2
#define SX126X_RESET LORA_RESET

#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_DIO3_TCXO_VOLTAGE 1.8

// Enable Traffic Management Module for Heltec V4
#ifndef HAS_TRAFFIC_MANAGEMENT
#define HAS_TRAFFIC_MANAGEMENT 1
#endif
#ifndef TRAFFIC_MANAGEMENT_CACHE_SIZE
#define TRAFFIC_MANAGEMENT_CACHE_SIZE 2048
#endif

// ---- KCT8103L RF FRONT END CONFIGURATION ----
// The Heltec V4.3 uses a KCT8103L FEM chip with integrated PA and LNA
// RF path: SX1262 -> Pi attenuator -> KCT8103L PA -> Antenna
// Control logic (from KCT8103L datasheet):
//   Transmit PA:     CSD=1, CTX=1, CPS=1
//   Receive LNA:     CSD=1, CTX=0, CPS=X  (21dB gain, 1.9dB NF)
//   Receive bypass:  CSD=1, CTX=1, CPS=0
//   Shutdown:        CSD=0, CTX=X, CPS=X
// Pin mapping:
//   CPS (pin 5)  -> SX1262 DIO2: TX/RX path select (automatic via SX126X_DIO2_AS_RF_SWITCH)
//   CSD (pin 4)  -> GPIO2: Chip enable (HIGH=on, LOW=shutdown)
//   CTX (pin 6)  -> GPIO5: Switch between Receive LNA Mode and Receive Bypass Mode. (HIGH=RX bypass, LOW=RX LNA)
//   VCC0/VCC1    -> Vfem via U3 LDO, controlled by GPIO7
// KCT8103L FEM: TX/RX path switching is handled by DIO2 -> CPS pin (via SX126X_DIO2_AS_RF_SWITCH)

#define USE_KCT8103L_PA
#define LORA_PA_POWER 7        // VFEM_Ctrl - KCT8103L LDO power enable
#define LORA_KCT8103L_PA_CSD 2 // CSD - KCT8103L chip enable (HIGH=on)
#define LORA_KCT8103L_PA_CTX 5 // CTX - Switch between Receive LNA Mode and Receive Bypass Mode. (HIGH=RX bypass, LOW=RX LNA)

#if HAS_TFT
#define USE_TFTDISPLAY 1
#endif
/*
 * GNSS connector reused as the weather sensor's I2C bus. There is no GPS on this node.
 * Connector pins (measured on the board): 4 = GPIO38, 5 = GPIO39, 8 = GND, and
 * 7 = 3.3 V through a P-MOSFET that GPIO42 switches on when driven low. The board has
 * no pull-ups on these lines; they are on the sensor board.
 */
#define I2C_SDA1 38
#define I2C_SCL1 39
#define PIN_SENSOR_EN 42 // switched on in setup() before the I2C scan
#define PIN_SENSOR_EN_ACTIVE LOW
#define PERIPHERAL_WARMUP_MS 1000 // let the sensor supply settle before the scan

/*
 * Solar node in a sealed case: the buttons are hard to reach, so nothing may leave the node
 * waiting for a button press.
 * DEEP_SLEEP_MAX_SECS: every deep sleep gets a timer of at most this long, including a
 * shutdown asked for by the user ("forever" upstream) and whatever power.sds_secs says.
 * DEEP_SLEEP_RESUME_MV: on a timer wake from deep sleep, or a restart after a brown-out, the
 * node goes straight back to deep sleep unless the battery reads at least this much. The
 * firmware gives up at 3100 mV under load (OCV_ARRAY), so this is the upper end of the
 * hysteresis. A button wake, the reset button and power-on always boot.
 */
#define DEEP_SLEEP_MAX_SECS 3600
#define DEEP_SLEEP_RESUME_MV 3600

/*
 * With power saving on, a received packet wakes the node for power.min_wake_secs only (screen
 * off), as on a ROUTER, instead of power.wait_bluetooth_secs. The long wake comes when light
 * sleep has added up to power.ls_secs, and after a button press. Bluetooth advertises whenever
 * the node is awake; a bonded phone that connects, in either kind of wake, keeps it awake until
 * it disconnects. A received text message no longer turns the screen on.
 */
#define PACKET_WAKE_SHORT
