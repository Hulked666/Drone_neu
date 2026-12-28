

#ifndef INC_PID_H_
#define INC_PID_H_

typedef struct{
float kp;
float ki;
float kd;

float previous_gyro;
float integral_sum;
float filtered_gyro;
float cutoff_freq;

float max_integral;
float max_output;
}PID_t;



#endif /* INC_PID_H_ */
