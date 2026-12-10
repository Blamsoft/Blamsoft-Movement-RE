#define BATCH_SIZE 64
#define NUM_NOTES 8
#define CORRECTION 1

class resample_t;
class circular_buffer_t;

class pole_t {
private:
	double y_n_1;
public:
	pole_t(void) : y_n_1(0.0) {
	}
	pole_t(double y_n_1_init) : y_n_1(y_n_1_init) {
	}
	inline double tick(int system_sample_rate, double x_n, double p) {
		double b0 = (44100.0/system_sample_rate)*(1.0 - p);
		double a1 = b0 - 1.0;
		double y_n = b0*x_n - a1*y_n_1;
		y_n_1 = y_n;
		return y_n;
	}
};

class random_walk_t {
private:
	double counter;
	double waveform;
	pole_t *smoother;
public:
	random_walk_t(void);
	inline double tick(int system_sample_rate, double freq);
	inline void set(double value) {
		waveform = value;
	}
	inline double get(void) {
		return waveform;
	}
};

class compensation_t {
private:
	double x_n_1;
	double x_n_2;
public:
	compensation_t(void) : x_n_1(0.0), x_n_2(0.0) {
	}
	inline double tick(double x_n) {
		double b0 = -0.0721;
		double b1 = 1.1130;
		double y_n = b0*x_n + b1*x_n_1 + b0*x_n_2;
		x_n_2 = x_n_1;
		x_n_1 = x_n;
		return y_n;
	}
};

typedef struct note {
	int startIndex;
	int midiNum;
	int velocity;
	bool isNew;
	bool isOn;
	struct note *next;
	struct note *prev;
} note_t;

class dsp_t {
private:
	// GUI Interface
	class data_t *const properties;
	class outputs_t *const outputs;
	// Data
	bool cv_in_gate_connected_prev;
	int cv_in_note_value[AUDIO_OUT_MONO+1];
	int cv_in_gate_value[AUDIO_OUT_MONO+1];
	int cv_in_gate_value_prev[AUDIO_OUT_MONO+1];
	int cv_out_gate_value[AUDIO_OUT_MONO+1];
	int cv_out_gate_value_prev[AUDIO_OUT_MONO+1];
	class PolyCV_sender_t *polycv_sender;
	class PolyCV_receiver_t *polycv_receiver;
	double seconds;
	double cv_in_gate_1_value_prev;
	double cv_in_gate_2_value_prev;
	double cv_in_gate_3_value_prev;
	double cv_in_gate_4_value_prev;
	double cv_in_gate_5_value_prev;
	double cv_in_gate_6_value_prev;
	double cv_in_gate_7_value_prev;
	double cv_in_gate_8_value_prev;
	double coarse_semitones_with_cv_value;
	double nows[AUDIO_OUT_MONO+1];
	double sustain_levels[AUDIO_OUT_MONO+1];
	double init_levels[AUDIO_OUT_MONO+1];
	double next_init_levels[AUDIO_OUT_MONO+1];
	double stage_fraction[AUDIO_OUT_MONO+1];
	int stage_number[AUDIO_OUT_MONO+1];
	int midi_num[AUDIO_OUT_MONO+1];
	int midi_num_prev[AUDIO_OUT_MONO+1];
	double frequencies[AUDIO_OUT_MONO+1];
	double frequencies_with_drift[AUDIO_OUT_MONO+1];
	double frequencies_with_glide[AUDIO_OUT_MONO+1];
	int velocities[AUDIO_OUT_MONO+1];
	random_walk_t *random_walk[AUDIO_OUT_MONO+1];
	note_t *cur_note;
	note_t *new_note;
	note_t notes[NUM_NOTES];
	resample_t *resampler;
	circular_buffer_t *waveSamples[AUDIO_OUT_MONO+1];
	circular_buffer_t *upSamples[AUDIO_OUT_MONO+1];
	circular_buffer_t *downSamples[AUDIO_OUT_MONO+1];
	circular_buffer_t *timesBuffer[AUDIO_OUT_MONO+1];
	compensation_t *compensation_filter[AUDIO_OUT_MONO+1];
	pole_t *smoother[AUDIO_OUT_MONO+1];
	double index[AUDIO_OUT_MONO+1];
	bool held_prev[AUDIO_OUT_MONO+1];
	int phase[AUDIO_OUT_MONO+1];
	double sync_prev;
	bool polygate_valid_prev;
	double fm_signal;
	double master_tune_value_prev;
	// Optimization Variables
	double curve_prev[AUDIO_OUT_MONO+1];
	double exp_c_prev[AUDIO_OUT_MONO+1];
	double exp_neg_c_prev[AUDIO_OUT_MONO+1];
	double exp_opt[AUDIO_OUT_MONO+1];
	double start_time_prev[AUDIO_OUT_MONO+1];
	double nows_prev[AUDIO_OUT_MONO+1];
	double time_value_1;
	double time_value_2;
	double time_value_3;
	double time_value_4;
	double time_value_5;
	double time_value_6;
	double time_value_7;
	double time_value_8;
	double smoothing_value_prev;
	double smoothing_opt;
	double my_midi_num_prev[AUDIO_OUT_MONO+1];
	double finish_levels[AUDIO_OUT_MONO+1];
	bool cv_out_gate_out_connected_prev;
	// Functions
	void note_check(int i);
	void gate_check(void);
	void coarse_semitones(void);
	double hf_tuning(int me);
	void get_time_values(void);
	void get_finish_levels(void);
	double get_time_synced(int stage);
	double calculate_loop_time(double incr, int lowest_stage, int highest_stage);
	double calculate_total_time(int lowest_stage, int highest_stage);
	double hf_waveform_tick(int me);
	double lf_waveform_tick(int me, bool held);
	inline double start_level_lookup(int stage, bool loop, int lowest_stage, int highest_stage);
	inline double finish_level_lookup(int stage);
	inline double start_time_lookup(double now, double incr, bool loop);
	inline double start_time_lookup(int stage, double incr, bool loop);
	inline double end_time_lookup(double now, double incr, bool loop); 
	inline double end_time_lookup(int stage, double incr, bool loop);
	inline double waveform_lookup(int me, double now, double incr, bool loop, int lowest_stage, int highest_stage, double sustain_level=-1, double init_level=-1);
	inline int stage_lookup(double now, double incr, bool loop);
	inline double curve_lookup(int stage);
	bool valid_stage(int stage, double incr);
public:
	// Public Interface
	dsp_t(data_t *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(const dsp_t *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(double play_position);
};

