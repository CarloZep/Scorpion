#include <stdint.h>

#include "main.h"
#include "CLOCK_DRIVER.h"
#include "SERVO_CLASS.h"
#include "LEG_CLASS.h"

    //center Down
    //Set_Position(0,90,-120);

static void Delay(void)
{
    for (volatile uint32_t i = 0;
         i < 105000U;
         i++)
    {
    }
}

int main(void)
{
    HSI_Clock_Init();
    Servo_Init();
/*
    //Backward Down
    Set_Position(-85,60,-120);
    Delay();
    //Backward Up
    Set_Position(-85,60,-50);
    Delay();
    //Center Up
    Set_Position(0,90,-50);
    Delay();
    //Forward up
    Set_Position(85,90,-50);
    Delay();
    //Forward Down
    Set_Position(85,60,-120);
    Delay();
*/




    Delay();
    while (1)
    {
    	// Backward down
    	Set_Position(-95, 60, -130);
    	Delay();

    	// Lift gradually
    	Set_Position(-95, 60, -110);
    	Delay();

    	Set_Position(-95, 60, -90);
    	Delay();

    	Set_Position(-95, 60, -70);
    	Delay();

    	Set_Position(-95, 60, -50);
    	Delay();

    	// Move toward center along the arc
    	Set_Position(-80, 78.90, -50);
    	Delay();

    	Set_Position(-60, 95.00, -50);
    	Delay();

    	Set_Position(-40, 105.00, -50);
    	Delay();

    	Set_Position(-20, 110.57, -50);
    	Delay();

    	Set_Position(0, 112.36, -50);
    	Delay();

    	// Move forward along the arc
    	Set_Position(20, 110.57, -50);
    	Delay();

    	Set_Position(40, 105.00, -50);
    	Delay();

    	Set_Position(60, 95.00, -50);
    	Delay();

    	Set_Position(80, 78.90, -50);
    	Delay();

    	Set_Position(95, 60, -50);
    	Delay();

    	// Lower gradually at the same x,y
    	Set_Position(95, 60, -70);
    	Delay();

    	Set_Position(95, 60, -90);
    	Delay();

    	Set_Position(95, 60, -110);
    	Delay();

    	Set_Position(95, 60, -130);
    	Delay();

    	// Move back along the arc
    	Set_Position(80, 78.90, -130);
    	Delay();

    	Set_Position(60, 95.00, -130);
    	Delay();

    	Set_Position(40, 105.00, -130);
    	Delay();

    	Set_Position(20, 110.57, -130);
    	Delay();

    	Set_Position(0, 112.36, -130);
    	Delay();

    	Set_Position(-20, 110.57, -130);
    	Delay();

    	Set_Position(-40, 105.00, -130);
    	Delay();

    	Set_Position(-60, 95.00, -130);
    	Delay();

    	Set_Position(-80, 78.90, -130);
    	Delay();

    	Set_Position(-95, 60, -130);
    	Delay();



    }
}
