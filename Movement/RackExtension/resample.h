#define PI 3.14159265358979323846
#define SAMPLES_PER_ZERO_CROSSING 512
#define KAISER_BETA 6
#define NUMBER_OF_ZERO_CROSSINGS 2

class circular_buffer_t;

class resample_t {
	public:
		resample_t(void);
		int ccrma(int system_sample_rate,
				  circular_buffer_t *input,  
				  circular_buffer_t *output, 
				  int in_size,
				  int out_size,
				  double rho, 
				  int type,
				  bool strict,
				  double *index_float);
	private:
		void create_window(int number_of_zero_crossings);
		// windowed sinc
		double *h;
};

enum resample_type {
	in,
	down,
	up,
	out,
	number_of_types,
};
