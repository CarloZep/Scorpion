#include "main.h"
#include "CLOCK_DRIVER.h"
#include <stdint.h>
#include "SERVO_CLASS.h"

void Servo_Init(void){

	//Motor 1
	GPIOA_PCLK_EN();
	GPIOB_PCLK_EN();
	TIM3_PCLK_EN();
	/*
	 * Time3_PCLK_EN() is used here to generate our PWM signal, so while
	 * GPIOA controls the physical pin on Port A, our TIM3 generates
	 * the PWM signal
	 */
//////////////////////////////////////////////////////////////
	/* For GPIOA, we will be using pin 6 */
	GPIOA->MODER &= ~(3U << (6 * 2));
	GPIOA->MODER |=  (2U << (6 * 2));	//Alternate function mode

	GPIOA->OTYPER &= ~(1U << 6);	 	//push-pull output type, rather than open-drain
	GPIOA->PUPDR &= ~(3U << (6 * 2));	//No pull up or pull down

	/*
	 * This following part is what connects PA6 to TIM3.
	 * This is ofc using the Alternate function register. What AFR register
	 * tells the micro-controller is, which peripheral should control this pin
	 */
	GPIOA->AFR[0] &= ~(15U << (6 * 4));
	GPIOA->AFR[0] |=  (2U << (6 * 4));
	/*
     *We write a value of 2 into this register because
	 * PA6 + AF2 = TIM3_CH1 (CHECK THE DATA_SHEET)
	 */
/////////////////////////////////////////////////////////////
	/*
	 *Now we are going to do the same for motor 2, we will use PA7
	 */

	GPIOA->MODER &= ~(3U << (7 * 2));
	GPIOA->MODER |=  (2U << (7 * 2));	//Alternate function mode

	GPIOA->OTYPER &= ~(1U << 7);		//push-pull output type, rather than open-drain
	GPIOA->PUPDR &= ~(3U << (7 * 2));	//No pull up or pull down

	GPIOA->AFR[0] &= ~(15U << (7 * 4));
	GPIOA->AFR[0] |=  (2U << (7 * 4)); //AFR settings for PA7

/////////////////////////////////////////////////////////////
	/*
	 * Last but not least, our third motor, we will use PB0
	 */
	GPIOB->MODER &= ~(3U << 0);
	GPIOB->MODER |=  (2U << 0);		//Alternate function mode

	GPIOB->OTYPER &= ~(1U << 0);	//push-pull output type, rather than open-drain
	GPIOB->PUPDR &= ~(3U << 0);		//No pull up or pull down

	GPIOB->AFR[0] &= ~(15U << 0);
	GPIOB->AFR[0] |= (2U << 0);		//AFR settings for PB0

//////////////////////////////////////////////////////////////
	/*
	 * We have everything ready to make our TIM3 into a PWM generator.
	 * What we are going to do is divide it into 4 jobs
	 * 		1)set timer speed and period
	 * 		2) Configure channel 1 and channel 2 as PWM
	 * 		3) Choose the initial pulse width
	 * 		4) Enable and start the timer
	 */

	/*
	 * We first select a pre-scaler. This is to have a usable frequency
	 * the formula is the following(Assuming 16MHz clock:
	 *			(16,000,000)/PSC + 1 = 1,000,00Hz
	 *	This means that TIM3 counts at !MHz, so each timer count lasts
	 *	1 micro-second
	 */
	TIM3->PSC = 15; //This is PSC

	/*
	 * ARR is the Auto-Reload-Register. This determines how high the timer
	 * counts before restarting. It goes:
	 * 	0, 1, 2, ... , 19999. So that is 20,000 counts in total
	 * 	each count is 1 micro-second.
	 * 	The TIM3 repeats the PWM waveform every 20ms.
	 *
	 * 	The main reason we choose 20ms period is because that gives us a
	 * 	50Hz which is the usual repetition for a servo-motor
	 */
	TIM3->ARR = 19999; //This makes the timer count to 20ms

	/*
	 * CCMR1 contains the configurations bits for channel 1 and 2.
	 * For Channel 1 the OC1M mode bits are bits 4-6. These bits determine
	 * the output mode.
	 *
	 *In PWM mode 1, our output is High when the timer count is less than CCR1.
	 *The output becomes Low after timer reaches CCR1. Then Counter restarts
	 *when it reaches ARR
	 */
	TIM3->CCMR1 &= ~(7U << 4); 	// Clear OC1M bits
	TIM3->CCMR1 |= (6U << 4); 	// Select PWM mode 1

	/*
	 * Bit 3 is the OC1PE (Pre-load feature for CCR1) and with the pre-load
	 * enable, when we write a value to TIM3->CCR1 the new value is held
	 * temporarily and loaded at the next timer update.
	 * This way we can prevent the pulse from changing halfway through an
	 * active PWM cycle
	 */
	TIM3->CCMR1 |= (1U << 3); 	// Enable pre-load for CCR1

	/*
	 * Now we are going to do the same for Channel 2
	 */

	TIM3->CCMR1 &= ~(7U << 12);	// Clear OC2M bits
	TIM3->CCMR1 |= (6U << 12);	// Select PWM mode 1
	TIM3->CCMR1 |= (1U << 11);	// Enable pre-load for CCR2

	/*
	 * Last but not least for Channel 3
	 */
	TIM3->CCMR2 &= ~(7U << 4);	// Clear OC3M bits
	TIM3->CCMR2 |= (6U << 4);	// Select PWM mode 1
	TIM3->CCMR2 |= (1U << 3);	// Enable pre-load for CCR3



////////////////////////////////////////////////////////////////////////
	/*
	 * We now are going to set the initial pulse widths
	 * we are going to set pulse width to 1.5ms which is
	 * the center position of the servo-motor
	 */

	TIM3->CCR1 = 2000;	//Motor 1
	TIM3->CCR2 = 2000;	//Motor 2
	TIM3->CCR3 = 1000;	//Motor 3

	/*
	 * We enable the timer outputs with CCER (Capture/Compare Enable Register)
	 * Bit 0 is CC1E, so our Channel 1 output enable
	 * This allows the PWM from Channel 1 to reach the GPIO pin
	 * Without these lines the PWM will be configured correctly but it will not
	 * sent the output to the pins
	 */

	TIM3->CCER |= (1U << 0);	// Enable TIM3 Channel 1 output
	TIM3->CCER |= (1U << 4); 	// Enable TIM3 Channel 2 output
	TIM3->CCER |= (1U << 8);	// Enable TIM3 Channel 3 output

	/*
	 * we now enable the Auto-Reload-Preload which allows the ARR value to be
	 * safely transferred into the timer at an update event
	 */
	TIM3->CR1 |= (1U << 7); 	// Enable auto-reload pre-load
	/*
	 * Bit 0 of EGR is the UG bit  which is the one in charged of updating the
	 * generation. When we set this to a 1, we are forcing an update event.
	 * Essentially the pre-scaler, ARR and pre-loaded compare settings are loaded
	 * at this moment
	 */
	TIM3->EGR |= (1U << 0);	// Force the timer to load the new settings
	/*
	 * Bit 0 of CR1 is CEN or Counter Enable. setting it to a 1 means that
	 * TIM3 starts the timer count.
	 */
	TIM3->CR1 |= (1U << 0);
}



