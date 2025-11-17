
#ifndef _BRIAN_OBJECTS_H
#define _BRIAN_OBJECTS_H

#include "synapses_classes.h"
#include "brianlib/clocks.h"
#include "brianlib/dynamic_array.h"
#include "brianlib/stdint_compat.h"
#include "network.h"
#include<random>
#include<vector>
#include <omp.h>

namespace brian {

extern std::string results_dir;

class RandomGenerator {
    private:
        std::mt19937 gen;
        double stored_gauss;
        bool has_stored_gauss = false;
    public:
        RandomGenerator() {
            seed();
        }
        void seed() {
            std::random_device rd;
            gen.seed(rd());
            has_stored_gauss = false;
        }
        void seed(unsigned long seed) {
            gen.seed(seed);
            has_stored_gauss = false;
        }
        double rand() {
            /* shifts : 67108864 = 0x4000000, 9007199254740992 = 0x20000000000000 */
            const long a = gen() >> 5;
            const long b = gen() >> 6;
            return (a * 67108864.0 + b) / 9007199254740992.0;
        }

        double randn() {
            if (has_stored_gauss) {
                const double tmp = stored_gauss;
                has_stored_gauss = false;
                return tmp;
            }
            else {
                double f, x1, x2, r2;

                do {
                    x1 = 2.0*rand() - 1.0;
                    x2 = 2.0*rand() - 1.0;
                    r2 = x1*x1 + x2*x2;
                }
                while (r2 >= 1.0 || r2 == 0.0);

                /* Box-Muller transform */
                f = sqrt(-2.0*log(r2)/r2);
                /* Keep for next call */
                stored_gauss = f*x1;
                has_stored_gauss = true;
                return f*x2;
            }
        }
};

// In OpenMP we need one state per thread
extern std::vector< RandomGenerator > _random_generators;

//////////////// clocks ///////////////////
extern Clock defaultclock;

//////////////// networks /////////////////
extern Network network;
extern Network network_1;



void set_variable_by_name(std::string, std::string);

//////////////// dynamic arrays ///////////
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1__timebins;
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index;
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1_spike_number;
extern std::vector<double> _dynamic_array_loihi_spikegeneratorgroup_1_spike_time;
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2__timebins;
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index;
extern std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2_spike_number;
extern std::vector<double> _dynamic_array_loihi_spikegeneratorgroup_2_spike_time;
extern std::vector<int32_t> _dynamic_array_loihi_spikemonitor_1_i;
extern std::vector<double> _dynamic_array_loihi_spikemonitor_1_t;
extern std::vector<int32_t> _dynamic_array_loihi_spikemonitor_i;
extern std::vector<double> _dynamic_array_loihi_spikemonitor_t;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_1__synaptic_post;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_1__synaptic_pre;
extern std::vector<double> _dynamic_array_loihi_synapses_1_add_or_not;
extern std::vector<double> _dynamic_array_loihi_synapses_1_delay;
extern std::vector<double> _dynamic_array_loihi_synapses_1_delay_1;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_1_N_incoming;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_1_N_outgoing;
extern std::vector<double> _dynamic_array_loihi_synapses_1_w;
extern std::vector<double> _dynamic_array_loihi_synapses_1_w_act;
extern std::vector<double> _dynamic_array_loihi_synapses_1_x0;
extern std::vector<double> _dynamic_array_loihi_synapses_1_x1;
extern std::vector<double> _dynamic_array_loihi_synapses_1_x1_add_or_not;
extern std::vector<double> _dynamic_array_loihi_synapses_1_y0;
extern std::vector<double> _dynamic_array_loihi_synapses_1_y1;
extern std::vector<double> _dynamic_array_loihi_synapses_1_y1_add_or_not;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_2__synaptic_post;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_2__synaptic_pre;
extern std::vector<double> _dynamic_array_loihi_synapses_2_add_or_not;
extern std::vector<double> _dynamic_array_loihi_synapses_2_delay;
extern std::vector<double> _dynamic_array_loihi_synapses_2_delay_1;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_2_N_incoming;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_2_N_outgoing;
extern std::vector<double> _dynamic_array_loihi_synapses_2_w;
extern std::vector<double> _dynamic_array_loihi_synapses_2_w_act;
extern std::vector<double> _dynamic_array_loihi_synapses_2_x0;
extern std::vector<double> _dynamic_array_loihi_synapses_2_x1;
extern std::vector<double> _dynamic_array_loihi_synapses_2_x1_add_or_not;
extern std::vector<double> _dynamic_array_loihi_synapses_2_y0;
extern std::vector<double> _dynamic_array_loihi_synapses_2_y1;
extern std::vector<double> _dynamic_array_loihi_synapses_2_y1_add_or_not;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_3__synaptic_post;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_3__synaptic_pre;
extern std::vector<double> _dynamic_array_loihi_synapses_3_delay;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_3_N_incoming;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_3_N_outgoing;
extern std::vector<double> _dynamic_array_loihi_synapses_3_w;
extern std::vector<double> _dynamic_array_loihi_synapses_3_w_act;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_4__synaptic_post;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_4__synaptic_pre;
extern std::vector<double> _dynamic_array_loihi_synapses_4_delay;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_4_N_incoming;
extern std::vector<int32_t> _dynamic_array_loihi_synapses_4_N_outgoing;
extern std::vector<double> _dynamic_array_loihi_synapses_4_w;
extern std::vector<double> _dynamic_array_loihi_synapses_4_w_act;

//////////////// arrays ///////////////////
extern double *_array_defaultclock_dt;
extern const int _num__array_defaultclock_dt;
extern double *_array_defaultclock_t;
extern const int _num__array_defaultclock_t;
extern int64_t *_array_defaultclock_timestep;
extern const int _num__array_defaultclock_timestep;
extern int32_t *_array_loihi_neurongroup_1__spikespace;
extern const int _num__array_loihi_neurongroup_1__spikespace;
extern int32_t *_array_loihi_neurongroup_1_i;
extern const int _num__array_loihi_neurongroup_1_i;
extern double *_array_loihi_neurongroup_1_I;
extern const int _num__array_loihi_neurongroup_1_I;
extern double *_array_loihi_neurongroup_1_lastspike;
extern const int _num__array_loihi_neurongroup_1_lastspike;
extern char *_array_loihi_neurongroup_1_not_refractory;
extern const int _num__array_loihi_neurongroup_1_not_refractory;
extern double *_array_loihi_neurongroup_1_v;
extern const int _num__array_loihi_neurongroup_1_v;
extern int32_t *_array_loihi_neurongroup_2__spikespace;
extern const int _num__array_loihi_neurongroup_2__spikespace;
extern int32_t *_array_loihi_neurongroup_2_i;
extern const int _num__array_loihi_neurongroup_2_i;
extern double *_array_loihi_neurongroup_2_I;
extern const int _num__array_loihi_neurongroup_2_I;
extern double *_array_loihi_neurongroup_2_lastspike;
extern const int _num__array_loihi_neurongroup_2_lastspike;
extern char *_array_loihi_neurongroup_2_not_refractory;
extern const int _num__array_loihi_neurongroup_2_not_refractory;
extern double *_array_loihi_neurongroup_2_v;
extern const int _num__array_loihi_neurongroup_2_v;
extern int32_t *_array_loihi_spikegeneratorgroup_1__lastindex;
extern const int _num__array_loihi_spikegeneratorgroup_1__lastindex;
extern int32_t *_array_loihi_spikegeneratorgroup_1__period_bins;
extern const int _num__array_loihi_spikegeneratorgroup_1__period_bins;
extern int32_t *_array_loihi_spikegeneratorgroup_1__spikespace;
extern const int _num__array_loihi_spikegeneratorgroup_1__spikespace;
extern int32_t *_array_loihi_spikegeneratorgroup_1_i;
extern const int _num__array_loihi_spikegeneratorgroup_1_i;
extern double *_array_loihi_spikegeneratorgroup_1_period;
extern const int _num__array_loihi_spikegeneratorgroup_1_period;
extern int32_t *_array_loihi_spikegeneratorgroup_2__lastindex;
extern const int _num__array_loihi_spikegeneratorgroup_2__lastindex;
extern int32_t *_array_loihi_spikegeneratorgroup_2__period_bins;
extern const int _num__array_loihi_spikegeneratorgroup_2__period_bins;
extern int32_t *_array_loihi_spikegeneratorgroup_2__spikespace;
extern const int _num__array_loihi_spikegeneratorgroup_2__spikespace;
extern int32_t *_array_loihi_spikegeneratorgroup_2_i;
extern const int _num__array_loihi_spikegeneratorgroup_2_i;
extern double *_array_loihi_spikegeneratorgroup_2_period;
extern const int _num__array_loihi_spikegeneratorgroup_2_period;
extern int32_t *_array_loihi_spikemonitor_1__source_idx;
extern const int _num__array_loihi_spikemonitor_1__source_idx;
extern int32_t *_array_loihi_spikemonitor_1_count;
extern const int _num__array_loihi_spikemonitor_1_count;
extern int32_t *_array_loihi_spikemonitor_1_N;
extern const int _num__array_loihi_spikemonitor_1_N;
extern int32_t *_array_loihi_spikemonitor__source_idx;
extern const int _num__array_loihi_spikemonitor__source_idx;
extern int32_t *_array_loihi_spikemonitor_count;
extern const int _num__array_loihi_spikemonitor_count;
extern int32_t *_array_loihi_spikemonitor_N;
extern const int _num__array_loihi_spikemonitor_N;
extern int32_t *_array_loihi_synapses_1_N;
extern const int _num__array_loihi_synapses_1_N;
extern int32_t *_array_loihi_synapses_1_sources;
extern const int _num__array_loihi_synapses_1_sources;
extern int32_t *_array_loihi_synapses_1_targets;
extern const int _num__array_loihi_synapses_1_targets;
extern int32_t *_array_loihi_synapses_2_N;
extern const int _num__array_loihi_synapses_2_N;
extern int32_t *_array_loihi_synapses_2_sources;
extern const int _num__array_loihi_synapses_2_sources;
extern int32_t *_array_loihi_synapses_2_targets;
extern const int _num__array_loihi_synapses_2_targets;
extern int32_t *_array_loihi_synapses_3_N;
extern const int _num__array_loihi_synapses_3_N;
extern int32_t *_array_loihi_synapses_3_sources;
extern const int _num__array_loihi_synapses_3_sources;
extern int32_t *_array_loihi_synapses_3_targets;
extern const int _num__array_loihi_synapses_3_targets;
extern int32_t *_array_loihi_synapses_4_N;
extern const int _num__array_loihi_synapses_4_N;
extern int32_t *_array_loihi_synapses_4_sources;
extern const int _num__array_loihi_synapses_4_sources;
extern int32_t *_array_loihi_synapses_4_targets;
extern const int _num__array_loihi_synapses_4_targets;

//////////////// dynamic arrays 2d /////////

/////////////// static arrays /////////////
extern int32_t *_static_array__array_loihi_synapses_1_sources;
extern const int _num__static_array__array_loihi_synapses_1_sources;
extern int32_t *_static_array__array_loihi_synapses_1_targets;
extern const int _num__static_array__array_loihi_synapses_1_targets;
extern int32_t *_static_array__array_loihi_synapses_2_sources;
extern const int _num__static_array__array_loihi_synapses_2_sources;
extern int32_t *_static_array__array_loihi_synapses_2_targets;
extern const int _num__static_array__array_loihi_synapses_2_targets;

//////////////// synapses /////////////////
// loihi_synapses_1
extern SynapticPathway loihi_synapses_1_post;
extern SynapticPathway loihi_synapses_1_pre;
// loihi_synapses_2
extern SynapticPathway loihi_synapses_2_post;
extern SynapticPathway loihi_synapses_2_pre;
// loihi_synapses_3
extern SynapticPathway loihi_synapses_3_pre;
// loihi_synapses_4
extern SynapticPathway loihi_synapses_4_pre;

// Profiling information for each code object
}

void _init_arrays();
void _load_arrays();
void _write_arrays();
void _dealloc_arrays();

#endif


