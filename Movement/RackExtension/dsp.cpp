#include <math.h>
#include <stdlib.h>
#include "JukeboxTypes.h"
#include "debug.h"
#include "exp.h"
#include "resample.h"
#include "circular.h"
#include "properties.h"
#include "outputs.h"
#include "PolyCV.h"
#include "dsp.h"

#define midi_to_freq(midiNum) properties->master_tune_value*pow(2, (midiNum-69.0)/12.0)
#define fabs(x) ((x) > 0 ? (x) : -(x))

inline double exp_lookup(double x) {
	//return exp(x);
/*
	double findex = (10 + x)/EXP_STEP_SIZE;
	int floored = (int)findex;
	double frac = findex - floored; 
	double val_1 = *(double*)(exp_table+floored);
	double val_2 = *(double*)(exp_table+floored+1);
	return (1 - frac)*val_1 + frac*val_2;
*/
	double findex = (10 + x)/EXP_STEP_SIZE;
	int rounded = (int)(findex + 0.5);
	double delta = findex - rounded + 1.0;
	double val_0 = *(double*)(exp_table+rounded-1);
	double val_1 = *(double*)(exp_table+rounded);
	double val_2 = *(double*)(exp_table+rounded+1);
	double delta_1 = delta - 1.0;
	double delta_2 = delta - 2.0;
	double val_r = 0.5*delta_1*delta_2*val_0 - delta*delta_2*val_1 + 0.5*delta*(delta_1)*val_2;
	return val_r;
/*
	double findex = (10 + x)/EXP_STEP_SIZE;
	int floored = (int)findex;
	double delta = findex - floored; // !!!
	double val_0 = *(double*)(exp_table+floored-1);
	double val_1 = *(double*)(exp_table+floored);
	double val_2 = *(double*)(exp_table+floored+1);
	double val_3 = *(double*)(exp_table+floored+2);
	double h_0 = -(delta-1)*(delta-2)*(delta-3)*val_0/6;
	double h_1 = delta*(delta-2)*(delta-3)*val_1/2;
	double h_2 = -delta*(delta-1)*(delta-3)*val_2/2;
	double h_3 = delta*(delta-1)*(delta-2)*val_3/6;
	return h_0 + h_1 + h_2 + h_3;
*/
}

random_walk_t::random_walk_t(void)
	: counter(0.0), waveform(0.0) {
	smoother = new pole_t(0);
}

inline double random_walk_t::tick(int system_sample_rate, double freq) {
	double P = system_sample_rate/freq;
	if (counter > P) {
		counter -= P;
		waveform += rand()%3 - 1;
	}
	if (waveform > 10) {
		waveform = 10;
	}
	else if (waveform < -10) {
		waveform = -10;
	}
	counter += 1.0;
	return waveform; //	smoother->tick(system_sample_rate, waveform, 0.9999);
}

double dsp_t::get_time_synced(int time_synced) {
	double time = 0.0;
	double bar = 4*60/properties->tempo;
	//properties->tempo;
	switch (time_synced) {
		case TIME_1_SYNCED_0:
			time = 0.0;
			break;
		case TIME_1_SYNCED_1_128:
			time = bar/128;
			break;
		case TIME_1_SYNCED_1_64:
			time = bar/64;
			break;
		case TIME_1_SYNCED_1_32:
			time = bar/32;
			break;
		case TIME_1_SYNCED_1_32T:
			time = bar/24;
			break;
		case TIME_1_SYNCED_1_16:
			time = bar/16;
			break;
		case TIME_1_SYNCED_1_16T:
			time = bar/12;
			break;
		case TIME_1_SYNCED_1_8:
			time = bar/8;
			break;
		case TIME_1_SYNCED_1_8T:
			time = bar/6;
			break;
		case TIME_1_SYNCED_3_16:
			time = 3*bar/16;
			break;
		case TIME_1_SYNCED_1_4:
			time = bar/4;
			break;
		case TIME_1_SYNCED_3_8:
			time = 3*bar/8;
			break;
		case TIME_1_SYNCED_1_2:
			time = bar/2;
			break;
		case TIME_1_SYNCED_3_4:
			time = 3*bar/4;
			break;
		case TIME_1_SYNCED_4_4:
			time = 4*bar/4;
			break;
		case TIME_1_SYNCED_5_4:
			time = 5*bar/4;
			break;
		case TIME_1_SYNCED_3_2:
			time = 3*bar/2;
			break;
		case TIME_1_SYNCED_7_4:
			time = 7*bar/4;
			break;
		case TIME_1_SYNCED_8_4:
			time = 8*bar/4;
			break;
		case TIME_1_SYNCED_12_4:
			time = 12*bar/4;
			break;
		case TIME_1_SYNCED_16_4:
			time = 16*bar/4;
			break;
	}
	return time;
}

inline double dsp_t::start_level_lookup(int stage, bool loop, int lowest_stage, int highest_stage) {
	if (properties->attack_mode == ATTACK_MODE_ADAPTIVE && loop) {
		double level = 0.0;
		int count = 0;
		switch (stage) {
			case 1: goto stage1;
			case 2: goto stage2;
			case 3: goto stage3;
			case 4: goto stage4;
			case 5: goto stage5;
			case 6: goto stage6;
			case 7: goto stage7;
			case 8: goto stage8;
		}
		while (count < 2) {
			stage1:
			if (properties->loop_8 && lowest_stage <= 8 && highest_stage >= 8) {
				if (stage == 8) {
					level = properties->level_7_value;
					break;
				}
				level = properties->level_8_value;
				break;
			}
			stage8:
			if (properties->loop_7 && lowest_stage <= 7 && highest_stage >= 7) {
				if (stage == 7) {
					level = properties->level_6_value;
					break;
				}
				level = properties->level_7_value;
				break;
			}
			stage7:
			if (properties->loop_6 && lowest_stage <= 6 && highest_stage >= 6) {
				if (stage == 6) {
					level = properties->level_5_value;
					break;
				}
				level = properties->level_6_value;
				break;
			}
			stage6:
			if (properties->loop_5 && lowest_stage <= 5 && highest_stage >= 5) {
				if (stage == 5) {
					level = properties->level_4_value;
					break;
				}
				level = properties->level_5_value;
				break;
			}
			stage5:
			if (properties->loop_4 && lowest_stage <= 4 && highest_stage >= 4) {
				if (stage == 4) {
					level = properties->level_3_value;
					break;
				}
				level = properties->level_4_value;
				break;
			}
			stage4:
			if (properties->loop_3 && lowest_stage <= 3 && highest_stage >= 3) {
				if (stage == 3) {
					level = properties->level_2_value;
					break;
				}
				level = properties->level_3_value;
				break;
			}
			stage3:
			if (properties->loop_2 && lowest_stage <= 2 && highest_stage >= 2) {
				if (stage == 2) {
					level = properties->level_1_value;
					break;
				}
				level = properties->level_2_value;
				break;
			}
			stage2:
			if (properties->loop_1 && lowest_stage <= 1 && highest_stage >= 1) {
				if (stage == 1) {
					level = 0.0;
					break;
				}
				level = properties->level_1_value;
				break;
			}
			count++;
		}
		return level;
	}
	else if (loop) {
		switch (stage) {
			case 8:
				if (properties->loop_7) {
					return properties->level_7_value;
				}
			case 7:
				if (properties->loop_6) {
					return properties->level_6_value;
				}
			case 6:
				if (properties->loop_5) {
					return properties->level_5_value;
				}
			case 5:
				if (properties->loop_4) {
					return properties->level_4_value;
				}
			case 4:
				if (properties->loop_3) {
					return properties->level_3_value;
				}
			case 3:
				if (properties->loop_2) {
					return properties->level_2_value;
				}
			case 2:
				if (properties->loop_1) {
					return properties->level_1_value;
				}
		}
		return 0.0;
	}
	else {
		if (stage == 1) {
			return 0.0;
		}
		else if (stage == 2) {
			return properties->level_1_value;
		}
		else if (stage == 3) {
			return properties->level_2_value;
		}
		else if (stage == 4) {
			return properties->level_3_value;
		}
		else if (stage == 5) {
			return properties->level_4_value;
		}
		else if (stage == 6) {
			return properties->level_5_value;
		}
		else if (stage == 7) {
			return properties->level_6_value;
		}
		else if (stage == 8) {
			return properties->level_7_value;
		}
		else {
			WriteDebug("Error in start_level_lookup\n");
			return 0.0;
		}
	}
}

inline double dsp_t::finish_level_lookup(int stage) {
	return finish_levels[stage-1];
}

void dsp_t::get_finish_levels(void) {
	finish_levels[0] = properties->level_1_value;
	finish_levels[1] = properties->level_2_value;
	finish_levels[2] = properties->level_3_value;
	finish_levels[3] = properties->level_4_value;
	finish_levels[4] = properties->level_5_value;
	finish_levels[5] = properties->level_6_value;
	finish_levels[6] = properties->level_7_value;
	finish_levels[7] = properties->level_8_value;
}

