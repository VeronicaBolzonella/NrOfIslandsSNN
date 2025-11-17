#include<stdlib.h>
#include "objects.h"
#include<ctime>
#include<random>

#include "code_objects/loihi_neurongroup_1_spike_resetter_codeobject.h"
#include "code_objects/loihi_neurongroup_1_spike_thresholder_codeobject.h"
#include "code_objects/loihi_neurongroup_1_stateupdater_codeobject.h"
#include "code_objects/loihi_neurongroup_2_spike_resetter_codeobject.h"
#include "code_objects/loihi_neurongroup_2_spike_thresholder_codeobject.h"
#include "code_objects/loihi_neurongroup_2_stateupdater_codeobject.h"
#include "code_objects/loihi_spikegeneratorgroup_1_codeobject.h"
#include "code_objects/loihi_spikegeneratorgroup_2_codeobject.h"
#include "code_objects/loihi_spikemonitor_1_codeobject.h"
#include "code_objects/loihi_spikemonitor_codeobject.h"
#include "code_objects/loihi_synapses_1_post_codeobject.h"
#include "code_objects/loihi_synapses_1_post_push_spikes.h"
#include "code_objects/loihi_synapses_1_pre_codeobject_1.h"
#include "code_objects/loihi_synapses_1_pre_push_spikes.h"
#include "code_objects/loihi_synapses_1_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_1_subexpression_update_codeobject.h"
#include "code_objects/loihi_synapses_1_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_2_post_codeobject.h"
#include "code_objects/loihi_synapses_2_post_push_spikes.h"
#include "code_objects/loihi_synapses_2_pre_codeobject.h"
#include "code_objects/loihi_synapses_2_pre_push_spikes.h"
#include "code_objects/loihi_synapses_2_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_2_subexpression_update_codeobject.h"
#include "code_objects/loihi_synapses_2_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_3_pre_codeobject.h"
#include "code_objects/loihi_synapses_3_pre_push_spikes.h"
#include "code_objects/loihi_synapses_3_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_3_synapses_create_array_codeobject.h"
#include "code_objects/loihi_synapses_4_pre_codeobject.h"
#include "code_objects/loihi_synapses_4_pre_push_spikes.h"
#include "code_objects/loihi_synapses_4_stateupdater_codeobject.h"
#include "code_objects/loihi_synapses_4_synapses_create_array_codeobject.h"


void brian_start()
{
	_init_arrays();
	_load_arrays();
	// Initialize clocks (link timestep and dt to the respective arrays)
    brian::defaultclock.timestep = brian::_array_defaultclock_timestep;
    brian::defaultclock.dt = brian::_array_defaultclock_dt;
    brian::defaultclock.t = brian::_array_defaultclock_t;
}

void brian_end()
{
	_write_arrays();
	_dealloc_arrays();
}


