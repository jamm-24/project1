
#include <iostream>
#include <vector>
#include <cmath>

#include "capacitor.h"

void calculate_voltage_current(Capacitor *capacitor, double dt, double final_time, double R, double V0_supply, int num_steps, int interval)
{
	if(capacitor == NULL) {
		std::cerr << "Error. Capacitor pointer in NULL" << std::endl;
		return;
	}
	
	if(num_steps <= 0){
		std::cerr << "num_steps must be a positive integer." << std::endl;
		return;
	}
	
	//initialize
        capacitor->time[0] = 0.0;
        capacitor->current[0] = V0_supply/R;
        capacitor->voltage[0] = 0.0;

	std::cout << "\nTime (s)\t\tVoltage (V)\tCurrent (A)" << std::endl;
	if(0 % interval == 0){
		std::cout << capacitor->time[0] << "\t\t" << capacitor->voltage[0] << "\t\t" << capacitor->current[0] << std::endl;
	} 

	for(int i = 1; i < num_steps; i++){
		double t = i * dt;
		/*capacitor->time[i] = t;*/
		capacitor->current[i] = capacitor->current[i-1] - (capacitor->current[i-1]) / (R * capacitor->C) * dt;
		
		capacitor->voltage[i] = capacitor->voltage[i-1] + (capacitor->current[i-1] * dt / capacitor->C);		
		capacitor->time[i] = t;
		if(i % interval == 0){
			std::cout << capacitor->time[i] << "\t\t" << capacitor->voltage[i] << "\t\t" << capacitor->current[i] << std::endl;
		}
	}
}

int main() {
    	// values
    	double dt = 1e-10; //in seconds
	double final_time = 5e-6; //in seconds
	int num_steps = static_cast<int>(final_time/dt); //5e-6/1e-10 number of timesteps
    	double R = 1e3; // 1000 Ohms
    	double C_val = 100e-12; // Capacitance in Farads
	double I_supply = 1e-2;//A I(t) current supply
    	double V0_supply = 10.0; // voltage supply in V
	int interval = 200; //output every 200 timesteps

	//Memory allocation for the capacitor
    	Capacitor cap;
    	cap.C = C_val;
        cap.time = new double[num_steps];
	cap.voltage = new double[num_steps];
	cap.current = new double[num_steps];

    	calculate_voltage_current(&cap, dt, final_time, R, V0_supply, num_steps, interval);

    	// free allocated memory
    	delete[] cap.time;
	delete[] cap.voltage;
	delete[] cap.current;

    	return 0;
}
