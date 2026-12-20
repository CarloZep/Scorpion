#include "IK_CLASS.h"
#include <math.h>

#define PI 3.14159265f 	//floating value

/*
 * THESE ARE REFRENCE VALUES
 */
#define HSA 28.73f
#define KSA 9.0f
#define FSA 88.36f

#define M1_M2  75.54f	//Motor 1 to Motor 2 length
#define M2_M3  39.00f	//Motor 2 to Motor 3 length
#define M3_F  67.32f	//Motor 3 to Foot length


///////////////////////////////////////////////////////////////////////////////////////////////////////

//We will create a function that will calculate the angle for us:
uint8_t CalculatedAngle_leg(float a_length, float b_length, float y, float x,
		float *KSA_val,float *FSA_val, float *HSA_val){

	float knee_to_foot_sqr = a_length * a_length + b_length * b_length;
	float a_length_sqr = a_length * a_length;
	float b_length_sqr = b_length * b_length;
	float c_length = sqrtf(knee_to_foot_sqr);

	float m2_m3_sqr = M2_M3 * M2_M3;
	float m3_f_sqr = M3_F * M3_F;

	float alpha = atan2f(a_length,b_length);
	float alpha_deg = (alpha * 180.0f / PI);
////////////////////////////////////////////////////////////////////////////////////////////////////////

	float cosine_val_KSA = (
			(m2_m3_sqr + knee_to_foot_sqr - m3_f_sqr)/(2.0f * M2_M3 * c_length));

		 if (cosine_val_KSA < -1.0f || cosine_val_KSA > 1.0f)
		    {
		        return 0;
		    }

	float gamma_deg = (acosf(cosine_val_KSA)* 180.0f/PI);

	 *KSA_val = gamma_deg - alpha_deg;

/////////////////////////////////////////////////////////////////////////////////////////////////////////

	float cosine_val_FSA = (
			(m2_m3_sqr) + (m3_f_sqr) - knee_to_foot_sqr )/(2.0f * (M2_M3) * (M3_F));

		 if (cosine_val_FSA < -1.0f || cosine_val_FSA > 1.0f)
		    {
		        return 0;
		    }

	float cosine_to_degree_FSA = (acosf(cosine_val_FSA)* 180.0f/PI);

	 *FSA_val = cosine_to_degree_FSA;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * IF HIP MOBILITY BEHAVES WEIRD CHECK THIS FUNCTION HERE
 */
	 float HSA_angle_rad = atan2f(x,y);

	 float HSA_rad_to_degree = (HSA_angle_rad * 180.0f/PI);

	 *HSA_val = HSA_rad_to_degree;

	 return 1;
}
