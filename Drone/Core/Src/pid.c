#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

//lowpass filter for CalcD
float PID_LowPass(PID_t *buff, float current, float time){
	if(buff == NULL){
		return 0.0f;
	}
	if(buff->cutoff_freq <= 0.0f){
		return 0.1f;
	}
	if(time <= 0.0f){
		return 0.0f;
	}

	float r = 1.0f/((2.0f*3.1415f)*buff->cutoff_freq);
	float alpha = time/(r + time);
	float new_value = buff->filtered_gyro + alpha*(current - buff->filtered_gyro);
	buff->filtered_gyro = new_value;
	return new_value;
}

//calculates current deviation
float PID_CalcP(PID_t *buff, float current, float goal){
	if(buff == NULL){
		return 0.0f;
	}
	float value = (goal - current) * buff->kp;
	return value;

}
// sums deviations over time
float PID_CalcI(PID_t *buff, float current, float goal, float time, bool integral_allowed){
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

	if(integral_allowed){
		buff->integral_sum = (buff->integral_sum +(integral * time));
		if(buff->integral_sum > buff->max_integral){
			buff->integral_sum = buff->max_integral;
		}
		if(buff->integral_sum < -buff->max_integral){
			buff->integral_sum = -buff->max_integral;
		}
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
	PID_LowPass(buff,current_gyro, time);
	float value = (buff->filtered_gyro - buff->previous_gyro) / time;
	value *= -buff->kd;
	buff->previous_gyro = buff->filtered_gyro;
	return value;
}

float PID_CalcSum(PID_t *buff, float current, float goal, float time){
	if(buff == NULL){
		return 0.0f;
	}
	if(time <= 0.0f){
		return 0.0f;
	}
	if(buff->max_output < 0.0f){
		return 0.0f;
	}
	float difference = goal - current;
	bool integral_allowed = true;
	float value_p = PID_CalcP(buff, current,goal);
	float value_d = PID_CalcD(buff,current, time);
	float value_i = PID_CalcI(buff, current, goal,time,false);
	float pid_value = value_p + value_i + value_d;
	if((pid_value > buff->max_output) && ( difference > 0)){
		integral_allowed = false;
	}
	if((pid_value < -buff->max_output) && (difference < 0)){
		integral_allowed = false;
	}
	value_i = PID_CalcI(buff, current, goal,time,integral_allowed);
	pid_value = value_p + value_i + value_d;
	if(pid_value > buff->max_output){
		pid_value = buff->max_output;
	}
	if(pid_value < -buff->max_output){
		pid_value = -buff->max_output;
	}

	return pid_value;
}

HAL_StatusTypeDef PID_Reset(PID_t *buff, float current_gyro){
	if(buff == NULL){
		return HAL_ERROR;
	}
	buff->previous_gyro = current_gyro;
	buff->integral_sum = 0;
	buff->filtered_gyro = current_gyro;

	return HAL_OK;
}

HAL_StatusTypeDef PID_Init(PID_t *buff, float max_output, float max_integral, float previous_gyro,
		float kp, float ki, float kd,  float cutoff){

	if(buff == NULL){
		return HAL_ERROR;
	}
	if(max_integral < 0){
		return HAL_ERROR;
	}
	if(max_output < 0 ){
		return HAL_ERROR;
	}
	if(cutoff <= 0 ){
		return HAL_ERROR;
	}

	buff->kp = kp;
	buff->ki = ki;
	buff->kd = kd;

	buff->previous_gyro = previous_gyro;
	buff->max_integral = max_integral;
	buff->max_output = max_output;
	buff->integral_sum = 0.0f;
	buff->filtered_gyro = previous_gyro;
	buff->cutoff_freq = cutoff;

	return HAL_OK;

}