void Servo_SetPulse_MicroSeconds(uint8_t motor, uint16_t pulse)
{
    if (pulse < 1000U)
        pulse = 1000U;

    if (pulse > 2000U)
        pulse = 2000U;

    switch (motor)
    {
        case 1:
            TIM3->CCR1 = pulse;
            break;

        case 2:
            TIM3->CCR2 = pulse;
            break;

        case 3:
            TIM3->CCR3 = pulse;
            break;

        default:
            break;
    }
}



/*
 * The only confusing part that we might come from in this is
 * float pulse_per_degree because this is how many microseconds of
 * PWM correspond to one degree of rotation
 *
 * Direction is also really important because this can tell us
 * if we need to increase our PWM or decrease our PWM
 */
uint16_t Servo_AngleToPulse(float wanted_angle, float reference_angle, uint16_t reference_pulse, float pulse_per_degree,float direction){

    float pulse;

    pulse = reference_pulse + direction * (wanted_angle - reference_angle) * pulse_per_degree;

/*
 * Here it how it works:
 	 	 	 	 	 	reference_angle = 	90°
						wanted_angle    = 	100°
						reference_pulse = 	1500 µs
						pulse_per_degree = 	10 µs/degree
						direction = 		+1

						Total Pulse = 		1600 µs
 */

    if (pulse < 1000.0f)
    {
        pulse = 1000.0f;
    }

    if (pulse > 2000.0f)
    {
        pulse = 2000.0f;
    }

    return (uint16_t)pulse;
}