inline double dsp_t::waveform_lookup(int me, double now, double incr, bool loop, int lowest_stage, int highest_stage, double sustain_level, double init_level) {
	double value = 0.0;
	double start_time = 0.0;
	double end_time = 0.0;
	double start_level = 0.0;
	double end_level = 0.0;
	double curve = 0;
	bool found = false;
	double two_incr = 2*incr;
	// try stage 1
	if (!loop || (properties->loop_1 && two_incr < time_value_1 && lowest_stage <= 1 && highest_stage >= 1)) {
		start_time = end_time;
		end_time += time_value_1;
		if (init_level >= 0 && properties->attack_mode == ATTACK_MODE_ADAPTIVE) {
			start_level = init_level;
		}
		else {
			start_level = start_level_lookup(1, loop, lowest_stage, highest_stage);
		}
		end_level = properties->level_1_value;
	}
	if (!found && now < end_time) {
		// stage 1
		curve = properties->curve_1_value;
		found = true;
	}
	else if (!found) {
		// try stage 2
		if (!loop || (properties->loop_2 && two_incr < time_value_2 && lowest_stage <= 2 && highest_stage >= 2)) {
			start_time = end_time;
			end_time += time_value_2;
			if (sustain_level >= 0 && properties->sustain_value == 1 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(2, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_2_value;
		}
	}
	if (!found && now < end_time) {
		// stage 2
		curve = properties->curve_2_value;
		found = true;
	}
	else if (!found) {
		// try stage 3
		if (!loop || (properties->loop_3 && two_incr < time_value_3 && lowest_stage <= 3 && highest_stage >= 3)) {
			start_time = end_time;
			end_time += time_value_3;
			if (sustain_level >= 0 && properties->sustain_value == 2 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(3, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_3_value;
		}
	}
	if (!found && now < end_time) {
		// stage 3
		curve = properties->curve_3_value;
		found = true;
	}
	else if (!found) {
		// try stage 4
		if (!loop || (properties->loop_4 && two_incr < time_value_4 && lowest_stage <= 4 && highest_stage >= 4)) {
			start_time = end_time;
			end_time += time_value_4;
			if (sustain_level >= 0 && properties->sustain_value == 3 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(4, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_4_value;
		}
	}
	if (!found && now < end_time) {
		// stage 4
		curve = properties->curve_4_value;
		found = true;
	}
	else if (!found) {
		// try stage 5
		if (!loop || (properties->loop_5 && two_incr < time_value_5 && lowest_stage <= 5 && highest_stage >= 5)) {
			start_time = end_time;
			end_time += time_value_5;
			if (sustain_level >= 0 && properties->sustain_value == 4 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(5, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_5_value;
		}
	}
	if (!found && now < end_time) {
		// stage 5
		curve = properties->curve_5_value;
		found = true;
	}
	else if (!found) {
		// try stage 6
		if (!loop || (properties->loop_6 && two_incr < time_value_6 && lowest_stage <= 6 && highest_stage >= 6)) {
			start_time = end_time;
			end_time += time_value_6;
			if (sustain_level >= 0 && properties->sustain_value == 5 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(6, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_6_value;
		}
	}
	if (!found && now < end_time) {
		// stage 6
		curve = properties->curve_6_value;
		found = true;
	}
	else if (!found) {
		// try stage 7
		if (!loop || (properties->loop_7 && two_incr < time_value_7 && lowest_stage <= 7 && highest_stage >= 7)) {
			start_time = end_time;
			end_time += time_value_7;
			if (sustain_level >= 0 && properties->sustain_value == 6 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(7, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_7_value;
		}
	}
	if (!found && now < end_time) {
		// stage 7
		curve = properties->curve_7_value;
		found = true;
	}
	else if (!found) {
		// try stage 8
		if (!loop || (properties->loop_8 && two_incr < time_value_8 && lowest_stage <= 8 && highest_stage >= 8)) {
			start_time = end_time;
			end_time += time_value_8;
			if (sustain_level >= 0 && properties->sustain_value == 7 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/){
				start_level = sustain_level;
			}
			else {
				start_level = start_level_lookup(8, loop, lowest_stage, highest_stage);
			}
			end_level = properties->level_8_value;
		}
	}
	if (!found && now < end_time) {
		// stage 8
		curve = properties->curve_8_value;
		//found = true;
	}
	else if (!found) {
		// beyond stage 8
		WriteDebug("Error in waveform_lookup, now=%f, end_time=%f\n", now, end_time);
		return 0.0;
	}
	if (curve < 0.1 && curve > -0.1) {
		// linear curve
		value = 0.01*(start_level + (end_level - start_level)*(now - start_time)/(end_time - start_time));
	}
	else if (curve < 0.0) {
		// down curve
		double c = -curve/8.0;
		double exp_c;
		bool curve_change = false;
		if (curve == curve_prev[me]) {
			exp_c = exp_c_prev[me];
		}
		else {
			exp_c = exp(c);
			exp_c_prev[me] = exp_c;
			curve_prev[me] = curve;
			//curve_change = true;
		}
		if (true || start_time != start_time_prev[me] || exp_opt[me] == 0.0 || curve_change) {
			double t = now - start_time;
			exp_opt[me] = exp(t*c/(end_time - start_time));
			start_time_prev[me] = start_time;
		}
		else {
			// mathworld.wolfram.com/ExponentialGrowth.html
			double lambda = c/(end_time - start_time);
			double dt = now - nows_prev[me];
			double dN = lambda*exp_opt[me]*dt;
			exp_opt[me] += dN;
		}
		value = 0.01*(start_level + (end_level - start_level)*(exp_opt[me] - 1.0)/(exp_c - 1.0));
		nows_prev[me] = now;
	}
	else {
		// up curve
		double c = curve/8.0;
		double exp_neg_c;
		bool curve_change = false;
		if (curve == curve_prev[me]) {
			exp_neg_c = exp_neg_c_prev[me];
		}
		else {
			exp_neg_c = exp(-c);
			exp_neg_c_prev[me] = exp_neg_c;
			curve_prev[me] = curve;
			//curve_change = true;
		}
		if (true || start_time != start_time_prev[me] || exp_opt[me] == 0.0 || curve_change) {
			double t = now - start_time;
			exp_opt[me] = exp(-t*c/(end_time - start_time));
			start_time_prev[me] = start_time;
		}
		else {
			// mathworld.wolfram.com/ExponentialGrowth.html
			double lambda = -c/(end_time - start_time);
			double dt = now - nows_prev[me];
			double dN = lambda*exp_opt[me]*dt;
			exp_opt[me] += dN;
		}
		double end_val = exp_neg_c;
		value = 0.01*(end_level + (start_level - end_level)*(exp_opt[me] - end_val)/(1.0 - end_val));
		nows_prev[me] = now;
	}
	return value;
}

inline int dsp_t::stage_lookup(double now, double incr, bool loop) {
	double two_incr = 2*incr;
	double end_time = 0.0;
	if (!loop || (properties->loop_1 && two_incr < time_value_1)) {
		end_time += time_value_1;
	}
	if (now < end_time) {
		return 1;
	}
	if (!loop || (properties->loop_2 && two_incr < time_value_2)) {
		end_time += time_value_2;
	}
	if (now < end_time) {
		return 2;
	}
	if (!loop || (properties->loop_3 && two_incr < time_value_3)) {
		end_time += time_value_3;
	}
	if (now < end_time) {
		return 3;
	}
	if (!loop || (properties->loop_4 && two_incr < time_value_4)) {
		end_time += time_value_4;
	}
	if (now < end_time) {
		return 4;
	}
	if (!loop || (properties->loop_5 && two_incr < time_value_5)) {
		end_time += time_value_5;
	}
	if (now < end_time) {
		return 5;
	}
	if (!loop || (properties->loop_6 && two_incr < time_value_6)) {
		end_time += time_value_6;
	}
	if (now < end_time) {
		return 6;
	}
	if (!loop || (properties->loop_7 && two_incr < time_value_7)) {
		end_time += time_value_7;
	}
	if (now < end_time) {
		return 7;
	}
	if (!loop || (properties->loop_8 && two_incr < time_value_8)) {
		end_time += time_value_8;
	}
	if (now < end_time) {
		return 8;
	}
	return -1;
}

inline double dsp_t::start_time_lookup(double now, double incr, bool loop) {
	double two_incr = 2*incr;
	double start_time = 0.0;
	double end_time = 0.0;
	if (!loop || (properties->loop_1 && two_incr < time_value_1)) {
		end_time += time_value_1;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_2 && two_incr < time_value_2)) {
		start_time = end_time;
		end_time += time_value_2;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_3 && two_incr < time_value_3)) {
		start_time = end_time;
		end_time += time_value_3;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_4 && two_incr < time_value_4)) {
		start_time = end_time;
		end_time += time_value_4;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_5 && two_incr < time_value_5)) {
		start_time = end_time;
		end_time += time_value_5;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_6 && two_incr < time_value_6)) {
		start_time = end_time;
		end_time += time_value_6;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_7 && two_incr < time_value_7)) {
		start_time = end_time;
		end_time += time_value_7;
	}
	if (now < end_time) {
		return start_time;
	}
	if (!loop || (properties->loop_8 && two_incr < time_value_8)) {
		start_time = end_time;
		end_time += time_value_8;
	}
	if (now < end_time) {
		return start_time;
	}
	return -1.0;
}

inline double dsp_t::start_time_lookup(int stage, double incr, bool loop) {
	double two_incr = 2*incr;
	double start_time = 0.0;
	double end_time = 0.0;
	if (!loop || (properties->loop_1 && two_incr < time_value_1)) {
		end_time += time_value_1;
	}
	if (stage == 1) {
		return start_time;
	}
	if (!loop || (properties->loop_2 && two_incr < time_value_2)) {
		start_time = end_time;
		end_time += time_value_2;
	}
	if (stage == 2) {
		return start_time;
	}
	if (!loop || (properties->loop_3 && two_incr < time_value_3)) {
		start_time = end_time;
		end_time += time_value_3;
	}
	if (stage == 3) {
		return start_time;
	}
	if (!loop || (properties->loop_4 && two_incr < time_value_4)) {
		start_time = end_time;
		end_time += time_value_4;
	}
	if (stage == 4) {
		return start_time;
	}
	if (!loop || (properties->loop_5 && two_incr < time_value_5)) {
		start_time = end_time;
		end_time += time_value_5;
	}
	if (stage == 5) {
		return start_time;
	}
	if (!loop || (properties->loop_6 && two_incr < time_value_6)) {
		start_time = end_time;
		end_time += time_value_6;
	}
	if (stage == 6) {
		return start_time;
	}
	if (!loop || (properties->loop_7 && two_incr < time_value_7)) {
		start_time = end_time;
		end_time += time_value_7;
	}
	if (stage == 7) {
		return start_time;
	}
	if (!loop || (properties->loop_8 && two_incr < time_value_8)) {
		start_time = end_time;
		//end_time += time_value_8;
	}
	if (stage == 8) {
		return start_time;
	}
	return -1.0;
}

inline double dsp_t::end_time_lookup(double now, double incr, bool loop) {
	double two_incr = 2*incr;
	double end_time = 0.0;
	if (!loop || (properties->loop_1 && two_incr < time_value_1)) {
		end_time += time_value_1;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_2 && two_incr < time_value_2)) {
		end_time += time_value_2;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_3 && two_incr < time_value_3)) {
		end_time += time_value_3;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_4 && two_incr < time_value_4)) {
		end_time += time_value_4;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_5 && two_incr < time_value_5)) {
		end_time += time_value_5;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_6 && two_incr < time_value_6)) {
		end_time += time_value_6;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_7 && two_incr < time_value_7)) {
		end_time += time_value_7;
	}
	if (now < end_time) {
		return end_time;
	}
	if (!loop || (properties->loop_8 && two_incr < time_value_8)) {
		end_time += time_value_8;
	}
	if (now < end_time) {
		return end_time;
	}
	return -1.0;
}

inline double dsp_t::end_time_lookup(int stage, double incr, bool loop) {
	double two_incr = 2*incr;
	double end_time = 0.0;
	if (!loop || (properties->loop_1 && two_incr < time_value_1)) {
		end_time += time_value_1;
	}
	if (stage == 1) {
		return end_time;
	}
	if (!loop || (properties->loop_2 && two_incr < time_value_2)) {
		end_time += time_value_2;
	}
	if (stage == 2) {
		return end_time;
	}
	if (!loop || (properties->loop_3 && two_incr < time_value_3)) {
		end_time += time_value_3;
	}
	if (stage == 3) {
		return end_time;
	}
	if (!loop || (properties->loop_4 && two_incr < time_value_4)) {
		end_time += time_value_4;
	}
	if (stage == 4) {
		return end_time;
	}
	if (!loop || (properties->loop_5 && two_incr < time_value_5)) {
		end_time += time_value_5;
	}
	if (stage == 5) {
		return end_time;
	}
	if (!loop || (properties->loop_6 && two_incr < time_value_6)) {
		end_time += time_value_6;
	}
	if (stage == 6) {
		return end_time;
	}
	if (!loop || (properties->loop_7 && two_incr < time_value_7)) {
		end_time += time_value_7;
	}
	if (stage == 7) {
		return end_time;
	}
	if (!loop || (properties->loop_8 && two_incr < time_value_8)) {
		end_time += time_value_8;
	}
	if (stage == 8) {
		return end_time;
	}
	return -1.0;
}

