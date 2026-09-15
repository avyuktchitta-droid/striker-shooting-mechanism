#include <stdint.h>
#include <stdbool.h>

#define LIMIT_SWITCH_PIN  PA0
#define MOTOR_PWM_PIN     PA1
#define MOTOR_DIR_PIN     PA2
#define FIRE_SPEED_PWM    255

void trigger_shot(void) {
    // 1. Energize motor to turn sector gear past rack engagement
    set_motor_direction(FORWARD);
    set_motor_pwm(FIRE_SPEED_PWM);

    // 2. Hardware debounce delay to clear limit switch contact
    delay_ms(150);

    // 3. Keep motor running through release and re-cocking stroke
    while (read_gpio(LIMIT_SWITCH_PIN) == SWITCH_OPEN) {
        // Sector gear releases rack, snaps forward, re-engages, and retracts
    }

    // 4. Rack hits limit switch: brake motor immediately
    set_motor_pwm(0);
    brake_motor_active();
}