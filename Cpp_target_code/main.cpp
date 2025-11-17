#include <stdlib.h>
#include "objects.h"
#include <csignal>
#include <ctime>
#include <time.h>
#include <omp.h>
#include "run.h"
#include "brianlib/common_math.h"

#include "code_objects/loihi_neurongroup_1_spike_resetter_codeobject.h"
#include "code_objects/loihi_neurongroup_1_spike_thresholder_codeobject.h"
#include "code_objects/after_run_loihi_neurongroup_1_spike_thresholder_codeobject.h"
#include "code_objects/loihi_neurongroup_1_stateupdater_codeobject.h"
#include "code_objects/loihi_neurongroup_2_spike_resetter_codeobject.h"
#include "code_objects/loihi_neurongroup_2_spike_thresholder_codeobject.h"
#include "code_objects/after_run_loihi_neurongroup_2_spike_thresholder_codeobject.h"
#include "code_objects/loihi_neurongroup_2_stateupdater_codeobject.h"
#include "code_objects/loihi_spikegeneratorgroup_1_codeobject.h"
#include "code_objects/loihi_spikegeneratorgroup_2_codeobject.h"
#include "code_objects/loihi_spikemonitor_1_codeobject.h"
#include "code_objects/loihi_spikemonitor_codeobject.h"
#include "code_objects/loihi_synapses_1_post_codeobject.h"
#include "code_objects/loihi_synapses_1_post_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_1_post_push_spikes.h"
#include "code_objects/loihi_synapses_1_pre_codeobject_1.h"
#include "code_objects/loihi_synapses_1_pre_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_1_pre_push_spikes.h"
#include "code_objects/loihi_synapses_1_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_1_subexpression_update_codeobject.h"
#include "code_objects/loihi_synapses_1_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_2_post_codeobject.h"
#include "code_objects/loihi_synapses_2_post_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_2_post_push_spikes.h"
#include "code_objects/loihi_synapses_2_pre_codeobject.h"
#include "code_objects/loihi_synapses_2_pre_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_2_pre_push_spikes.h"
#include "code_objects/loihi_synapses_2_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_2_subexpression_update_codeobject.h"
#include "code_objects/loihi_synapses_2_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_3_pre_codeobject.h"
#include "code_objects/loihi_synapses_3_pre_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_3_pre_push_spikes.h"
#include "code_objects/loihi_synapses_3_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_3_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_4_pre_codeobject.h"
#include "code_objects/loihi_synapses_4_pre_push_spikes.h"
#include "code_objects/before_run_loihi_synapses_4_pre_push_spikes.h"
#include "code_objects/loihi_synapses_4_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_4_synapses_create_array_codeobject.h"


#include <iostream>
#include <fstream>
#include <string>


            void report_progress(const double elapsed, const double completed, const double start, const double duration)
            {
            
    //opening a file in writing mode which is default.
    ofstream file;
    file.open("cpp_output.txt");
    
    int remaining = (int)((1-completed)/completed*elapsed+0.5);
    if (completed == 0.0)
    {
        std::cout << "Starting simulation at t=" << start << " s for duration " << duration << " s"<<std::flush;
    }
    if (completed == 1.0)
    {
        std::cout << "] " <<elapsed <<"s elapsed"<<std::flush;
        
        file<< elapsed << endl;

        //We need to close every file which you open.
        file.close();
    }
    if ((completed != 1.0) && (completed != 0.0))
    {
        int barWidth = 70;
        std::cout << "\r[";
        int pos = barWidth * completed;
        for (int i = 0; i < barWidth; ++i) {
                if (i < pos) std::cout << "=";
                else if (i == pos) std::cout << ">";
                else std::cout << " ";
        }
        std::cout << "] " << int(completed * 100.0) << "% completed. | "<<elapsed <<"s elapsed"<<std::flush;
        

    }

            }
            


void set_from_command_line(const std::vector<std::string> args)
{
    for (const auto& arg : args) {
		// Split into two parts
		size_t equal_sign = arg.find("=");
		auto name = arg.substr(0, equal_sign);
		auto value = arg.substr(equal_sign + 1, arg.length());
		brian::set_variable_by_name(name, value);
	}
}

void _int_handler(int signal_num) {
	if (Network::_globally_running && !Network::_globally_stopped) {
		Network::_globally_stopped = true;
	} else {
		std::signal(signal_num, SIG_DFL);
		std::raise(signal_num);
	}
}