double dsp_t::curve_lookup(int stage) {
	switch (stage) {
		case 1:
			return properties->curve_1_value;
		case 2:
			return properties->curve_2_value;
		case 3:
			return properties->curve_3_value;
		case 4:
			return properties->curve_4_value;
		case 5:
			return properties->curve_5_value;
		case 6:
			return properties->curve_6_value;
		case 7:
			return properties->curve_7_value;
		case 8:
			return properties->curve_8_value;
	}
	return 0.0;
}

double dsp_t::calculate_loop_time(double incr, int lowest_stage, int highest_stage) {
	double two_incr = 2*incr;
	// calculate loop time
	double loop_time = 0.0;
	if (properties->loop_1 && two_incr < time_value_1 && lowest_stage <= 1 && highest_stage >= 1) {
		loop_time += time_value_1;
	}
	if (properties->loop_2 && two_incr < time_value_2 && lowest_stage <= 2 && highest_stage >= 2) {
		loop_time += time_value_2;
	}
	if (properties->loop_3 && two_incr < time_value_3 && lowest_stage <= 3 && highest_stage >= 3) {
		loop_time += time_value_3;
	}
	if (properties->loop_4 && two_incr < time_value_4 && lowest_stage <= 4 && highest_stage >= 4) {
		loop_time += time_value_4;
	}
	if (properties->loop_5 && two_incr < time_value_5 && lowest_stage <= 5 && highest_stage >= 5) {
		loop_time += time_value_5;
	}
	if (properties->loop_6 && two_incr < time_value_6 && lowest_stage <= 6 && highest_stage >= 6) {
		loop_time += time_value_6;
	}
	if (properties->loop_7 && two_incr < time_value_7 && lowest_stage <= 7 && highest_stage >= 7) {
		loop_time += time_value_7;
	}
	if (properties->loop_8 && two_incr < time_value_8 && lowest_stage <= 8 && highest_stage >= 8) {
		loop_time += time_value_8;
	}
	return loop_time;
}

double dsp_t::calculate_total_time(int lowest_stage, int highest_stage) {
	// calculate total time
	double total_time = 0.0;
	if (lowest_stage <= 1 && highest_stage >= 1) {
		total_time += time_value_1;
	}
	if (lowest_stage <= 2 && highest_stage >= 2) {
		total_time += time_value_2;
	}
	if (lowest_stage <= 3 && highest_stage >= 3) {
		total_time += time_value_3;
	}
	if (lowest_stage <= 4 && highest_stage >= 4) {
		total_time += time_value_4;
	}
	if (lowest_stage <= 5 && highest_stage >= 5) {
		total_time += time_value_5;
	}
	if (lowest_stage <= 6 && highest_stage >= 6) {
		total_time += time_value_6;
	}
	if (lowest_stage <= 7 && highest_stage >= 7) {
		total_time += time_value_7;
	}
	if (lowest_stage <= 8 && highest_stage >= 8) {
		total_time += time_value_8;
	}
	return total_time;
}

void dsp_t::gate_check(void) {
	if (properties->mode != MODE_HIGH_FREQUENCY) {
		if (cv_in_gate_value[0] && cv_in_gate_value[0] != cv_in_gate_value_prev[0]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[0] == 0) {
				nows[AUDIO_OUT_1] = 0.0;
				phase[AUDIO_OUT_1] = 0;
				stage_number[AUDIO_OUT_1] = 1;
				stage_fraction[AUDIO_OUT_1] = 0.0;
				velocities[AUDIO_OUT_1] = cv_in_gate_value[0];
			}
		}
		if (cv_in_gate_value[1] && cv_in_gate_value[1] != cv_in_gate_value_prev[1]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[1] == 0) {
				nows[AUDIO_OUT_2] = 0.0;
				phase[AUDIO_OUT_2] = 0;
				stage_number[AUDIO_OUT_2] = 1;
				stage_fraction[AUDIO_OUT_2] = 0.0;
				velocities[AUDIO_OUT_2] = cv_in_gate_value[1];
			}
		}
		if (cv_in_gate_value[2] && cv_in_gate_value[2] != cv_in_gate_value_prev[2]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[2] == 0) {
				nows[AUDIO_OUT_3] = 0.0;
				phase[AUDIO_OUT_3] = 0;
				stage_number[AUDIO_OUT_3] = 1;
				stage_fraction[AUDIO_OUT_3] = 0.0;
				velocities[AUDIO_OUT_3] = cv_in_gate_value[2];
			}
		}
		if (cv_in_gate_value[3] && cv_in_gate_value[3] != cv_in_gate_value_prev[3]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[3] == 0) {
				nows[AUDIO_OUT_4] = 0.0;
				phase[AUDIO_OUT_4] = 0;
				stage_number[AUDIO_OUT_4] = 1;
				stage_fraction[AUDIO_OUT_4] = 0.0;
				velocities[AUDIO_OUT_4] = cv_in_gate_value[3];
			}
		}
		if (cv_in_gate_value[4] && cv_in_gate_value[4] != cv_in_gate_value_prev[4]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[4] == 0) {
				nows[AUDIO_OUT_5] = 0.0;
				phase[AUDIO_OUT_5] = 0;
				stage_number[AUDIO_OUT_5] = 1;
				stage_fraction[AUDIO_OUT_5] = 0.0;
				velocities[AUDIO_OUT_5] = cv_in_gate_value[4];
			}
		}
		if (cv_in_gate_value[5] && cv_in_gate_value[5] != cv_in_gate_value_prev[5]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[5] == 0) {
				nows[AUDIO_OUT_6] = 0.0;
				phase[AUDIO_OUT_6] = 0;
				stage_number[AUDIO_OUT_6] = 1;
				stage_fraction[AUDIO_OUT_6] = 0.0;
				velocities[AUDIO_OUT_6] = cv_in_gate_value[5];
			}
		}
		if (cv_in_gate_value[6] && cv_in_gate_value[6] != cv_in_gate_value_prev[6]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[6] == 0) {
				nows[AUDIO_OUT_7] = 0.0;
				phase[AUDIO_OUT_7] = 0;
				stage_number[AUDIO_OUT_7] = 1;
				stage_fraction[AUDIO_OUT_7] = 0.0;
				velocities[AUDIO_OUT_7] = cv_in_gate_value[6];
			}
		}
		if (cv_in_gate_value[7] && cv_in_gate_value[7] != cv_in_gate_value_prev[7]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[7] == 0) {
				nows[AUDIO_OUT_8] = 0.0;
				phase[AUDIO_OUT_8] = 0;
				stage_number[AUDIO_OUT_8] = 1;
				stage_fraction[AUDIO_OUT_8] = 0.0;
				velocities[AUDIO_OUT_8] = cv_in_gate_value[7];
			}
		}
		if (cv_in_gate_value[8] && cv_in_gate_value[8] != cv_in_gate_value_prev[8]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || cv_in_gate_value_prev[8] == 0) {
				nows[AUDIO_OUT_MONO] = 0.0;
				phase[AUDIO_OUT_MONO] = 0;
				stage_number[AUDIO_OUT_MONO] = 1;
				stage_fraction[AUDIO_OUT_MONO] = 0.0;
				velocities[AUDIO_OUT_MONO] = cv_in_gate_value[8];
			}
		}
		if (midi_num[AUDIO_OUT_MONO] && midi_num[AUDIO_OUT_MONO] != midi_num_prev[AUDIO_OUT_MONO]) {
			if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER || midi_num_prev[AUDIO_OUT_MONO] == 0) {
				nows[AUDIO_OUT_MONO] = 0.0;
				phase[AUDIO_OUT_MONO] = 0;
				stage_number[AUDIO_OUT_MONO] = 1;
				stage_fraction[AUDIO_OUT_MONO] = 0.0;
				velocities[AUDIO_OUT_MONO] = cv_in_gate_value[8];
			}
		}
		for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
			cv_in_gate_value_prev[i] = cv_in_gate_value[i];
			midi_num_prev[i] = midi_num[i];
		}
	}
}

bool dsp_t::valid_stage(int stage, double incr) {
	double two_incr = 2*incr;
	if (stage == 1 && properties->loop_1 && two_incr < time_value_1) {
		return true;
	}
	if (stage == 2 && properties->loop_2 && two_incr < time_value_2) {
		return true;
	}
	if (stage == 3 && properties->loop_3 && two_incr < time_value_3) {
		return true;
	}
	if (stage == 4 && properties->loop_4 && two_incr < time_value_4) {
		return true;
	}
	if (stage == 5 && properties->loop_5 && two_incr < time_value_5) {
		return true;
	}
	if (stage == 6 && properties->loop_6 && two_incr < time_value_6) {
		return true;
	}
	if (stage == 7 && properties->loop_7 && two_incr < time_value_7) {
		return true;
	}
	if (stage == 8 && properties->loop_8 && two_incr < time_value_8) {
		return true;
	}
	return false;
}

double dsp_t::hf_tuning(int me) {
	switch(me) {
		case 1:
			return properties->audio_out_1_tuning_value;
		case 2:
			return properties->audio_out_2_tuning_value;
		case 3:
			return properties->audio_out_3_tuning_value;
		case 4:
			return properties->audio_out_4_tuning_value;
		case 5:
			return properties->audio_out_5_tuning_value;
		case 6:
			return properties->audio_out_6_tuning_value;
		case 7:
			return properties->audio_out_7_tuning_value;
		case 8:
			return properties->audio_out_8_tuning_value;
	}
	return 0.0;
}

