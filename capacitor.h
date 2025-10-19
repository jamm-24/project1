#ifndef CAPACITOR_H
#define CAPACITOR_H

#include <iostream>


struct _capacitor
{
	double *time;
	double *voltage; //voltage array
	double *current; //current array
	double C; //capacitance value
};
typedef struct _capacitor Capacitor;

//function prototype
void calculate_voltage_current(Capacitor *capacitor, double dt, double final_time, double R, double I_supply, double V0_supply, int num_steps, int interval);



#endif

