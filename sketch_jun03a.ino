const byte MOTOR_IN1 = 7;
const byte MOTOR_IN2 = 8;
const byte MOTOR_PWM = 9;  // Uno PWM pin, connect to EN/PWM on the motor driver.

const byte MOTOR_SPEED = 200;  // 0-255

enum MotorDirection {
  MOTOR_STOP,
  MOTOR_FORWARD,
  MOTOR_REVERSE
};

void setMotor(MotorDirection direction, byte speed) {
  switch (direction) {
    case MOTOR_FORWARD:
      digitalWrite(MOTOR_IN1, HIGH);
      digitalWrite(MOTOR_IN2, LOW);
      analogWrite(MOTOR_PWM, speed);
      break;

    case MOTOR_REVERSE:
      digitalWrite(MOTOR_IN1, LOW);
      digitalWrite(MOTOR_IN2, HIGH);
      analogWrite(MOTOR_PWM, speed);
      break;

    default:
      analogWrite(MOTOR_PWM, 0);
      digitalWrite(MOTOR_IN1, LOW);
      digitalWrite(MOTOR_IN2, LOW);
      break;
  }
}

void setup() {
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_PWM, OUTPUT);

  setMotor(MOTOR_STOP, 0);
}

void loop() {
  setMotor(MOTOR_FORWARD, MOTOR_SPEED);
  delay(3000);

  setMotor(MOTOR_STOP, 0);
  delay(1000);

  setMotor(MOTOR_REVERSE, MOTOR_SPEED);
  delay(3000);

  setMotor(MOTOR_STOP, 0);
  delay(1000);
}