double dsp_t::hf_waveform_tick(int me) {
	double frequency = frequencies_with_drift[me];
	frequency += 24000*fm_signal;
	int oversample_factor;
	if (properties->system_sample_rate <= 48000) {
		oversample_factor = 2;
	}
	else {
		oversample_factor = 1;
	}
	double loop_time = calculate_loop_time(0.0, 1, 8);
	if (loop_time == 0) {
		return 0;
	}
	double incr = 0.0;
	double loop_time_prev;
	do {
		loop_time_prev = loop_time; // small
		// account for loop time and midi note
		incr = frequency*loop_time/(oversample_factor*properties->system_sample_rate); // small
		loop_time = calculate_loop_time(fabs(incr), 1, 8); // big
	} while (loop_time < loop_time_prev);
	double lookup_incr = fabs(incr);
	if (loop_time > loop_time_prev) {
		lookup_incr = frequency*loop_time/(oversample_factor*properties->system_sample_rate); // big
		//WriteDebug("incr=%f, lookup_incr=%f, loop_time=%f, loop_time_prev=%f\n", incr, lookup_incr, loop_time, loop_time_prev);
		loop_time = loop_time_prev;
	}
	// calculate stage fraction
	double cur_stage_start = start_time_lookup(stage_number[me], lookup_incr, true);
	double cur_stage_end = end_time_lookup(stage_number[me], lookup_incr, true);
	double new_stage_fraction = (nows[me] - cur_stage_start)/(cur_stage_end - cur_stage_start);
	if (valid_stage(stage_number[me], lookup_incr)) {
		if (new_stage_fraction != stage_fraction[me]) {
			nows[me] = cur_stage_start + stage_fraction[me]*(cur_stage_end - cur_stage_start);
			timesBuffer[me]->popSample();
			timesBuffer[me]->popSample();
			timesBuffer[me]->popSample();
			double time_0;
			double time_1;
			double time_2;
			time_2 = nows[me] - incr;
			if (time_2 < 0.0) {
				time_2 += loop_time;
			}
			if (time_2 > loop_time) {
				time_2 -= loop_time;
			}
			time_1 = time_2 - incr;
			if (time_1 < 0.0) {
				time_1 += loop_time;
			}
			if (time_1 > loop_time) {
				time_1 -= loop_time;
			}
			time_0 = time_1 - incr;
			if (time_0 < 0.0) {
				time_0 += loop_time;
			}
			if (time_0 > loop_time) {
				time_0 -= loop_time;
			}
			timesBuffer[me]->pushSample(time_0);
			timesBuffer[me]->pushSample(time_1);
			timesBuffer[me]->pushSample(time_2);
		}
	}
	else {
		//int new_stage_number = stage_lookup(nows[me], lookup_incr, true);
		//WriteDebug("Invalid Stage: %d, %d\n", stage_number[me], new_stage_number);
	}
	for (int i = 0; i < oversample_factor; i++) {
		double waveform = 0.0;
		if (loop_time > 0.0) {
			waveform = waveform_lookup(me, nows[me], lookup_incr, true, 1, 8);
		}
		while (waveSamples[me]->offset() < 4) { // move
			waveSamples[me]->pushSample(waveform);
		}
		while (timesBuffer[me]->offset() < 4) {
			timesBuffer[me]->pushSample(nows[me]);
		}
		double diff_10 = waveSamples[me]->readSample(1) - waveSamples[me]->readSample(0);
		double diff_21 = waveSamples[me]->readSample(2) - waveSamples[me]->readSample(1);
		double diff_32 = waveSamples[me]->readSample(3) - waveSamples[me]->readSample(2);
		double closest_time_0 = start_time_lookup(timesBuffer[me]->readSample(0), lookup_incr, true);
		double closest_time_1 = start_time_lookup(timesBuffer[me]->readSample(1), lookup_incr, true);
		double closest_time_2 = start_time_lookup(timesBuffer[me]->readSample(2), lookup_incr, true);
		double closest_time_3 = start_time_lookup(timesBuffer[me]->readSample(3), lookup_incr, true);
		int stage_0 = stage_lookup(closest_time_0, lookup_incr, true);
		int stage_1 = stage_lookup(closest_time_1, lookup_incr, true);
		int stage_2 = stage_lookup(closest_time_2, lookup_incr, true);
		int stage_3 = stage_lookup(closest_time_3, lookup_incr, true);
		double a_21 = 0.01*(start_level_lookup(stage_2, true, 1, 8) - finish_level_lookup(stage_1));
		if (a_21 != 0.0 && fabs(diff_21)/fabs(a_21) > 0.5) {
			double sample_0 = waveSamples[me]->popSample();
			double sample_1 = waveSamples[me]->popSample();
			double sample_2 = waveSamples[me]->popSample();
			double sample_3 = waveSamples[me]->popSample();

			double t;
			if (incr > 0) {
				t = timesBuffer[me]->readSample(2) - closest_time_2;
			}
			else {
				t = timesBuffer[me]->readSample(1) - closest_time_2;
			}
			double d = t/fabs(incr);
			if (d >= 0.0 && d <= 1.0) {
				//WriteDebug("Blep: d=%f, %f, %f, %f, %f, %f, %f, %f\n", d, a_21, fabs(diff_21)/fabs(a_21), properties->level_8_filtered, sample_0, sample_1, sample_2, sample_3);
				// modify 0, 1, 2, 3
				// lagrange
				if (incr > 0) {
					sample_0 += a_21*(d*d*d*d/24 - d*d/12);
					sample_1 += a_21*(-d*d*d*d/8 + d*d*d/6 + d*d/2 - 1.0/24);
					sample_2 += a_21*(d*d*d*d/8 - d*d*d/3 - d*d/4 + d - 1.0/2);
					sample_3 += a_21*(-d*d*d*d/24 + d*d*d/6 - d*d/6 + 1.0/24);
				}
				else {
					sample_3 += a_21*(d*d*d*d/24 - d*d/12);
					sample_2 += a_21*(-d*d*d*d/8 + d*d*d/6 + d*d/2 - 1.0/24);
					sample_1 += a_21*(d*d*d*d/8 - d*d*d/3 - d*d/4 + d - 1.0/2);
					sample_0 += a_21*(-d*d*d*d/24 + d*d*d/6 - d*d/6 + 1.0/24);
				}
				// B-spline
				//sample_0 += a_21*(d*d*d*d/24);
				//sample_1 += a_21*(-d*d*d*d/8 + d*d*d/6 + d*d/4 + d/6 + 1.0/24);
				//sample_2 += a_21*(d*d*d*d/8 - d*d*d/3 + 2*d/3 - 1.0/2);
				//sample_3 += a_21*(-d*d*d*d/24 + d*d*d/6 - d*d/4 + d/6 - 1.0/24);
			}
			else {
				//WriteDebug("Fractional Delay error: d=%f, %f, %f, %f, %f, %f, %f, %f, %f\n", d, sample_0, sample_1, sample_2, sample_3, timesBuffer[me]->readSample(2), closest_time_1, closest_time_2, incr);
				// don't modify
			}

			waveSamples[me]->pushSample(sample_0);
			waveSamples[me]->pushSample(sample_1);
			waveSamples[me]->pushSample(sample_2);
			waveSamples[me]->pushSample(sample_3);
		}
		else if (diff_10 < 0.0 && diff_32 > 0.0 && fabs(curve_lookup(stage_0)) < 5.0 && fabs(curve_lookup(stage_3)) < 5.0)  {
			// only if straight lines
			// bottom corner
			double sample_0 = waveSamples[me]->popSample();
			double sample_1 = waveSamples[me]->popSample();
			double sample_2 = waveSamples[me]->popSample();
			double sample_3 = waveSamples[me]->popSample();

			double t;
			if (incr > 0) {
				t = timesBuffer[me]->readSample(2) - closest_time_2;
			}
			else {
				closest_time_2 = end_time_lookup(stage_2, lookup_incr, true);
				t = timesBuffer[me]->readSample(2) - closest_time_2;
				if (closest_time_2 == loop_time) {
					closest_time_2 = 0;
				}
			}
			double d = t/incr;
			if (d >= 0.0 && d <= 1.0) {
				double left_time = closest_time_2-incr;
				if (left_time < 0.0) {
					left_time += loop_time;
				}
				if (left_time > loop_time) {
					left_time -= loop_time;
				}
				double right_time = closest_time_2+incr;
				if (right_time < 0.0) {
					right_time += loop_time;
				}
				if (right_time > loop_time) {
					right_time -= loop_time;
				}
				double l0 = waveform_lookup(me, left_time, lookup_incr, true, 1, 8);
				double l1 = waveform_lookup(me, closest_time_2, lookup_incr, true, 1, 8);
				double l2 = waveform_lookup(me, right_time, lookup_incr, true, 1, 8);
				double slope_right = l2 - l1;
				double slope_left = l1 - l0;
				//WriteDebug("Neg to Pos: %f, %f, %f, %f, %f\n", diff_10, diff_32, slope_left, slope_right, closest_time_2);
				//WriteDebug("Neg to Pos: d=%f, %f, %f, %f, %f\n", d, sample_0, sample_1, sample_2, sample_3);
				sample_0 = slope_right*(d*d*d*d*d/120 - d*d*d/36);
				sample_1 = slope_right*(-d*d*d*d*d/40 + d*d*d*d/24 + d*d*d/6 - d/24 - 7.0/360);
				sample_2 = slope_right*(d*d*d*d*d/40 - d*d*d*d/12 - d*d*d/12 + d*d/2 + d/2 + 11.0/90);
				sample_3 = slope_right*(-d*d*d*d*d/120 + d*d*d*d/24 - d*d*d/18 + 25*d/24 + 353.0/360);
				d = 1 - d;
				sample_0 += -slope_left*(-d*d*d*d*d/120 + d*d*d*d/24 - d*d*d/18 + 25*d/24 + 353.0/360);
				sample_1 += -slope_left*(d*d*d*d*d/40 - d*d*d*d/12 - d*d*d/12 + d*d/2 + d/2 + 11.0/90);
				sample_2 += -slope_left*(-d*d*d*d*d/40 + d*d*d*d/24 + d*d*d/6 - d/24 - 7.0/360);
				sample_3 += -slope_left*(d*d*d*d*d/120 - d*d*d/36);
				sample_0 = l1 + sample_0;
				sample_1 = l1 + sample_1;
				sample_2 = l1 + sample_2;
				sample_3 = l1 + sample_3;
			}
			waveSamples[me]->pushSample(sample_0);
			waveSamples[me]->pushSample(sample_1);
			waveSamples[me]->pushSample(sample_2);
			waveSamples[me]->pushSample(sample_3);
		}
		else if (diff_10 > 0.0 && diff_32 < 0.0 && fabs(curve_lookup(stage_0)) < 5.0 && fabs(curve_lookup(stage_3)) < 5.0) {
			// top corner
			double sample_0 = waveSamples[me]->popSample();
			double sample_1 = waveSamples[me]->popSample();
			double sample_2 = waveSamples[me]->popSample();
			double sample_3 = waveSamples[me]->popSample();

			double t;
			if (incr > 0) {
				t = timesBuffer[me]->readSample(2) - closest_time_2;
			}
			else {
				closest_time_2 = end_time_lookup(stage_2, lookup_incr, true);
				t = timesBuffer[me]->readSample(2) - closest_time_2;
				if (closest_time_2 == loop_time) {
					closest_time_2 = 0;
				}
			}
			double d = t/incr;
			if (d >= 0.0 && d <= 1.0) {
				double left_time = closest_time_2-incr;
				if (left_time < 0.0) {
					left_time += loop_time;
				}
				if (left_time > loop_time) {
					left_time -= loop_time;
				}
				double right_time = closest_time_2+incr;
				if (right_time < 0.0) {
					right_time += loop_time;
				}
				if (right_time > loop_time) {
					right_time -= loop_time;
				}
				double l0 = waveform_lookup(me, left_time, lookup_incr, true, 1, 8);
				double l1 = waveform_lookup(me, closest_time_2, lookup_incr, true, 1, 8);
				double l2 = waveform_lookup(me, right_time, lookup_incr, true, 1, 8);
				double slope_right = l2 - l1;
				double slope_left = l1 - l0;
				//WriteDebug("Pos to Neg: %f, %f, %f, %f\n", diff_10, diff_32, slope_left, slope_right);
				//WriteDebug("Pos to Neg 1: d=%f, %f, %f, %f, %f, %f, %f\n", d, sample_0, sample_1, sample_2, sample_3, slope_left, slope_right);
				sample_0 = -slope_right*(d*d*d*d*d/120 - d*d*d/36);
				sample_1 = -slope_right*(-d*d*d*d*d/40 + d*d*d*d/24 + d*d*d/6 - d/24 - 7.0/360);
				sample_2 = -slope_right*(d*d*d*d*d/40 - d*d*d*d/12 - d*d*d/12 + d*d/2 + d/2 + 11.0/90);
				sample_3 = -slope_right*(-d*d*d*d*d/120 + d*d*d*d/24 - d*d*d/18 + 25*d/24 + 353.0/360);
				d = 1 - d;
				sample_0 += slope_left*(-d*d*d*d*d/120 + d*d*d*d/24 - d*d*d/18 + 25*d/24 + 353.0/360);
				sample_1 += slope_left*(d*d*d*d*d/40 - d*d*d*d/12 - d*d*d/12 + d*d/2 + d/2 + 11.0/90);
				sample_2 += slope_left*(-d*d*d*d*d/40 + d*d*d*d/24 + d*d*d/6 - d/24 - 7.0/360);
				sample_3 += slope_left*(d*d*d*d*d/120 - d*d*d/36);
				sample_0 = l1 - sample_0;
				sample_1 = l1 - sample_1;
				sample_2 = l1 - sample_2;
				sample_3 = l1 - sample_3;
				//WriteDebug("Pos to Neg 2: d=%f, %f, %f, %f, %f\n", d, sample_0, sample_1, sample_2, sample_3);
			}

			waveSamples[me]->pushSample(sample_0);
			waveSamples[me]->pushSample(sample_1);
			waveSamples[me]->pushSample(sample_2);
			waveSamples[me]->pushSample(sample_3);
		}
		timesBuffer[me]->popSample();
		// increment time
		if (loop_time > 0.0) {
			nows[me] += incr;
		}
		else {
			nows[me] = 0.0;
		}
		// wrap time
		if (nows[me] > loop_time) {
			nows[me] -= loop_time;
		}
		if (nows[me] < 0.0) {
			nows[me] += loop_time;
		}
		double sample = waveSamples[me]->popSample();
		sample = 2*sample - 1.0;
		if (sample != sample) {
			WriteDebug("Bad Value: %f\n", sample);
			sample = 0;
		}
		upSamples[me]->pushSample(compensation_filter[me]->tick(sample));
	}
	int down_size = resampler->ccrma(properties->system_sample_rate, upSamples[me], downSamples[me], oversample_factor, 1, 1.0/oversample_factor, down, true, &index[me]);
	if (down_size != 1) {
		WriteDebug("Down Size: %d\n", down_size);
	}
	// calculate stage fraction
	double stage_start = start_time_lookup(nows[me], lookup_incr, true);
	double stage_end = end_time_lookup(nows[me], lookup_incr, true);
	stage_fraction[me] = (nows[me]- stage_start)/(stage_end - stage_start);
	stage_number[me] = stage_lookup(nows[me], lookup_incr, true);
	if (properties->smoothing_value != smoothing_value_prev) {
		double cutoff = 5*pow(10, 1 + 2.6*(1 - properties->smoothing_value/127));
		cutoff += 0.03*fabs(frequency);
		smoothing_opt = exp(-2*PI*cutoff/properties->system_sample_rate);
		smoothing_value_prev = properties->smoothing_value;
	}
	return 0.9*smoother[me]->tick(properties->system_sample_rate, downSamples[me]->popSample(), smoothing_opt);
	//return upSamples[me]->popSample(); // waveform
}