int main(int argc, char **argv)
{
	std::signal(SIGINT, _int_handler);
	std::random_device _rd;
	std::vector<std::string> args(argv + 1, argv + argc);
	if (args.size() >=2 && args[0] == "--results_dir")
	{
		brian::results_dir = args[1];
		#ifdef DEBUG
		std::cout << "Setting results dir to '" << brian::results_dir << "'" << std::endl;
		#endif
		args.erase(args.begin(), args.begin()+2);
	}
        

	brian_start();
        

	{
		using namespace brian;

		omp_set_dynamic(0);
omp_set_num_threads(4);
                
        _array_defaultclock_dt[0] = 0.0001;
        _array_defaultclock_dt[0] = 0.0001;
        _array_defaultclock_dt[0] = 0.001;
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_1_lastspike; i++)
                        {
                            _array_loihi_neurongroup_1_lastspike[i] = - 10000.0;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_1_not_refractory; i++)
                        {
                            _array_loihi_neurongroup_1_not_refractory[i] = true;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_1_v; i++)
                        {
                            _array_loihi_neurongroup_1_v[i] = 0;
                        }
                        
        _dynamic_array_loihi_synapses_2_delay.resize(1);
        _dynamic_array_loihi_synapses_2_delay.resize(1);
        _dynamic_array_loihi_synapses_2_delay[0] = 0.0;
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_synapses_2_sources; i++)
                        {
                            _array_loihi_synapses_2_sources[i] = _static_array__array_loihi_synapses_2_sources[i];
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_synapses_2_targets; i++)
                        {
                            _array_loihi_synapses_2_targets[i] = _static_array__array_loihi_synapses_2_targets[i];
                        }
                        
        _run_loihi_synapses_2_synapses_create_array_codeobject();
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_2_w.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_2_w[i] = 2;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_2_w_act.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_2_w_act[i] = 128;
                        }
                        
        _dynamic_array_loihi_spikegeneratorgroup_1_spike_number.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_1_spike_number[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_1_spike_time.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_1_spike_time[0] = 0.0;
        _dynamic_array_loihi_spikegeneratorgroup_1__timebins.resize(1);
        _array_loihi_spikegeneratorgroup_1__lastindex[0] = 0;
        _array_loihi_spikegeneratorgroup_1_period[0] = 0.0;
        _dynamic_array_loihi_synapses_3_delay.resize(1);
        _dynamic_array_loihi_synapses_3_delay.resize(1);
        _dynamic_array_loihi_synapses_3_delay[0] = 0.0;
        _array_loihi_synapses_3_sources[0] = 0;
        _array_loihi_synapses_3_targets[0] = 0;
        _run_loihi_synapses_3_synapses_create_array_codeobject();
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_3_w.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_3_w[i] = 2;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_3_w_act.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_3_w_act[i] = 128;
                        }
                        
        _array_defaultclock_dt[0] = 0.001;
        _array_defaultclock_timestep[0] = 0;
        _array_defaultclock_t[0] = 0.0;
        _array_loihi_spikegeneratorgroup_1__lastindex[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_1__timebins[0] = 0;
        _array_loihi_spikegeneratorgroup_1__period_bins[0] = 0.0;
        _before_run_loihi_synapses_2_pre_push_spikes();
        _before_run_loihi_synapses_3_pre_push_spikes();
        _before_run_loihi_synapses_2_post_push_spikes();
        network_1.clear();
        network_1.add(&defaultclock, _run_loihi_synapses_2_subexpression_update_codeobject);
        network_1.add(&defaultclock, _run_loihi_spikegeneratorgroup_1_codeobject);
        network_1.add(&defaultclock, _run_loihi_synapses_2_pre_push_spikes);
        network_1.add(&defaultclock, _run_loihi_synapses_2_pre_codeobject);
        network_1.add(&defaultclock, _run_loihi_synapses_3_pre_push_spikes);
        network_1.add(&defaultclock, _run_loihi_synapses_3_pre_codeobject);
        network_1.add(&defaultclock, _run_loihi_synapses_2_post_push_spikes);
        network_1.add(&defaultclock, _run_loihi_synapses_2_post_codeobject);
        network_1.add(&defaultclock, _run_loihi_neurongroup_1_stateupdater_codeobject);
        network_1.add(&defaultclock, _run_loihi_synapses_2_stateupdater_codeobject);
        network_1.add(&defaultclock, _run_loihi_synapses_3_stateupdater_codeobject);
        network_1.add(&defaultclock, _run_loihi_neurongroup_1_spike_thresholder_codeobject);
        network_1.add(&defaultclock, _run_loihi_neurongroup_1_spike_resetter_codeobject);
        network_1.add(&defaultclock, _run_loihi_spikemonitor_1_codeobject);
        set_from_command_line(args);
        network_1.run(0.6, report_progress, 10.0);
        _after_run_loihi_neurongroup_1_spike_thresholder_codeobject();
        _array_defaultclock_dt[0] = 0.001;
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_2_lastspike; i++)
                        {
                            _array_loihi_neurongroup_2_lastspike[i] = - 10000.0;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_2_not_refractory; i++)
                        {
                            _array_loihi_neurongroup_2_not_refractory[i] = true;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_neurongroup_2_v; i++)
                        {
                            _array_loihi_neurongroup_2_v[i] = 0;
                        }
                        
        _dynamic_array_loihi_synapses_1_delay.resize(1);
        _dynamic_array_loihi_synapses_1_delay.resize(1);
        _dynamic_array_loihi_synapses_1_delay[0] = 0.0;
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_synapses_1_sources; i++)
                        {
                            _array_loihi_synapses_1_sources[i] = _static_array__array_loihi_synapses_1_sources[i];
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_num__array_loihi_synapses_1_targets; i++)
                        {
                            _array_loihi_synapses_1_targets[i] = _static_array__array_loihi_synapses_1_targets[i];
                        }
                        
        _run_loihi_synapses_1_synapses_create_array_codeobject();
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_1_w.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_1_w[i] = 2;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_1_w_act.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_1_w_act[i] = 128;
                        }
                        
        _dynamic_array_loihi_spikegeneratorgroup_2_spike_number.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_2_spike_number[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_2_spike_time.resize(1);
        _dynamic_array_loihi_spikegeneratorgroup_2_spike_time[0] = 0.0;
        _dynamic_array_loihi_spikegeneratorgroup_2__timebins.resize(1);
        _array_loihi_spikegeneratorgroup_2__lastindex[0] = 0;
        _array_loihi_spikegeneratorgroup_2_period[0] = 0.0;
        _dynamic_array_loihi_synapses_4_delay.resize(1);
        _dynamic_array_loihi_synapses_4_delay.resize(1);
        _dynamic_array_loihi_synapses_4_delay[0] = 0.0;
        _array_loihi_synapses_4_sources[0] = 0;
        _array_loihi_synapses_4_targets[0] = 0;
        _run_loihi_synapses_4_synapses_create_array_codeobject();
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_4_w.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_4_w[i] = 2;
                        }
                        
        
                        #pragma omp for schedule(static)
                        for(int i=0; i<_dynamic_array_loihi_synapses_4_w_act.size(); i++)
                        {
                            _dynamic_array_loihi_synapses_4_w_act[i] = 128;
                        }
                        
        _array_defaultclock_dt[0] = 0.001;
        _array_defaultclock_timestep[0] = 0;
        _array_defaultclock_t[0] = 0.0;
        _array_loihi_spikegeneratorgroup_2__lastindex[0] = 0;
        _dynamic_array_loihi_spikegeneratorgroup_2__timebins[0] = 0;
        _array_loihi_spikegeneratorgroup_2__period_bins[0] = 0.0;
        _before_run_loihi_synapses_1_pre_push_spikes();
        _before_run_loihi_synapses_4_pre_push_spikes();
        _before_run_loihi_synapses_1_post_push_spikes();
        network.clear();
        network.add(&defaultclock, _run_loihi_synapses_1_subexpression_update_codeobject);
        network.add(&defaultclock, _run_loihi_spikegeneratorgroup_2_codeobject);
        network.add(&defaultclock, _run_loihi_synapses_1_pre_push_spikes);
        network.add(&defaultclock, _run_loihi_synapses_1_pre_codeobject_1);
        network.add(&defaultclock, _run_loihi_synapses_4_pre_push_spikes);
        network.add(&defaultclock, _run_loihi_synapses_4_pre_codeobject);
        network.add(&defaultclock, _run_loihi_synapses_1_post_push_spikes);
        network.add(&defaultclock, _run_loihi_synapses_1_post_codeobject);
        network.add(&defaultclock, _run_loihi_neurongroup_2_stateupdater_codeobject);
        network.add(&defaultclock, _run_loihi_synapses_1_stateupdater_codeobject);
        network.add(&defaultclock, _run_loihi_synapses_4_stateupdater_codeobject);
        network.add(&defaultclock, _run_loihi_neurongroup_2_spike_thresholder_codeobject);
        network.add(&defaultclock, _run_loihi_neurongroup_2_spike_resetter_codeobject);
        network.add(&defaultclock, _run_loihi_spikemonitor_codeobject);
        network.run(0.6, report_progress, 10.0);
        _after_run_loihi_neurongroup_2_spike_thresholder_codeobject();
        #ifdef DEBUG
        _debugmsg_loihi_synapses_2_pre_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_synapses_3_pre_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_synapses_2_post_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_spikemonitor_1_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_synapses_1_pre_codeobject_1();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_synapses_4_pre_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_synapses_1_post_codeobject();
        #endif
        
        #ifdef DEBUG
        _debugmsg_loihi_spikemonitor_codeobject();
        #endif

	}
        

	brian_end();
        

	return 0;
}