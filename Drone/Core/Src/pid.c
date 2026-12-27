#include "main.h"
#include <stdio.h>
#include <stdint.h>

//calculates current deviation
float PID_CalcP(PID_t *buff, float current, float goal){
	if(buff == NULL){
		return 0.0f;
	}
	float value = (goal - current) * buff->kp;
	return value;

}
// sums deviations over time
float PID_CalcI(PID_t *buff, float current, float goal, float time){
	if(buff == NULL){
		return 0.0f;
	}
	if(time <= 0.0f){
		return 0.0f;
	}
	if(buff->max_integral < 0.0f){
		return 0.0f;
	}
	float integral = goal - current;
	buff->integral_sum = (buff->integral_sum +(integral * time));
	if(buff->integral_sum > buff->max_integral){
		buff->integral_sum = buff->max_integral;
	}
	if(buff->integral_sum < -buff->max_integral){
		buff->integral_sum = -buff->max_integral;
	}
	float value = buff->integral_sum * buff->ki;
	return value;

}
//calculates the rate of deviation
float PID_CalcD(PID_t *buff, float current_gyro, float time){
	if(time <= 0.0f){
		return 0.0f;
	}
	if(buff == NULL){
		return 0.0f;
	}
	float value = (current_gyro - buff->previous_gyro) / time;
	value *= -buff->kd;
	buff->previous_gyro = current_gyro;
	return value;
}