double dsp_t::lf_waveform_tick(int me, bool held) {
	double total_time = 0.0;
	total_time += time_value_1 + time_value_2 + time_value_3 + time_value_4;
	total_time += time_value_5 + time_value_6 + time_value_7 + time_value_8;
	double incr = (double)BATCH_SIZE/properties->system_sample_rate;
	if (properties->mode == MODE_FIT && properties->trigger_mode == TRIGGER_MODE_HOLD) {
		double desired_time = get_time_synced(properties->coarse_trim_fit_with_cv+1); // no zero coarse time
		double loop_time = calculate_loop_time(incr, 1, 8);
		incr *= loop_time/desired_time;
	}
	else if (properties->mode == MODE_FIT && phase[me] < 2 && held) {
		double desired_time = get_time_synced(properties->coarse_trim_fit_with_cv+1); // no zero coarse time
		double loop_time = calculate_loop_time(incr, 1, properties->sustain_value);
		if (loop_time > 0.0) {
			incr *= loop_time/desired_time;
		}
		else {
			double first_half_time = calculate_total_time(1, properties->sustain_value);
			incr *= first_half_time/desired_time;
		}
	}
	else if (properties->mode == MODE_FIT && !held) {
		double desired_time = get_time_synced(properties->coarse_trim_fit_with_cv+1); // no zero coarse time
		double loop_time = calculate_loop_time(incr, properties->sustain_value+1, 8);
		if (loop_time > 0.0) {
			incr *= loop_time/desired_time;
		}
		else {
			double second_half_time = calculate_total_time(properties->sustain_value+1, 8);
			incr *= second_half_time/desired_time;
		}
	}
	incr *= pow(2, (properties->note_amount_value/127)*(midi_num[me] - 60)/12);
	if (properties->mode == MODE_LOW_FREQUENCY) {
		incr *= properties->coarse_trim_with_cv_value*properties->fine_trim_with_cv_value;
	}
	else if (properties->mode == MODE_SYNC) {
		double coarse_trim_values[] = { 1.0/10, 1.0/9, 1.0/8, 1.0/7, 1.0/6, 1.0/5, 1.0/4, 1.0/3, 1.0/2,
									    1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
		double coarse_trim_value = coarse_trim_values[properties->coarse_trim_synced_with_cv];
		incr *= coarse_trim_value*properties->fine_trim_with_cv_value;
	}
	else if (properties->mode == MODE_FIT) {
		incr *= properties->fine_trim_with_cv_value;
	}
	double waveform = 0.0;
	double sustain_end_time = end_time_lookup(properties->sustain_value, incr, false);
	// calculate stage fraction
	double cur_stage_start = start_time_lookup(stage_number[me], incr, false);
	double cur_stage_end = end_time_lookup(stage_number[me], incr, false);
	double new_stage_fraction = (nows[me] - cur_stage_start)/(cur_stage_end - cur_stage_start);
	int new_stage_number = stage_lookup(nows[me], incr, false);
	if ((new_stage_fraction != stage_fraction[me] || new_stage_number != stage_number[me]) && held == held_prev[me]) {
		if (stage_number[me] > 0) {
			nows[me] = cur_stage_start + stage_fraction[me]*(cur_stage_end - cur_stage_start);
			//WriteDebug("Fraction Correction: %f, %f, %f, %d, %d\n", stage_fraction, new_stage_fraction, new_stage_fraction - stage_fraction[me], stage_number[me], new_stage_number);
		}
	}
	if (nows[me] == 0.0) {
		init_levels[me] = next_init_levels[me];
	}
	if (properties->trigger_mode == TRIGGER_MODE_HOLD) {
		// loop all
		double loop_time = calculate_loop_time(incr, 1, 8);
		if (loop_time > 0.0) {
			// looping
			waveform = waveform_lookup(me, nows[me], incr, true, 1, 8);
			nows[me] += incr;
			if (nows[me] > loop_time) {
				nows[me] -= loop_time;
			}
		}
		else {
			waveform = 0.0;
		}
	}
	else if (phase[me] == 0 && held) {
		// key down phase
		if (properties->attack_mode == ATTACK_MODE_ADAPTIVE) {
			waveform = waveform_lookup(me, nows[me], incr, false, 1, 8, -1, init_levels[me]);
		}
		else {
			waveform = waveform_lookup(me, nows[me], incr, false, 1, 8);
		}
		sustain_levels[me] = 100*waveform;
		//WriteDebug("held: %f, %f, %f\n", waveform, nows[me], total_time);
		nows[me] += incr;
		if (nows[me] > sustain_end_time) {
			nows[me] -= sustain_end_time;
			phase[me] = 1;
		}
	}
	else if (phase[me] == 1 && held) {
		// sustain phase
		double loop_time = calculate_loop_time(incr, 1, properties->sustain_value);
		if (loop_time > 0.0) {
			// looping
			waveform = waveform_lookup(me, nows[me], incr, true, 1, properties->sustain_value);
			nows[me] += incr;
			if (nows[me] > loop_time) {
				nows[me] -= loop_time;
			}
		}
		else {
			waveform = 0.01*finish_level_lookup(properties->sustain_value);
		}
		sustain_levels[me] = 100*waveform;
	}
	else if (phase[me] < 2 && !held) {
		if (nows[me] < sustain_end_time) {
			nows[me] = sustain_end_time;
		}
		// release phase
		if (true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/) {
			waveform = waveform_lookup(me, nows[me], incr, false, 1, 8, sustain_levels[me]);
		}
		else {
			waveform = waveform_lookup(me, nows[me], incr, false, 1, 8);
		}
		//WriteDebug("released: %f, %f, %f\n", waveform, nows[me], total_time);
		nows[me] += incr;
		if (nows[me] > total_time) {
			nows[me] -= total_time;
			phase[me] = 2;
		}
	}
	else if (phase[me] == 2 && !held) {
		double loop_time = calculate_loop_time(incr, properties->sustain_value+1, 8);
		if (loop_time > 0.0) {
			// looping
			waveform = waveform_lookup(me, nows[me], incr, true, properties->sustain_value+1, 8);
			nows[me] += incr;
			if (nows[me] > loop_time) {
				nows[me] -= loop_time;
			}
		}
		else {
			phase[me] = 3;
		}
	}
	next_init_levels[me] = 100*waveform;
	held_prev[me] = held;
	
	// calculate stage fraction
	double stage_start = start_time_lookup(nows[me], incr, false);
	double stage_end = end_time_lookup(nows[me], incr, false);
	stage_fraction[me] = (nows[me]- stage_start)/(stage_end - stage_start);
	stage_number[me] = stage_lookup(nows[me], incr, false); 

	if (properties->polarity == POLARITY_BIPOLAR) {
		waveform = 2*waveform - 1.0;
	}
	if (properties->smoothing_value > 0) {
		return smoother[me]->tick(properties->system_sample_rate, waveform, 0.995*pow(properties->smoothing_value/127, 0.01));
	}
	else {
		return waveform;
	}
}

void dsp_t::note_check(int i) {
	bool reset = false;
	if (new_note->isNew && i == new_note->startIndex) {
		if (!cur_note->isOn || properties->trigger_mode == TRIGGER_MODE_RETRIGGER) {
			reset = true;
		}
		new_note->isNew = false;
		new_note->isOn = true;
		cur_note = new_note;
	}
	else {
		if (!cur_note->isOn) {
			// find a note that's on
			note_t *iter = cur_note;
			do {
				if (iter->isOn) {
					if (!cur_note->isOn) {
						cur_note = iter;
						if (properties->trigger_mode == TRIGGER_MODE_RETRIGGER) {
							reset = true;
						}
					}
					break;
				}
				iter = iter->prev;
			} while (iter != cur_note);
		}
	}
	if (reset) {
		if (properties->mode != MODE_HIGH_FREQUENCY) {
			nows[AUDIO_OUT_MONO] = 0.0;
			phase[AUDIO_OUT_MONO] = 0;
			stage_number[AUDIO_OUT_MONO] = 1;
			stage_fraction[AUDIO_OUT_MONO] = 0.0;
		}
	}
}

void dsp_t::coarse_semitones(void) {
	coarse_semitones_with_cv_value = properties->coarse_semitones_value;
    if (properties->cv_in_bend_connected) {
		coarse_semitones_with_cv_value += properties->bend_semitones_value*properties->cv_in_bend_filtered;
	}
	if (properties->cv_in_coarse_connected) {
		coarse_semitones_with_cv_value += 60*properties->cv_in_coarse_filtered;
	}
}

inline static void note_copy(note_t *dest, const note_t *src) {
	dest->isNew = src->isNew;
	dest->isOn = src->isOn;
	dest->midiNum = src->midiNum;
	dest->startIndex = src->startIndex;
	dest->velocity = src->velocity;
}

// --- Public ---
dsp_t::dsp_t(data_t *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init), seconds(0.0),
	cv_in_gate_1_value_prev(0), cv_in_gate_2_value_prev(0), cv_in_gate_3_value_prev(0), cv_in_gate_4_value_prev(0),
	cv_in_gate_5_value_prev(0), cv_in_gate_6_value_prev(0), cv_in_gate_7_value_prev(0), cv_in_gate_8_value_prev(0),
	coarse_semitones_with_cv_value(0.0), sync_prev(0), fm_signal(0.0),
	time_value_1(0), time_value_2(0), time_value_3(0), time_value_4(0), 
	time_value_5(0), time_value_6(0), time_value_7(0), time_value_8(0),
	smoothing_value_prev(0), smoothing_opt(0) {
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		nows[i] = 80.0;
		midi_num[i] = 60;
		my_midi_num_prev[i] = 0;
		frequencies[i] = 440;
		frequencies_with_drift[i] = 440;
		frequencies_with_glide[i] = 440;
		velocities[i] = 0;
		index[i] = 0.0;
		sustain_levels[i] = 0.0;
		init_levels[i] = 0.0;
		next_init_levels[i] = 0.0;
		stage_fraction[i] = 0.0;
		stage_number[i] = 1;
		held_prev[i] = false;
		phase[i] = 3;
		random_walk[i] = new random_walk_t();
		waveSamples[i] = new circular_buffer_t();
		upSamples[i] = new circular_buffer_t();
		downSamples[i] = new circular_buffer_t();
		timesBuffer[i] = new circular_buffer_t();
		smoother[i] = new pole_t();
		compensation_filter[i] = new compensation_t();
		exp_c_prev[i] = 0;
		exp_neg_c_prev[i] = 0;
		curve_prev[i] = 100;
		exp_opt[i] = 0;
		start_time_prev[i] = 0;
		nows_prev[i] = 0;
		cv_in_note_value[i] = 60;
		midi_num_prev[i] = 60;
		cv_in_gate_value[i] = 127;
		cv_in_gate_value_prev[i] = 127;
	}
	for (int i = 1; i < 8; i++) {
		finish_levels[i] = 0;
	}
	resampler = new resample_t();
	// notes, doubly linked list
	for (int i = 0; i < NUM_NOTES-1; i++) {
		notes[i].isNew = false;
		notes[i].isOn = false;
		notes[i].midiNum = 60;
		notes[i].velocity = 0;
		notes[i].next = notes+i+1;
		notes[i+1].prev = notes+i;
	}
	notes[NUM_NOTES-1].isNew = false;
	notes[NUM_NOTES-1].isOn = false;
	notes[NUM_NOTES-1].midiNum = 60;
	notes[NUM_NOTES-1].velocity = 0;
	notes[NUM_NOTES-1].next = notes;
	notes[0].prev = notes+NUM_NOTES-1;
	cur_note = notes;
	new_note = notes;
	polycv_sender = new PolyCV_sender_t;
	polycv_receiver = new PolyCV_receiver_t;
	cv_in_gate_connected_prev = false;
	polygate_valid_prev = false;
	cv_out_gate_out_connected_prev = false;
	master_tune_value_prev = 440.0;
}

