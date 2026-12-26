


float PID_CalcP(PID_t *buff, float current, float goal){
	if(buff == NULL){
		return 0.0f;
	}
	float value = (goal - current) * buff->kp;
	return value;

}

float PID_CalcI(PID_t *buff, float current, float goal, float time){
	if(buff == NULL){
		return 0.0f;
	}
	float integral = goal - current;
	buff->integral_sum = (buff->integral_sum +(integral * time));
	float value = buff->integral_sum * buff->ki;
	return value;

}




