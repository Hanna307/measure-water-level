#ifndef CONFIG_H
#define CONFIG_H

// Encoder
#define ENCODER_PPR        3285 //số xung encoder
#define DRUM_DIAMETER      4.0 //đường kính tang cuộn dây
#define DRUM_CIRCUMFERENCE 12.566 //chu vi tang cuộn
#define PULSES_PER_CM      261.54 //số xung encoder tương ứng với 1cm dây
#define PULSES_PER_METER   26154 //Số xung encoder tương ứng với 1 mét dây

// ESP32 pins
#define ENC_A_PIN          32
#define ENC_B_PIN          33

#define R_EN_PIN           25
#define L_EN_PIN           26
#define RPWM_PIN           18
#define LPWM_PIN           19

#define LIMIT_SWITCH_PIN   27
#define RAIN_POWER_PIN     22
#define RAIN_SENSOR_PIN    35

// Motor
#define MOTOR_MAX_SPEED    220
#define MOTOR_MIN_SPEED   -220

// System logic
#define WIRE_LONG_THRESHOLD 200
#define TEN_MINUTES_MS      (10UL * 1000)
#define TWO_HOURS_MS        (120UL* 1000)

// Rain
#define RAIN_THRESHOLD     2000

// PWM
const int PWM_FREQ = 20000;
const int PWM_BITS = 8;
const int RPWM_CH = 0;
const int LPWM_CH = 1;

#endif