void dsp_t::reset(void) {
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		nows[i] = 0.0;
		phase[i] = 3;
		stage_number[i] = 1;
		stage_fraction[i] = 0.0;
	}
}

void dsp_t::init(const dsp_t *const prev) {
	// danger, never copy a pointer
	// copy the notes
	for (int i = 0; i < NUM_NOTES; i++) {
		note_copy(notes+i, prev->notes+i);
		if (prev->cur_note == prev->notes+i) {
			cur_note = notes+i;
		}
		if (prev->new_note == prev->notes+i) {
			new_note = notes+i;
		}
	}
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		cv_in_note_value[i] = prev->cv_in_note_value[i];
		midi_num_prev[i] = prev->midi_num_prev[i];
		cv_in_gate_value[i] = prev->cv_in_gate_value[i];
		cv_in_gate_value_prev[i] = prev->cv_in_gate_value_prev[i];
		cv_out_gate_value[i] = prev->cv_out_gate_value[i];
		cv_out_gate_value_prev[i] = prev->cv_out_gate_value_prev[i];
		nows[i] = prev->nows[i];
		sustain_levels[i] = prev->sustain_levels[i];
		init_levels[i] = prev->init_levels[i];
		next_init_levels[i] = prev->next_init_levels[i];
		stage_fraction[i] = prev->stage_fraction[i];
		stage_number[i] = prev->stage_number[i];
		midi_num[i] = prev->midi_num[i];
		frequencies[i] = prev->frequencies[i];
		frequencies_with_drift[i] = prev->frequencies_with_drift[i];
		frequencies_with_glide[i] = prev->frequencies_with_glide[i];
		velocities[i] = prev->velocities[i];
		index[i] = prev->index[i];
		held_prev[i] = prev->held_prev[i];
		phase[i] = prev->phase[i];
		curve_prev[i] = prev->curve_prev[i];
		exp_c_prev[i] = prev->exp_c_prev[i];
		exp_neg_c_prev[i] = prev->exp_neg_c_prev[i];
		exp_opt[i] = prev->exp_opt[i];
		start_time_prev[i] = prev->start_time_prev[i];
		nows_prev[i] = prev->nows_prev[i];
		my_midi_num_prev[i] = prev->my_midi_num_prev[i];
		finish_levels[i] = prev->finish_levels[i];
	}
	cv_in_gate_connected_prev = prev->cv_in_gate_connected_prev;
	polycv_sender = prev->polycv_sender;
	polycv_receiver = prev->polycv_receiver;
	seconds = prev->seconds;
	cv_in_gate_1_value_prev = prev->cv_in_gate_1_value_prev;
	cv_in_gate_2_value_prev = prev->cv_in_gate_2_value_prev;
	cv_in_gate_3_value_prev = prev->cv_in_gate_3_value_prev;
	cv_in_gate_4_value_prev = prev->cv_in_gate_4_value_prev;
	cv_in_gate_5_value_prev = prev->cv_in_gate_5_value_prev;
	cv_in_gate_6_value_prev = prev->cv_in_gate_6_value_prev;
	cv_in_gate_7_value_prev = prev->cv_in_gate_7_value_prev;
	cv_in_gate_8_value_prev = prev->cv_in_gate_8_value_prev;
	coarse_semitones_with_cv_value = prev->coarse_semitones_with_cv_value;
	sync_prev = prev->sync_prev;
	polygate_valid_prev = prev->polygate_valid_prev;
	// Optimization Variables
	time_value_1 = prev->time_value_1;
	time_value_2 = prev->time_value_2;
	time_value_3 = prev->time_value_3;
	time_value_4 = prev->time_value_4;
	time_value_5 = prev->time_value_5;
	time_value_6 = prev->time_value_6;
	time_value_7 = prev->time_value_7;
	time_value_8 = prev->time_value_8;
	smoothing_value_prev = prev->smoothing_value_prev;
	smoothing_opt = prev->smoothing_opt;
	cv_out_gate_out_connected_prev = prev->cv_out_gate_out_connected_prev;
	master_tune_value_prev = prev->master_tune_value_prev;
}

void dsp_t::note(int startIndex, int midiNum, int velocity) {
	//WriteDebug("index: %d, midiNum: %d, velocity: %d\n", startIndex, midiNum, velocity);
	if (startIndex > 63) {
		startIndex = 63;
	}
	if (velocity > 0) {
		// find an off note
		note_t *iter = cur_note;
		do {
			if (!iter->isOn) {
				break;
			}
			iter = iter->next;
		} while (iter != cur_note);
		new_note = iter;
		new_note->isNew = true;
		new_note->isOn = false;
		new_note->midiNum = midiNum;
		new_note->startIndex = startIndex;
		new_note->velocity = velocity;
	}
	else if (velocity == 0) {
		// turn off the correct notes
		note_t *iter = cur_note;
		do {
			if (iter->midiNum == midiNum || midiNum == 0) {
				iter->isNew = false;
				iter->isOn = false;
				//WriteDebug("Turn off %d\n", midiNum);
			}
			iter = iter->prev;
		} while (iter != cur_note);
	}
}

void dsp_t::transport(double play_position) {
	if (properties->trigger_mode == TRIGGER_MODE_HOLD && properties->mode != MODE_HIGH_FREQUENCY) {
		double incr = (double)BATCH_SIZE/properties->system_sample_rate;
		double loop_time;
		if (properties->mode == MODE_LOW_FREQUENCY) {
			//loop_time = calculate_loop_time(incr, 1, 8);
			//loop_time /= properties->coarse_trim_with_cv_value;
			return;
		}
		else if (properties->mode == MODE_SYNC) {
			loop_time = calculate_loop_time(incr, 1, 8);
			double coarse_trim_values[] = { 1.0/10, 1.0/9, 1.0/8, 1.0/7, 1.0/6, 1.0/5, 1.0/4, 1.0/3, 1.0/2,
											1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
			double coarse_trim_value = coarse_trim_values[properties->coarse_trim_synced_with_cv];
			loop_time /= coarse_trim_value;
		}
		else { // MODE_FIT
			loop_time = get_time_synced(properties->coarse_trim_fit_with_cv+1); // no zero coarse time
		}
		if (properties->fine_trim_with_cv_value != 0.5 && properties->fine_trim_with_cv_value != 1.0 && properties->fine_trim_with_cv_value != 2.0) {
			return;
		}
		loop_time /= properties->fine_trim_with_cv_value;
		if (properties->note_amount_value != 0.0) {
			return;
		}
		//loop_time /= pow(2, (properties->note_amount_value/127)*(cur_note->midiNum - 60)/12);
		double loop_beats = loop_time*properties->tempo/60;
		double beat = play_position/4/240/16;
		double sync = fmod(beat, loop_beats);
		if (sync < 0.005 && sync_prev > 0.005) {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				nows[i] = 0.0;
				stage_number[i] = 1;
				stage_fraction[i] = 0.0;
			}
		}
		sync_prev = sync;
	}
}

