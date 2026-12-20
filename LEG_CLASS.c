#include <stdint.h>
#include <math.h>
#include "LEG_CLASS.h"
#include "IK_CLASS.h"
#include "SERVO_CLASS.h"

#define PI 3.14159265f

#define M1_REFERENCE_PWM 1500U
#define M2_REFERENCE_PWM 1500U
#define M3_REFERENCE_PWM 1500U
#define M1_F_OFFSET 9.98f
#define MIN_ANGLE -90.0
#define MAX_ANGLE +90.0

#define M1_M2_X 26.33f
#define M1_M2_Y 51.83f
#define M1_M2_Z -54.95f

#define HSA 28.73f
#define KSA 9.0f
#define FSA 88.36f

#define pulse_per_degree 5.56f


uint8_t Set_Position(float x, float y, float z){

	float x_from_M1 = x;
	float y_from_M1 = y;

//	float x_from_M2 = x - M1_M2_X;
//	float y_from_M2 = y - M1_M2_Y;
	float z_from_M2 = z - M1_M2_Z;

	float radial_from_M1_sqr = x * x + y * y;
	float radial_from_M1 = sqrtf(radial_from_M1_sqr);

	float M1_M2_horizontal_sqr = M1_M2_X * M1_M2_X + M1_M2_Y * M1_M2_Y;
	float M1_M2_horizontal = sqrtf(M1_M2_horizontal_sqr);

	float a_length = -(z_from_M2);
	float b_length = (radial_from_M1 - M1_M2_horizontal);

	float KSA_val;
	float FSA_val;
	float HSA_val;

	uint16_t M1_PWM;
	uint16_t M2_PWM;
	uint16_t M3_PWM;


	if (!CalculatedAngle_leg(a_length, b_length, y_from_M1, x_from_M1,
		&KSA_val,&FSA_val, &HSA_val)){
		return 0;
	}

	M1_PWM = Servo_AngleToPulse(HSA_val, HSA, M1_REFERENCE_PWM, pulse_per_degree, 1.0f);
	M2_PWM = Servo_AngleToPulse(KSA_val, KSA, M2_REFERENCE_PWM, pulse_per_degree, 1.0f);
	M3_PWM = Servo_AngleToPulse(FSA_val, FSA, M3_REFERENCE_PWM, pulse_per_degree, -1.0f);

	Servo_SetPulse_MicroSeconds(1, M1_PWM);
	Servo_SetPulse_MicroSeconds(2, M2_PWM);
	Servo_SetPulse_MicroSeconds(3, M3_PWM);

	return 1;

}