void dsp_t::get_time_values(void) {
	if (properties->mode == MODE_SYNC) {
		time_value_1 = get_time_synced(properties->time_1_synced);
		time_value_2 = get_time_synced(properties->time_2_synced);
		time_value_3 = get_time_synced(properties->time_3_synced);
		time_value_4 = get_time_synced(properties->time_4_synced);
		time_value_5 = get_time_synced(properties->time_5_synced);
		time_value_6 = get_time_synced(properties->time_6_synced);
		time_value_7 = get_time_synced(properties->time_7_synced);
		time_value_8 = get_time_synced(properties->time_8_synced);
	}
	else {
		time_value_1 = properties->time_1_value;
		time_value_2 = properties->time_2_value;
		time_value_3 = properties->time_3_value;
		time_value_4 = properties->time_4_value;
		time_value_5 = properties->time_5_value;
		time_value_6 = properties->time_6_value;
		time_value_7 = properties->time_7_value;
		time_value_8 = properties->time_8_value;
	}
}

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
	if (properties->cv_in_gate_connected != cv_in_gate_connected_prev) {
		if (properties->cv_in_gate_connected) {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				cv_in_gate_value[i] = 0;
			}
		}
		else {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				cv_in_gate_value[i] = 127;
				cv_in_gate_value_prev[i] = 127;
				phase[i] = 3;
			}
		}
		cv_in_gate_connected_prev = properties->cv_in_gate_connected;
	}
	bool polygate_valid = false;
	if (properties->cv_in_gate_connected && properties->cv_in_gate_value < 0) {
		if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_gate_value) == 1) {
			polygate_valid = true;
		}
	}
	else {
		polycv_receiver->reset_gate_handshake();
	}
	bool polynote_valid = false;
	if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
			polynote_valid = true;
		}
	}
	else {
		polycv_receiver->reset_note_handshake();
	}
	if (polygate_valid && polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_note_value, (TJBox_Float32)properties->cv_in_gate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_note_value[my_event.channel] = my_event.note;
				cv_in_gate_value[my_event.channel] = my_event.gate;
			}
		}
	}
	else if (polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_note_value((TJBox_Float32)properties->cv_in_note_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive note event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_note_value[my_event.channel] = my_event.note;
			}
		}
	}
	else if (polygate_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_gate_value((TJBox_Float32)properties->cv_in_gate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive gate event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_gate_value[my_event.channel] = my_event.gate;
			}
		}
	}
	if (polygate_valid_prev && !polygate_valid && properties->cv_in_gate_connected) {
		for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
			cv_in_gate_value[i] = 0;
			cv_in_gate_value_prev[i] = 0;
			phase[i] = 3;
		}
	}
	polygate_valid_prev = polygate_valid;
	if (properties->cv_in_gate_connected && properties->cv_in_gate_value >= 0) {
		cv_in_gate_value[AUDIO_OUT_MONO] = (int)(properties->cv_in_gate_value*127 + 0.5);
	}
	if (properties->cv_in_note_connected && properties->cv_in_note_value >= 0) {
		midi_num[AUDIO_OUT_MONO] = (int)(properties->cv_in_note_value*127.0 + 0.5);
	}
	gate_check();
	coarse_semitones();
	double glide_amount_value;
	if (properties->glide_amount_value > 0) {
		glide_amount_value = 0.1*(1.0 - 0.9999*pow(properties->glide_amount_value/127, 0.0015));
	}
	else {
		glide_amount_value = 1.0;
	}
	for (int i = 0; i < batch_size; i++) {
		if (properties->audio_in_fm_connected) {
			fm_signal = properties->audio_in_fm_trim*input_buffers[AUDIO_IN_FM][i];
			if (fm_signal > 1.0) {
				fm_signal = 1.0;
			}
			else if (fm_signal < -1.0) {
				fm_signal = -1.0;
			}
		}
		else {
			fm_signal = 0.0;
		}
		properties->tick(4);
		get_time_values();
		get_finish_levels();
		note_check(i);
		double gain_knob = 0.01*properties->amp_trim_with_cv_value;
		double velocity_amount = properties->velocity_amount_value/127;
		if (properties->mode == MODE_HIGH_FREQUENCY) {
			double velocity_gain;
			double gain;
			if (cv_in_gate_value[0] && properties->audio_out_1_connected) {
				midi_num[AUDIO_OUT_1] = cv_in_note_value[0];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_1] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_1);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_1] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_1] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_1] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_1] < frequencies[AUDIO_OUT_1]) {
					frequencies_with_glide[AUDIO_OUT_1] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_1] > frequencies[AUDIO_OUT_1]) {
						frequencies_with_glide[AUDIO_OUT_1] = frequencies[AUDIO_OUT_1];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_1] > frequencies[AUDIO_OUT_1]) {
					frequencies_with_glide[AUDIO_OUT_1] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_1] < frequencies[AUDIO_OUT_1]) {
						frequencies_with_glide[AUDIO_OUT_1] = frequencies[AUDIO_OUT_1];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_1]->tick(properties->system_sample_rate, 2.1);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_1] = frequencies_with_glide[AUDIO_OUT_1]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_1] = frequencies_with_glide[AUDIO_OUT_1]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_1]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_1][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_1));
			}
			else {
				output_buffers[AUDIO_OUT_1][i] = 0.0;
			}
			if (cv_in_gate_value[1] && properties->audio_out_2_connected) {
				midi_num[AUDIO_OUT_2] = cv_in_note_value[1];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_2] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_2);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_2] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_2] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_2] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_2] < frequencies[AUDIO_OUT_2]) {
					frequencies_with_glide[AUDIO_OUT_2] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_2] > frequencies[AUDIO_OUT_2]) {
						frequencies_with_glide[AUDIO_OUT_2] = frequencies[AUDIO_OUT_2];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_2] > frequencies[AUDIO_OUT_2]) {
					frequencies_with_glide[AUDIO_OUT_2] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_2] < frequencies[AUDIO_OUT_2]) {
						frequencies_with_glide[AUDIO_OUT_2] = frequencies[AUDIO_OUT_2];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_2]->tick(properties->system_sample_rate, 1.85);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_2] = frequencies_with_glide[AUDIO_OUT_2]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_2] = frequencies_with_glide[AUDIO_OUT_2]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_2]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_2][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_2));
			}
			else {
				output_buffers[AUDIO_OUT_2][i] = 0.0;
			}
			if (cv_in_gate_value[2] && properties->audio_out_3_connected) {
				midi_num[AUDIO_OUT_3] = cv_in_note_value[2];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_3] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_3);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_3] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_3] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_3] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_3] < frequencies[AUDIO_OUT_3]) {
					frequencies_with_glide[AUDIO_OUT_3] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_3] > frequencies[AUDIO_OUT_3]) {
						frequencies_with_glide[AUDIO_OUT_3] = frequencies[AUDIO_OUT_3];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_3] > frequencies[AUDIO_OUT_3]) {
					frequencies_with_glide[AUDIO_OUT_3] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_3] < frequencies[AUDIO_OUT_3]) {
						frequencies_with_glide[AUDIO_OUT_3] = frequencies[AUDIO_OUT_3];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_3]->tick(properties->system_sample_rate, 2.2);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_3] = frequencies_with_glide[AUDIO_OUT_3]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_3] = frequencies_with_glide[AUDIO_OUT_3]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_3]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_3][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_3));
			}
			else {
				output_buffers[AUDIO_OUT_3][i] = 0.0;
			}
			if (cv_in_gate_value[3] && properties->audio_out_4_connected) {
				midi_num[AUDIO_OUT_4] = cv_in_note_value[3];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_4] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_4);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_4] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_4] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_4] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_4] < frequencies[AUDIO_OUT_4]) {
					frequencies_with_glide[AUDIO_OUT_4] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_4] > frequencies[AUDIO_OUT_4]) {
						frequencies_with_glide[AUDIO_OUT_4] = frequencies[AUDIO_OUT_4];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_4] > frequencies[AUDIO_OUT_4]) {
					frequencies_with_glide[AUDIO_OUT_4] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_4] < frequencies[AUDIO_OUT_4]) {
						frequencies_with_glide[AUDIO_OUT_4] = frequencies[AUDIO_OUT_4];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_4]->tick(properties->system_sample_rate, 1.95);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_4] = frequencies_with_glide[AUDIO_OUT_4]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_4] = frequencies_with_glide[AUDIO_OUT_4]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_4]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_4][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_4));
			}
			else {
				output_buffers[AUDIO_OUT_4][i] = 0.0;
			}
			if (cv_in_gate_value[4] && properties->audio_out_5_connected) {
				midi_num[AUDIO_OUT_5] = cv_in_note_value[4];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_5] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_5);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_5] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_5] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_5] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_5] < frequencies[AUDIO_OUT_5]) {
					frequencies_with_glide[AUDIO_OUT_5] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_5] > frequencies[AUDIO_OUT_5]) {
						frequencies_with_glide[AUDIO_OUT_5] = frequencies[AUDIO_OUT_5];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_5] > frequencies[AUDIO_OUT_5]) {
					frequencies_with_glide[AUDIO_OUT_5] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_5] < frequencies[AUDIO_OUT_5]) {
						frequencies_with_glide[AUDIO_OUT_5] = frequencies[AUDIO_OUT_5];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_5]->tick(properties->system_sample_rate, 1.8);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_5] = frequencies_with_glide[AUDIO_OUT_5]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_5] = frequencies_with_glide[AUDIO_OUT_5]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_5]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_5][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_5));
			}
			else {
				output_buffers[AUDIO_OUT_5][i] = 0.0;
			}
			if (cv_in_gate_value[5] && properties->audio_out_6_connected) {
				midi_num[AUDIO_OUT_6] = cv_in_note_value[5];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_6] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_6);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_6] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_6] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_6] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_6] < frequencies[AUDIO_OUT_6]) {
					frequencies_with_glide[AUDIO_OUT_6] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_6] > frequencies[AUDIO_OUT_6]) {
						frequencies_with_glide[AUDIO_OUT_6] = frequencies[AUDIO_OUT_6];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_6] > frequencies[AUDIO_OUT_6]) {
					frequencies_with_glide[AUDIO_OUT_6] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_6] < frequencies[AUDIO_OUT_6]) {
						frequencies_with_glide[AUDIO_OUT_6] = frequencies[AUDIO_OUT_6];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_6]->tick(properties->system_sample_rate, 1.9);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_6] = frequencies_with_glide[AUDIO_OUT_6]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_6] = frequencies_with_glide[AUDIO_OUT_6]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_6]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_6][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_6));
			}
			else {
				output_buffers[AUDIO_OUT_6][i] = 0.0;
			}
			if (cv_in_gate_value[6] && properties->audio_out_7_connected) {
				midi_num[AUDIO_OUT_7] = cv_in_note_value[6];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_7] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_7);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_7] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_7] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_7] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_7] < frequencies[AUDIO_OUT_7]) {
					frequencies_with_glide[AUDIO_OUT_7] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_7] > frequencies[AUDIO_OUT_7]) {
						frequencies_with_glide[AUDIO_OUT_7] = frequencies[AUDIO_OUT_7];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_7] > frequencies[AUDIO_OUT_7]) {
					frequencies_with_glide[AUDIO_OUT_7] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_7] < frequencies[AUDIO_OUT_7]) {
						frequencies_with_glide[AUDIO_OUT_7] = frequencies[AUDIO_OUT_7];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_7]->tick(properties->system_sample_rate, 2.0);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_7] = frequencies_with_glide[AUDIO_OUT_7]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_7] = frequencies_with_glide[AUDIO_OUT_7]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_7]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_7][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_7));
			}
			else {
				output_buffers[AUDIO_OUT_7][i] = 0.0;
			}
			if (cv_in_gate_value[7] && properties->audio_out_8_connected) {
				midi_num[AUDIO_OUT_8] = cv_in_note_value[7];
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_8] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += hf_tuning(AUDIO_OUT_8);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_8] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_8] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_8] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_8] < frequencies[AUDIO_OUT_8]) {
					frequencies_with_glide[AUDIO_OUT_8] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_8] > frequencies[AUDIO_OUT_8]) {
						frequencies_with_glide[AUDIO_OUT_8] = frequencies[AUDIO_OUT_8];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_8] > frequencies[AUDIO_OUT_8]) {
					frequencies_with_glide[AUDIO_OUT_8] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_8] < frequencies[AUDIO_OUT_8]) {
						frequencies_with_glide[AUDIO_OUT_8] = frequencies[AUDIO_OUT_8];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_8]->tick(properties->system_sample_rate, 2.15);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_8] = frequencies_with_glide[AUDIO_OUT_8]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_8] = frequencies_with_glide[AUDIO_OUT_8]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_8]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_8][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_8));
			}
			else {
				output_buffers[AUDIO_OUT_8][i] = 0.0;
			}
			if ((cur_note->isOn || cv_in_gate_value[AUDIO_OUT_MONO]) && properties->audio_out_mono_connected) {
				if (cur_note->isOn) {
					midi_num[AUDIO_OUT_MONO] = cur_note->midiNum;
				}
				double my_midi_num = properties->note_semitones_value*(midi_num[AUDIO_OUT_MONO] - 60) + 60;
				my_midi_num += coarse_semitones_with_cv_value + properties->fine_seimtones_with_cv_value;
				my_midi_num += properties->bend_semitones_value*2*(properties->pitch_bend_filtered - 0.5);
				my_midi_num += hf_tuning(AUDIO_OUT_MONO);
				if (my_midi_num != my_midi_num_prev[AUDIO_OUT_MONO] || properties->master_tune_value != master_tune_value_prev) {
					frequencies[AUDIO_OUT_MONO] = midi_to_freq(my_midi_num);
					my_midi_num_prev[AUDIO_OUT_MONO] = my_midi_num;
				}
				if (frequencies_with_glide[AUDIO_OUT_MONO] < frequencies[AUDIO_OUT_MONO]) {
					frequencies_with_glide[AUDIO_OUT_MONO] *= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_MONO] > frequencies[AUDIO_OUT_MONO]) {
						frequencies_with_glide[AUDIO_OUT_MONO] = frequencies[AUDIO_OUT_MONO];
					}
				}
				else if (frequencies_with_glide[AUDIO_OUT_MONO] > frequencies[AUDIO_OUT_MONO]) {
					frequencies_with_glide[AUDIO_OUT_MONO] /= 1 + glide_amount_value;
					if (frequencies_with_glide[AUDIO_OUT_MONO] < frequencies[AUDIO_OUT_MONO]) {
						frequencies_with_glide[AUDIO_OUT_MONO] = frequencies[AUDIO_OUT_MONO];
					}
				}
				double drift = 0.00005*(properties->drift_amount_value/127.0)*random_walk[AUDIO_OUT_MONO]->tick(properties->system_sample_rate, 2.05);
				if (drift >= 0.0) {
					frequencies_with_drift[AUDIO_OUT_MONO] = frequencies_with_glide[AUDIO_OUT_MONO]*(1 + drift);
				}
				else {
					frequencies_with_drift[AUDIO_OUT_MONO] = frequencies_with_glide[AUDIO_OUT_MONO]/(1 - drift);
				}
				velocity_gain = gain_knob*cv_in_gate_value[AUDIO_OUT_MONO]/127;
				gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
				output_buffers[AUDIO_OUT_MONO][i] = (TJBox_AudioSample)(0.95*gain*hf_waveform_tick(AUDIO_OUT_MONO));
			}
			else {
				output_buffers[AUDIO_OUT_MONO][i] = 0.0;
			}
			master_tune_value_prev = properties->master_tune_value;
		}
		else {
			output_buffers[AUDIO_OUT_1][i] = 0.0;
			output_buffers[AUDIO_OUT_2][i] = 0.0;
			output_buffers[AUDIO_OUT_3][i] = 0.0;
			output_buffers[AUDIO_OUT_4][i] = 0.0;
			output_buffers[AUDIO_OUT_5][i] = 0.0;
			output_buffers[AUDIO_OUT_6][i] = 0.0;
			output_buffers[AUDIO_OUT_7][i] = 0.0;
			output_buffers[AUDIO_OUT_8][i] = 0.0;
			output_buffers[AUDIO_OUT_MONO][i] = 0.0;
		}
	}
	if (properties->mode != MODE_HIGH_FREQUENCY) {
		double gain_knob = 0.01*properties->amp_trim_with_cv_value;
		double velocity_gain;
		double velocity_amount = properties->velocity_amount_value/127;;
		double gain;
		if (cv_in_gate_value[0]) {
			velocities[AUDIO_OUT_1] = cv_in_gate_value[0];
			midi_num[AUDIO_OUT_1] = cv_in_note_value[0];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_1]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_1 = gain*lf_waveform_tick(AUDIO_OUT_1, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_1]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_1 = gain*lf_waveform_tick(AUDIO_OUT_1, false);
		}
		if (cv_in_gate_value[1]) {
			velocities[AUDIO_OUT_2] = cv_in_gate_value[1];
			midi_num[AUDIO_OUT_2] = cv_in_note_value[1];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_2]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_2 = gain*lf_waveform_tick(AUDIO_OUT_2, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_2]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_2 = gain*lf_waveform_tick(AUDIO_OUT_2, false);
		}
		if (cv_in_gate_value[2]) {
			velocities[AUDIO_OUT_3] = cv_in_gate_value[2];
			midi_num[AUDIO_OUT_3] = cv_in_note_value[2];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_3]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_3 = gain*lf_waveform_tick(AUDIO_OUT_3, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_3]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_3 = gain*lf_waveform_tick(AUDIO_OUT_3, false);
		}
		if (cv_in_gate_value[3]) {
			velocities[AUDIO_OUT_4] = cv_in_gate_value[3];
			midi_num[AUDIO_OUT_4] = cv_in_note_value[3];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_4]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_4 = gain*lf_waveform_tick(AUDIO_OUT_4, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_4]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_4 = gain*lf_waveform_tick(AUDIO_OUT_4, false);
		}
		if (cv_in_gate_value[4]) {
			velocities[AUDIO_OUT_5] = cv_in_gate_value[4];
			midi_num[AUDIO_OUT_5] = cv_in_note_value[4];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_5]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_5 = gain*lf_waveform_tick(AUDIO_OUT_5, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_5]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_5 = gain*lf_waveform_tick(AUDIO_OUT_5, false);
		}
		if (cv_in_gate_value[5]) {
			velocities[AUDIO_OUT_6] = cv_in_gate_value[5];
			midi_num[AUDIO_OUT_6] = cv_in_note_value[5];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_6]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_6 = gain*lf_waveform_tick(AUDIO_OUT_6, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_6]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_6 = gain*lf_waveform_tick(AUDIO_OUT_6, false);
		}
		if (cv_in_gate_value[6]) {
			velocities[AUDIO_OUT_7] = cv_in_gate_value[6];
			midi_num[AUDIO_OUT_7] = cv_in_note_value[6];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_7]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_7 = gain*lf_waveform_tick(AUDIO_OUT_7, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_7]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_7 = gain*lf_waveform_tick(AUDIO_OUT_7, false);
		}
		if (cv_in_gate_value[7]) {
			velocities[AUDIO_OUT_8] = cv_in_gate_value[7];
			midi_num[AUDIO_OUT_8] = cv_in_note_value[7];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_8]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_8 = gain*lf_waveform_tick(AUDIO_OUT_8, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_8]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_8 = gain*lf_waveform_tick(AUDIO_OUT_8, false);
		}
		if (cur_note->isOn) {
			velocities[AUDIO_OUT_MONO] = cur_note->velocity;
			midi_num[AUDIO_OUT_MONO] = cur_note->midiNum;
			velocity_gain = gain_knob*velocities[AUDIO_OUT_MONO]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_mono = gain*lf_waveform_tick(AUDIO_OUT_MONO, true);
		}
		else if (properties->cv_in_gate_connected && cv_in_gate_value[AUDIO_OUT_MONO]) {
			velocities[AUDIO_OUT_MONO] = cv_in_gate_value[AUDIO_OUT_MONO];
			velocity_gain = gain_knob*velocities[AUDIO_OUT_MONO]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_mono = gain*lf_waveform_tick(AUDIO_OUT_MONO, true);
		}
		else {
			velocity_gain = gain_knob*velocities[AUDIO_OUT_MONO]/127;
			gain = velocity_amount*velocity_gain + (1 - velocity_amount)*gain_knob;
			outputs->cv_out_mono = gain*lf_waveform_tick(AUDIO_OUT_MONO, false);
		}
		// Gate Out
		for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
			if (properties->cv_out_gate_out_connected != cv_out_gate_out_connected_prev) {
				phase[i] = 3;
			}
			bool silent = false;
			const double threshold = 1e-4;
			switch (i) {
				case 0:
					silent = fabs(outputs->cv_out_1) < threshold;
					break;
				case 1:
					silent = fabs(outputs->cv_out_2) < threshold;
					break;
				case 2:
					silent = fabs(outputs->cv_out_3) < threshold;
					break;
				case 3:
					silent = fabs(outputs->cv_out_4) < threshold;
					break;
				case 4:
					silent = fabs(outputs->cv_out_5) < threshold;
					break;
				case 5:
					silent = fabs(outputs->cv_out_6) < threshold;
					break;
				case 6:
					silent = fabs(outputs->cv_out_7) < threshold;
					break;
				case 7:
					silent = fabs(outputs->cv_out_8) < threshold;
					break;
				default:
					silent = false;
			}
			if (phase[i] < 3 || !silent) {
				cv_out_gate_value[i] = 127;
			}
			else {
				cv_out_gate_value[i] = 0;
			}
			if (i < AUDIO_OUT_MONO && cv_out_gate_value[i] != cv_out_gate_value_prev[i]) {
				polycv_sender->push_gate_event((TJBox_UInt8)i, (TJBox_UInt8)cv_out_gate_value[i]);
				cv_out_gate_value_prev[i] = cv_out_gate_value[i];
			}
		}
	}
	else {
		// Gate Out
		for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
			if (cv_in_gate_value[i]) {
				cv_out_gate_value[i] = 127;
			}
			else {
				cv_out_gate_value[i] = 0;
			}
			if (i < AUDIO_OUT_MONO && cv_out_gate_value[i] != cv_out_gate_value_prev[i]) {
				polycv_sender->push_gate_event((TJBox_UInt8)i, (TJBox_UInt8)cv_out_gate_value[i]);
				cv_out_gate_value_prev[i] = cv_out_gate_value[i];
			}
		}
	}
	if (seconds < 6) {
		outputs->seconds = floor(seconds*10)/1048576;
		seconds += 64.0/properties->system_sample_rate;
	}
	// Gate Thru
	if (properties->cv_out_gate_thru_connected) {
		outputs->cv_out_gate_thru = properties->cv_in_gate_value;
	}
	else {
		outputs->cv_out_gate_thru = 0;
	}
	// Note Thru
	if (properties->cv_out_note_thru_connected) {
		outputs->cv_out_note_thru = properties->cv_in_note_value;
	}
	else {
		outputs->cv_out_note_thru = 0;
	}
	if (polygate_valid) {
		outputs->cv_out_gate_out = polycv_sender->pop_polygate_value();
	}
	else if (properties->cv_out_gate_out_connected) {
		outputs->cv_out_gate_out = cv_out_gate_value[AUDIO_OUT_MONO]/127.0;
	}
	else {
		outputs->cv_out_gate_out = 0;
	}
	cv_out_gate_out_connected_prev = properties->cv_out_gate_out_connected;
}

