

#include "objects.h"
#include "synapses_classes.h"
#include "brianlib/clocks.h"
#include "brianlib/dynamic_array.h"
#include "brianlib/stdint_compat.h"
#include "network.h"
#include<random>
#include<vector>
#include<iostream>
#include<fstream>
#include<map>
#include<tuple>
#include<cstdlib>
#include<string>

namespace brian {

std::string results_dir = "results/";  // can be overwritten by --results_dir command line arg

// For multhreading, we need one generator for each thread. We also create a distribution for
// each thread, even though this is not strictly necessary for the uniform distribution, as
// the distribution is stateless.
std::vector< RandomGenerator > _random_generators;

//////////////// networks /////////////////
Network network;
Network network_1;

void set_variable_from_value(std::string varname, char* var_pointer, size_t size, char value) {
    #ifdef DEBUG
    std::cout << "Setting '" << varname << "' to " << (value == 1 ? "True" : "False") << std::endl;
    #endif
    std::fill(var_pointer, var_pointer+size, value);
}

template<class T> void set_variable_from_value(std::string varname, T* var_pointer, size_t size, T value) {
    #ifdef DEBUG
    std::cout << "Setting '" << varname << "' to " << value << std::endl;
    #endif
    std::fill(var_pointer, var_pointer+size, value);
}

template<class T> void set_variable_from_file(std::string varname, T* var_pointer, size_t data_size, std::string filename) {
    ifstream f;
    streampos size;
    #ifdef DEBUG
    std::cout << "Setting '" << varname << "' from file '" << filename << "'" << std::endl;
    #endif
    f.open(filename, ios::in | ios::binary | ios::ate);
    size = f.tellg();
    if (size != data_size) {
        std::cerr << "Error reading '" << filename << "': file size " << size << " does not match expected size " << data_size << std::endl;
        return;
    }
    f.seekg(0, ios::beg);
    if (f.is_open())
        f.read(reinterpret_cast<char *>(var_pointer), data_size);
    else
        std::cerr << "Could not read '" << filename << "'" << std::endl;
    if (f.fail())
        std::cerr << "Error reading '" << filename << "'" << std::endl;
}

//////////////// set arrays by name ///////
void set_variable_by_name(std::string name, std::string s_value) {
    size_t var_size;
    size_t data_size;
    // C-style or Python-style capitalization is allowed for boolean values
    if (s_value == "true" || s_value == "True")
        s_value = "1";
    else if (s_value == "false" || s_value == "False")
        s_value = "0";
    // non-dynamic arrays
    if (name == "loihi_neurongroup_1._spikespace") {
        var_size = 90001;
        data_size = 90001*sizeof(int32_t);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<int32_t>(name, _array_loihi_neurongroup_1__spikespace, var_size, (int32_t)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_1__spikespace, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_1.I") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_1_I, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_1_I, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_1.lastspike") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_1_lastspike, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_1_lastspike, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_1.not_refractory") {
        var_size = 90000;
        data_size = 90000*sizeof(char);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value(name, _array_loihi_neurongroup_1_not_refractory, var_size, (char)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_1_not_refractory, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_1.v") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_1_v, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_1_v, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_2._spikespace") {
        var_size = 90001;
        data_size = 90001*sizeof(int32_t);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<int32_t>(name, _array_loihi_neurongroup_2__spikespace, var_size, (int32_t)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_2__spikespace, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_2.I") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_2_I, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_2_I, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_2.lastspike") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_2_lastspike, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_2_lastspike, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_2.not_refractory") {
        var_size = 90000;
        data_size = 90000*sizeof(char);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value(name, _array_loihi_neurongroup_2_not_refractory, var_size, (char)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_2_not_refractory, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_neurongroup_2.v") {
        var_size = 90000;
        data_size = 90000*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, _array_loihi_neurongroup_2_v, var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_neurongroup_2_v, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_spikegeneratorgroup_1._spikespace") {
        var_size = 2;
        data_size = 2*sizeof(int32_t);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<int32_t>(name, _array_loihi_spikegeneratorgroup_1__spikespace, var_size, (int32_t)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_spikegeneratorgroup_1__spikespace, data_size, s_value);
        }
        return;
    }
    if (name == "loihi_spikegeneratorgroup_2._spikespace") {
        var_size = 2;
        data_size = 2*sizeof(int32_t);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<int32_t>(name, _array_loihi_spikegeneratorgroup_2__spikespace, var_size, (int32_t)atoi(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, _array_loihi_spikegeneratorgroup_2__spikespace, data_size, s_value);
        }
        return;
    }
    // dynamic arrays (1d)
    if (name == "loihi_synapses_1.add_or_not") {
        var_size = _dynamic_array_loihi_synapses_1_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.delay") {
        var_size = _dynamic_array_loihi_synapses_1_delay.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_delay[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_delay[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.delay") {
        var_size = _dynamic_array_loihi_synapses_1_delay_1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_delay_1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_delay_1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.w") {
        var_size = _dynamic_array_loihi_synapses_1_w.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_w[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_w[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.w_act") {
        var_size = _dynamic_array_loihi_synapses_1_w_act.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_w_act[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_w_act[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.x0") {
        var_size = _dynamic_array_loihi_synapses_1_x0.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_x0[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_x0[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.x1") {
        var_size = _dynamic_array_loihi_synapses_1_x1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_x1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_x1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.x1_add_or_not") {
        var_size = _dynamic_array_loihi_synapses_1_x1_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_x1_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_x1_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.y0") {
        var_size = _dynamic_array_loihi_synapses_1_y0.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_y0[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_y0[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.y1") {
        var_size = _dynamic_array_loihi_synapses_1_y1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_y1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_y1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_1.y1_add_or_not") {
        var_size = _dynamic_array_loihi_synapses_1_y1_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_1_y1_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_1_y1_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.add_or_not") {
        var_size = _dynamic_array_loihi_synapses_2_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.delay") {
        var_size = _dynamic_array_loihi_synapses_2_delay.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_delay[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_delay[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.delay") {
        var_size = _dynamic_array_loihi_synapses_2_delay_1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_delay_1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_delay_1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.w") {
        var_size = _dynamic_array_loihi_synapses_2_w.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_w[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_w[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.w_act") {
        var_size = _dynamic_array_loihi_synapses_2_w_act.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_w_act[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_w_act[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.x0") {
        var_size = _dynamic_array_loihi_synapses_2_x0.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_x0[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_x0[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.x1") {
        var_size = _dynamic_array_loihi_synapses_2_x1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_x1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_x1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.x1_add_or_not") {
        var_size = _dynamic_array_loihi_synapses_2_x1_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_x1_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_x1_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.y0") {
        var_size = _dynamic_array_loihi_synapses_2_y0.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_y0[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_y0[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.y1") {
        var_size = _dynamic_array_loihi_synapses_2_y1.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_y1[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_y1[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_2.y1_add_or_not") {
        var_size = _dynamic_array_loihi_synapses_2_y1_add_or_not.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_2_y1_add_or_not[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_2_y1_add_or_not[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_3.delay") {
        var_size = _dynamic_array_loihi_synapses_3_delay.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_3_delay[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_3_delay[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_3.w") {
        var_size = _dynamic_array_loihi_synapses_3_w.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_3_w[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_3_w[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_3.w_act") {
        var_size = _dynamic_array_loihi_synapses_3_w_act.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_3_w_act[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_3_w_act[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_4.delay") {
        var_size = _dynamic_array_loihi_synapses_4_delay.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_4_delay[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_4_delay[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_4.w") {
        var_size = _dynamic_array_loihi_synapses_4_w.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_4_w[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_4_w[0], data_size, s_value);
        }
        return;
    }
    if (name == "loihi_synapses_4.w_act") {
        var_size = _dynamic_array_loihi_synapses_4_w_act.size();
        data_size = var_size*sizeof(double);
        if (s_value[0] == '-' || (s_value[0] >= '0' && s_value[0] <= '9')) {
            // set from single value
            set_variable_from_value<double>(name, &_dynamic_array_loihi_synapses_4_w_act[0], var_size, (double)atof(s_value.c_str()));

        } else {
            // set from file
            set_variable_from_file(name, &_dynamic_array_loihi_synapses_4_w_act[0], data_size, s_value);
        }
        return;
    }
    std::cerr << "Cannot set unknown variable '" << name << "'." << std::endl;
    exit(1);
}
//////////////// arrays ///////////////////
double * _array_defaultclock_dt;
const int _num__array_defaultclock_dt = 1;
double * _array_defaultclock_t;
const int _num__array_defaultclock_t = 1;
int64_t * _array_defaultclock_timestep;
const int _num__array_defaultclock_timestep = 1;
int32_t * _array_loihi_neurongroup_1__spikespace;
const int _num__array_loihi_neurongroup_1__spikespace = 90001;
int32_t * _array_loihi_neurongroup_1_i;
const int _num__array_loihi_neurongroup_1_i = 90000;
double * _array_loihi_neurongroup_1_I;
const int _num__array_loihi_neurongroup_1_I = 90000;
double * _array_loihi_neurongroup_1_lastspike;
const int _num__array_loihi_neurongroup_1_lastspike = 90000;
char * _array_loihi_neurongroup_1_not_refractory;
const int _num__array_loihi_neurongroup_1_not_refractory = 90000;
double * _array_loihi_neurongroup_1_v;
const int _num__array_loihi_neurongroup_1_v = 90000;
int32_t * _array_loihi_neurongroup_2__spikespace;
const int _num__array_loihi_neurongroup_2__spikespace = 90001;
int32_t * _array_loihi_neurongroup_2_i;
const int _num__array_loihi_neurongroup_2_i = 90000;
double * _array_loihi_neurongroup_2_I;
const int _num__array_loihi_neurongroup_2_I = 90000;
double * _array_loihi_neurongroup_2_lastspike;
const int _num__array_loihi_neurongroup_2_lastspike = 90000;
char * _array_loihi_neurongroup_2_not_refractory;
const int _num__array_loihi_neurongroup_2_not_refractory = 90000;
double * _array_loihi_neurongroup_2_v;
const int _num__array_loihi_neurongroup_2_v = 90000;
int32_t * _array_loihi_spikegeneratorgroup_1__lastindex;
const int _num__array_loihi_spikegeneratorgroup_1__lastindex = 1;
int32_t * _array_loihi_spikegeneratorgroup_1__period_bins;
const int _num__array_loihi_spikegeneratorgroup_1__period_bins = 1;
int32_t * _array_loihi_spikegeneratorgroup_1__spikespace;
const int _num__array_loihi_spikegeneratorgroup_1__spikespace = 2;
int32_t * _array_loihi_spikegeneratorgroup_1_i;
const int _num__array_loihi_spikegeneratorgroup_1_i = 1;
double * _array_loihi_spikegeneratorgroup_1_period;
const int _num__array_loihi_spikegeneratorgroup_1_period = 1;
int32_t * _array_loihi_spikegeneratorgroup_2__lastindex;
const int _num__array_loihi_spikegeneratorgroup_2__lastindex = 1;
int32_t * _array_loihi_spikegeneratorgroup_2__period_bins;
const int _num__array_loihi_spikegeneratorgroup_2__period_bins = 1;
int32_t * _array_loihi_spikegeneratorgroup_2__spikespace;
const int _num__array_loihi_spikegeneratorgroup_2__spikespace = 2;
int32_t * _array_loihi_spikegeneratorgroup_2_i;
const int _num__array_loihi_spikegeneratorgroup_2_i = 1;
double * _array_loihi_spikegeneratorgroup_2_period;
const int _num__array_loihi_spikegeneratorgroup_2_period = 1;
int32_t * _array_loihi_spikemonitor_1__source_idx;
const int _num__array_loihi_spikemonitor_1__source_idx = 90000;
int32_t * _array_loihi_spikemonitor_1_count;
const int _num__array_loihi_spikemonitor_1_count = 90000;
int32_t * _array_loihi_spikemonitor_1_N;
const int _num__array_loihi_spikemonitor_1_N = 1;
int32_t * _array_loihi_spikemonitor__source_idx;
const int _num__array_loihi_spikemonitor__source_idx = 90000;
int32_t * _array_loihi_spikemonitor_count;
const int _num__array_loihi_spikemonitor_count = 90000;
int32_t * _array_loihi_spikemonitor_N;
const int _num__array_loihi_spikemonitor_N = 1;
int32_t * _array_loihi_synapses_1_N;
const int _num__array_loihi_synapses_1_N = 1;
int32_t * _array_loihi_synapses_1_sources;
const int _num__array_loihi_synapses_1_sources = 358800;
int32_t * _array_loihi_synapses_1_targets;
const int _num__array_loihi_synapses_1_targets = 358800;
int32_t * _array_loihi_synapses_2_N;
const int _num__array_loihi_synapses_2_N = 1;
int32_t * _array_loihi_synapses_2_sources;
const int _num__array_loihi_synapses_2_sources = 358800;
int32_t * _array_loihi_synapses_2_targets;
const int _num__array_loihi_synapses_2_targets = 358800;
int32_t * _array_loihi_synapses_3_N;
const int _num__array_loihi_synapses_3_N = 1;
int32_t * _array_loihi_synapses_3_sources;
const int _num__array_loihi_synapses_3_sources = 1;
int32_t * _array_loihi_synapses_3_targets;
const int _num__array_loihi_synapses_3_targets = 1;
int32_t * _array_loihi_synapses_4_N;
const int _num__array_loihi_synapses_4_N = 1;
int32_t * _array_loihi_synapses_4_sources;
const int _num__array_loihi_synapses_4_sources = 1;
int32_t * _array_loihi_synapses_4_targets;
const int _num__array_loihi_synapses_4_targets = 1;

//////////////// dynamic arrays 1d /////////
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1__timebins;
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index;
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_1_spike_number;
std::vector<double> _dynamic_array_loihi_spikegeneratorgroup_1_spike_time;
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2__timebins;
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index;
std::vector<int32_t> _dynamic_array_loihi_spikegeneratorgroup_2_spike_number;
std::vector<double> _dynamic_array_loihi_spikegeneratorgroup_2_spike_time;
std::vector<int32_t> _dynamic_array_loihi_spikemonitor_1_i;
std::vector<double> _dynamic_array_loihi_spikemonitor_1_t;
std::vector<int32_t> _dynamic_array_loihi_spikemonitor_i;
std::vector<double> _dynamic_array_loihi_spikemonitor_t;
std::vector<int32_t> _dynamic_array_loihi_synapses_1__synaptic_post;
std::vector<int32_t> _dynamic_array_loihi_synapses_1__synaptic_pre;
std::vector<double> _dynamic_array_loihi_synapses_1_add_or_not;
std::vector<double> _dynamic_array_loihi_synapses_1_delay;
std::vector<double> _dynamic_array_loihi_synapses_1_delay_1;
std::vector<int32_t> _dynamic_array_loihi_synapses_1_N_incoming;
std::vector<int32_t> _dynamic_array_loihi_synapses_1_N_outgoing;
std::vector<double> _dynamic_array_loihi_synapses_1_w;
std::vector<double> _dynamic_array_loihi_synapses_1_w_act;
std::vector<double> _dynamic_array_loihi_synapses_1_x0;
std::vector<double> _dynamic_array_loihi_synapses_1_x1;
std::vector<double> _dynamic_array_loihi_synapses_1_x1_add_or_not;
std::vector<double> _dynamic_array_loihi_synapses_1_y0;
std::vector<double> _dynamic_array_loihi_synapses_1_y1;
std::vector<double> _dynamic_array_loihi_synapses_1_y1_add_or_not;
std::vector<int32_t> _dynamic_array_loihi_synapses_2__synaptic_post;
std::vector<int32_t> _dynamic_array_loihi_synapses_2__synaptic_pre;
std::vector<double> _dynamic_array_loihi_synapses_2_add_or_not;
std::vector<double> _dynamic_array_loihi_synapses_2_delay;
std::vector<double> _dynamic_array_loihi_synapses_2_delay_1;
std::vector<int32_t> _dynamic_array_loihi_synapses_2_N_incoming;
std::vector<int32_t> _dynamic_array_loihi_synapses_2_N_outgoing;
std::vector<double> _dynamic_array_loihi_synapses_2_w;
std::vector<double> _dynamic_array_loihi_synapses_2_w_act;
std::vector<double> _dynamic_array_loihi_synapses_2_x0;
std::vector<double> _dynamic_array_loihi_synapses_2_x1;
std::vector<double> _dynamic_array_loihi_synapses_2_x1_add_or_not;
std::vector<double> _dynamic_array_loihi_synapses_2_y0;
std::vector<double> _dynamic_array_loihi_synapses_2_y1;
std::vector<double> _dynamic_array_loihi_synapses_2_y1_add_or_not;
std::vector<int32_t> _dynamic_array_loihi_synapses_3__synaptic_post;
std::vector<int32_t> _dynamic_array_loihi_synapses_3__synaptic_pre;
std::vector<double> _dynamic_array_loihi_synapses_3_delay;
std::vector<int32_t> _dynamic_array_loihi_synapses_3_N_incoming;
std::vector<int32_t> _dynamic_array_loihi_synapses_3_N_outgoing;
std::vector<double> _dynamic_array_loihi_synapses_3_w;
std::vector<double> _dynamic_array_loihi_synapses_3_w_act;
std::vector<int32_t> _dynamic_array_loihi_synapses_4__synaptic_post;
std::vector<int32_t> _dynamic_array_loihi_synapses_4__synaptic_pre;
std::vector<double> _dynamic_array_loihi_synapses_4_delay;
std::vector<int32_t> _dynamic_array_loihi_synapses_4_N_incoming;
std::vector<int32_t> _dynamic_array_loihi_synapses_4_N_outgoing;
std::vector<double> _dynamic_array_loihi_synapses_4_w;
std::vector<double> _dynamic_array_loihi_synapses_4_w_act;

//////////////// dynamic arrays 2d /////////

/////////////// static arrays /////////////
int32_t * _static_array__array_loihi_synapses_1_sources;
const int _num__static_array__array_loihi_synapses_1_sources = 358800;
int32_t * _static_array__array_loihi_synapses_1_targets;
const int _num__static_array__array_loihi_synapses_1_targets = 358800;
int32_t * _static_array__array_loihi_synapses_2_sources;
const int _num__static_array__array_loihi_synapses_2_sources = 358800;
int32_t * _static_array__array_loihi_synapses_2_targets;
const int _num__static_array__array_loihi_synapses_2_targets = 358800;

//////////////// synapses /////////////////
// loihi_synapses_1
SynapticPathway loihi_synapses_1_post(
    _dynamic_array_loihi_synapses_1__synaptic_post,
    0, 90000);
SynapticPathway loihi_synapses_1_pre(
    _dynamic_array_loihi_synapses_1__synaptic_pre,
    0, 90000);
// loihi_synapses_2
SynapticPathway loihi_synapses_2_post(
    _dynamic_array_loihi_synapses_2__synaptic_post,
    0, 90000);
SynapticPathway loihi_synapses_2_pre(
    _dynamic_array_loihi_synapses_2__synaptic_pre,
    0, 90000);
// loihi_synapses_3
SynapticPathway loihi_synapses_3_pre(
    _dynamic_array_loihi_synapses_3__synaptic_pre,
    0, 1);
// loihi_synapses_4
SynapticPathway loihi_synapses_4_pre(
    _dynamic_array_loihi_synapses_4__synaptic_pre,
    0, 1);

//////////////// clocks ///////////////////
Clock defaultclock;  // attributes will be set in run.cpp

// Profiling information for each code object
}

void _init_arrays()
{
    using namespace brian;

    // Arrays initialized to 0
    _array_defaultclock_dt = new double[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_defaultclock_dt[i] = 0;

    _array_defaultclock_t = new double[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_defaultclock_t[i] = 0;

    _array_defaultclock_timestep = new int64_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_defaultclock_timestep[i] = 0;

    _array_loihi_neurongroup_1__spikespace = new int32_t[90001];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90001; i++) _array_loihi_neurongroup_1__spikespace[i] = 0;

    _array_loihi_neurongroup_1_i = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_i[i] = 0;

    _array_loihi_neurongroup_1_I = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_I[i] = 0;

    _array_loihi_neurongroup_1_lastspike = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_lastspike[i] = 0;

    _array_loihi_neurongroup_1_not_refractory = new char[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_not_refractory[i] = 0;

    _array_loihi_neurongroup_1_v = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_v[i] = 0;

    _array_loihi_neurongroup_2__spikespace = new int32_t[90001];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90001; i++) _array_loihi_neurongroup_2__spikespace[i] = 0;

    _array_loihi_neurongroup_2_i = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_i[i] = 0;

    _array_loihi_neurongroup_2_I = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_I[i] = 0;

    _array_loihi_neurongroup_2_lastspike = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_lastspike[i] = 0;

    _array_loihi_neurongroup_2_not_refractory = new char[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_not_refractory[i] = 0;

    _array_loihi_neurongroup_2_v = new double[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_v[i] = 0;

    _array_loihi_spikegeneratorgroup_1__lastindex = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_1__lastindex[i] = 0;

    _array_loihi_spikegeneratorgroup_1__period_bins = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_1__period_bins[i] = 0;

    _array_loihi_spikegeneratorgroup_1__spikespace = new int32_t[2];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<2; i++) _array_loihi_spikegeneratorgroup_1__spikespace[i] = 0;

    _array_loihi_spikegeneratorgroup_1_i = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_1_i[i] = 0;

    _array_loihi_spikegeneratorgroup_1_period = new double[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_1_period[i] = 0;

    _array_loihi_spikegeneratorgroup_2__lastindex = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_2__lastindex[i] = 0;

    _array_loihi_spikegeneratorgroup_2__period_bins = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_2__period_bins[i] = 0;

    _array_loihi_spikegeneratorgroup_2__spikespace = new int32_t[2];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<2; i++) _array_loihi_spikegeneratorgroup_2__spikespace[i] = 0;

    _array_loihi_spikegeneratorgroup_2_i = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_2_i[i] = 0;

    _array_loihi_spikegeneratorgroup_2_period = new double[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_2_period[i] = 0;

    _array_loihi_spikemonitor_1__source_idx = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor_1__source_idx[i] = 0;

    _array_loihi_spikemonitor_1_count = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor_1_count[i] = 0;

    _array_loihi_spikemonitor_1_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikemonitor_1_N[i] = 0;

    _array_loihi_spikemonitor__source_idx = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor__source_idx[i] = 0;

    _array_loihi_spikemonitor_count = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor_count[i] = 0;

    _array_loihi_spikemonitor_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikemonitor_N[i] = 0;

    _array_loihi_synapses_1_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_1_N[i] = 0;

    _array_loihi_synapses_1_sources = new int32_t[358800];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<358800; i++) _array_loihi_synapses_1_sources[i] = 0;

    _array_loihi_synapses_1_targets = new int32_t[358800];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<358800; i++) _array_loihi_synapses_1_targets[i] = 0;

    _array_loihi_synapses_2_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_2_N[i] = 0;

    _array_loihi_synapses_2_sources = new int32_t[358800];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<358800; i++) _array_loihi_synapses_2_sources[i] = 0;

    _array_loihi_synapses_2_targets = new int32_t[358800];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<358800; i++) _array_loihi_synapses_2_targets[i] = 0;

    _array_loihi_synapses_3_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_3_N[i] = 0;

    _array_loihi_synapses_3_sources = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_3_sources[i] = 0;

    _array_loihi_synapses_3_targets = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_3_targets[i] = 0;

    _array_loihi_synapses_4_N = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_4_N[i] = 0;

    _array_loihi_synapses_4_sources = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_4_sources[i] = 0;

    _array_loihi_synapses_4_targets = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_synapses_4_targets[i] = 0;

    _dynamic_array_loihi_spikegeneratorgroup_1__timebins.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_spikegeneratorgroup_1__timebins[i] = 0;

    _dynamic_array_loihi_spikegeneratorgroup_2__timebins.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_spikegeneratorgroup_2__timebins[i] = 0;

    _dynamic_array_loihi_synapses_1_delay.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_synapses_1_delay[i] = 0;

    _dynamic_array_loihi_synapses_2_delay.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_synapses_2_delay[i] = 0;

    _dynamic_array_loihi_synapses_3_delay.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_synapses_3_delay[i] = 0;

    _dynamic_array_loihi_synapses_4_delay.resize(1);
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _dynamic_array_loihi_synapses_4_delay[i] = 0;


    // Arrays initialized to an "arange"
    _array_loihi_neurongroup_1_i = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_1_i[i] = 0 + i;

    _array_loihi_neurongroup_2_i = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_neurongroup_2_i[i] = 0 + i;

    _array_loihi_spikegeneratorgroup_1_i = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_1_i[i] = 0 + i;

    _array_loihi_spikegeneratorgroup_2_i = new int32_t[1];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<1; i++) _array_loihi_spikegeneratorgroup_2_i[i] = 0 + i;

    _array_loihi_spikemonitor_1__source_idx = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor_1__source_idx[i] = 0 + i;

    _array_loihi_spikemonitor__source_idx = new int32_t[90000];
    #pragma omp parallel for schedule(static)
    for(int i=0; i<90000; i++) _array_loihi_spikemonitor__source_idx[i] = 0 + i;


    // static arrays
    _static_array__array_loihi_synapses_1_sources = new int32_t[358800];
    _static_array__array_loihi_synapses_1_targets = new int32_t[358800];
    _static_array__array_loihi_synapses_2_sources = new int32_t[358800];
    _static_array__array_loihi_synapses_2_targets = new int32_t[358800];

    // Random number generator states
    std::random_device rd;
    for (int i=0; i<4; i++)
        _random_generators.push_back(RandomGenerator());
}

void _load_arrays()
{
    using namespace brian;

    ifstream f_static_array__array_loihi_synapses_1_sources;
    f_static_array__array_loihi_synapses_1_sources.open("static_arrays/_static_array__array_loihi_synapses_1_sources", ios::in | ios::binary);
    if(f_static_array__array_loihi_synapses_1_sources.is_open())
    {
        f_static_array__array_loihi_synapses_1_sources.read(reinterpret_cast<char*>(_static_array__array_loihi_synapses_1_sources), 358800*sizeof(int32_t));
    } else
    {
        std::cout << "Error opening static array _static_array__array_loihi_synapses_1_sources." << endl;
    }
    ifstream f_static_array__array_loihi_synapses_1_targets;
    f_static_array__array_loihi_synapses_1_targets.open("static_arrays/_static_array__array_loihi_synapses_1_targets", ios::in | ios::binary);
    if(f_static_array__array_loihi_synapses_1_targets.is_open())
    {
        f_static_array__array_loihi_synapses_1_targets.read(reinterpret_cast<char*>(_static_array__array_loihi_synapses_1_targets), 358800*sizeof(int32_t));
    } else
    {
        std::cout << "Error opening static array _static_array__array_loihi_synapses_1_targets." << endl;
    }
    ifstream f_static_array__array_loihi_synapses_2_sources;
    f_static_array__array_loihi_synapses_2_sources.open("static_arrays/_static_array__array_loihi_synapses_2_sources", ios::in | ios::binary);
    if(f_static_array__array_loihi_synapses_2_sources.is_open())
    {
        f_static_array__array_loihi_synapses_2_sources.read(reinterpret_cast<char*>(_static_array__array_loihi_synapses_2_sources), 358800*sizeof(int32_t));
    } else
    {
        std::cout << "Error opening static array _static_array__array_loihi_synapses_2_sources." << endl;
    }
    ifstream f_static_array__array_loihi_synapses_2_targets;
    f_static_array__array_loihi_synapses_2_targets.open("static_arrays/_static_array__array_loihi_synapses_2_targets", ios::in | ios::binary);
    if(f_static_array__array_loihi_synapses_2_targets.is_open())
    {
        f_static_array__array_loihi_synapses_2_targets.read(reinterpret_cast<char*>(_static_array__array_loihi_synapses_2_targets), 358800*sizeof(int32_t));
    } else
    {
        std::cout << "Error opening static array _static_array__array_loihi_synapses_2_targets." << endl;
    }
}

void _write_arrays()
{
    using namespace brian;

    ofstream outfile__array_defaultclock_dt;
    outfile__array_defaultclock_dt.open(results_dir + "_array_defaultclock_dt_1978099143", ios::binary | ios::out);
    if(outfile__array_defaultclock_dt.is_open())
    {
        outfile__array_defaultclock_dt.write(reinterpret_cast<char*>(_array_defaultclock_dt), 1*sizeof(_array_defaultclock_dt[0]));
        outfile__array_defaultclock_dt.close();
    } else
    {
        std::cout << "Error writing output file for _array_defaultclock_dt." << endl;
    }
    ofstream outfile__array_defaultclock_t;
    outfile__array_defaultclock_t.open(results_dir + "_array_defaultclock_t_2669362164", ios::binary | ios::out);
    if(outfile__array_defaultclock_t.is_open())
    {
        outfile__array_defaultclock_t.write(reinterpret_cast<char*>(_array_defaultclock_t), 1*sizeof(_array_defaultclock_t[0]));
        outfile__array_defaultclock_t.close();
    } else
    {
        std::cout << "Error writing output file for _array_defaultclock_t." << endl;
    }
    ofstream outfile__array_defaultclock_timestep;
    outfile__array_defaultclock_timestep.open(results_dir + "_array_defaultclock_timestep_144223508", ios::binary | ios::out);
    if(outfile__array_defaultclock_timestep.is_open())
    {
        outfile__array_defaultclock_timestep.write(reinterpret_cast<char*>(_array_defaultclock_timestep), 1*sizeof(_array_defaultclock_timestep[0]));
        outfile__array_defaultclock_timestep.close();
    } else
    {
        std::cout << "Error writing output file for _array_defaultclock_timestep." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1__spikespace;
    outfile__array_loihi_neurongroup_1__spikespace.open(results_dir + "_array_loihi_neurongroup_1__spikespace_347369640", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1__spikespace.is_open())
    {
        outfile__array_loihi_neurongroup_1__spikespace.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1__spikespace), 90001*sizeof(_array_loihi_neurongroup_1__spikespace[0]));
        outfile__array_loihi_neurongroup_1__spikespace.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1__spikespace." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1_i;
    outfile__array_loihi_neurongroup_1_i.open(results_dir + "_array_loihi_neurongroup_1_i_2808599913", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1_i.is_open())
    {
        outfile__array_loihi_neurongroup_1_i.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1_i), 90000*sizeof(_array_loihi_neurongroup_1_i[0]));
        outfile__array_loihi_neurongroup_1_i.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1_i." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1_I;
    outfile__array_loihi_neurongroup_1_I.open(results_dir + "_array_loihi_neurongroup_1_I_2617898401", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1_I.is_open())
    {
        outfile__array_loihi_neurongroup_1_I.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1_I), 90000*sizeof(_array_loihi_neurongroup_1_I[0]));
        outfile__array_loihi_neurongroup_1_I.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1_I." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1_lastspike;
    outfile__array_loihi_neurongroup_1_lastspike.open(results_dir + "_array_loihi_neurongroup_1_lastspike_3069491683", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1_lastspike.is_open())
    {
        outfile__array_loihi_neurongroup_1_lastspike.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1_lastspike), 90000*sizeof(_array_loihi_neurongroup_1_lastspike[0]));
        outfile__array_loihi_neurongroup_1_lastspike.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1_lastspike." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1_not_refractory;
    outfile__array_loihi_neurongroup_1_not_refractory.open(results_dir + "_array_loihi_neurongroup_1_not_refractory_4146409777", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1_not_refractory.is_open())
    {
        outfile__array_loihi_neurongroup_1_not_refractory.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1_not_refractory), 90000*sizeof(_array_loihi_neurongroup_1_not_refractory[0]));
        outfile__array_loihi_neurongroup_1_not_refractory.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1_not_refractory." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_1_v;
    outfile__array_loihi_neurongroup_1_v.open(results_dir + "_array_loihi_neurongroup_1_v_711973020", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_1_v.is_open())
    {
        outfile__array_loihi_neurongroup_1_v.write(reinterpret_cast<char*>(_array_loihi_neurongroup_1_v), 90000*sizeof(_array_loihi_neurongroup_1_v[0]));
        outfile__array_loihi_neurongroup_1_v.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_1_v." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2__spikespace;
    outfile__array_loihi_neurongroup_2__spikespace.open(results_dir + "_array_loihi_neurongroup_2__spikespace_2843614310", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2__spikespace.is_open())
    {
        outfile__array_loihi_neurongroup_2__spikespace.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2__spikespace), 90001*sizeof(_array_loihi_neurongroup_2__spikespace[0]));
        outfile__array_loihi_neurongroup_2__spikespace.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2__spikespace." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2_i;
    outfile__array_loihi_neurongroup_2_i.open(results_dir + "_array_loihi_neurongroup_2_i_2770430768", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2_i.is_open())
    {
        outfile__array_loihi_neurongroup_2_i.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2_i), 90000*sizeof(_array_loihi_neurongroup_2_i[0]));
        outfile__array_loihi_neurongroup_2_i.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2_i." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2_I;
    outfile__array_loihi_neurongroup_2_I.open(results_dir + "_array_loihi_neurongroup_2_I_2655996920", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2_I.is_open())
    {
        outfile__array_loihi_neurongroup_2_I.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2_I), 90000*sizeof(_array_loihi_neurongroup_2_I[0]));
        outfile__array_loihi_neurongroup_2_I.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2_I." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2_lastspike;
    outfile__array_loihi_neurongroup_2_lastspike.open(results_dir + "_array_loihi_neurongroup_2_lastspike_790028258", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2_lastspike.is_open())
    {
        outfile__array_loihi_neurongroup_2_lastspike.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2_lastspike), 90000*sizeof(_array_loihi_neurongroup_2_lastspike[0]));
        outfile__array_loihi_neurongroup_2_lastspike.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2_lastspike." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2_not_refractory;
    outfile__array_loihi_neurongroup_2_not_refractory.open(results_dir + "_array_loihi_neurongroup_2_not_refractory_3740108227", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2_not_refractory.is_open())
    {
        outfile__array_loihi_neurongroup_2_not_refractory.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2_not_refractory), 90000*sizeof(_array_loihi_neurongroup_2_not_refractory[0]));
        outfile__array_loihi_neurongroup_2_not_refractory.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2_not_refractory." << endl;
    }
    ofstream outfile__array_loihi_neurongroup_2_v;
    outfile__array_loihi_neurongroup_2_v.open(results_dir + "_array_loihi_neurongroup_2_v_673801925", ios::binary | ios::out);
    if(outfile__array_loihi_neurongroup_2_v.is_open())
    {
        outfile__array_loihi_neurongroup_2_v.write(reinterpret_cast<char*>(_array_loihi_neurongroup_2_v), 90000*sizeof(_array_loihi_neurongroup_2_v[0]));
        outfile__array_loihi_neurongroup_2_v.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_neurongroup_2_v." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_1__lastindex;
    outfile__array_loihi_spikegeneratorgroup_1__lastindex.open(results_dir + "_array_loihi_spikegeneratorgroup_1__lastindex_292089609", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_1__lastindex.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_1__lastindex.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_1__lastindex), 1*sizeof(_array_loihi_spikegeneratorgroup_1__lastindex[0]));
        outfile__array_loihi_spikegeneratorgroup_1__lastindex.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_1__lastindex." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_1__period_bins;
    outfile__array_loihi_spikegeneratorgroup_1__period_bins.open(results_dir + "_array_loihi_spikegeneratorgroup_1__period_bins_1536657762", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_1__period_bins.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_1__period_bins.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_1__period_bins), 1*sizeof(_array_loihi_spikegeneratorgroup_1__period_bins[0]));
        outfile__array_loihi_spikegeneratorgroup_1__period_bins.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_1__period_bins." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_1__spikespace;
    outfile__array_loihi_spikegeneratorgroup_1__spikespace.open(results_dir + "_array_loihi_spikegeneratorgroup_1__spikespace_420665156", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_1__spikespace.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_1__spikespace.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_1__spikespace), 2*sizeof(_array_loihi_spikegeneratorgroup_1__spikespace[0]));
        outfile__array_loihi_spikegeneratorgroup_1__spikespace.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_1__spikespace." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_1_i;
    outfile__array_loihi_spikegeneratorgroup_1_i.open(results_dir + "_array_loihi_spikegeneratorgroup_1_i_1557040364", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_1_i.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_1_i.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_1_i), 1*sizeof(_array_loihi_spikegeneratorgroup_1_i[0]));
        outfile__array_loihi_spikegeneratorgroup_1_i.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_1_i." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_1_period;
    outfile__array_loihi_spikegeneratorgroup_1_period.open(results_dir + "_array_loihi_spikegeneratorgroup_1_period_1513594029", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_1_period.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_1_period.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_1_period), 1*sizeof(_array_loihi_spikegeneratorgroup_1_period[0]));
        outfile__array_loihi_spikegeneratorgroup_1_period.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_1_period." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_2__lastindex;
    outfile__array_loihi_spikegeneratorgroup_2__lastindex.open(results_dir + "_array_loihi_spikegeneratorgroup_2__lastindex_1727413753", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_2__lastindex.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_2__lastindex.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_2__lastindex), 1*sizeof(_array_loihi_spikegeneratorgroup_2__lastindex[0]));
        outfile__array_loihi_spikegeneratorgroup_2__lastindex.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_2__lastindex." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_2__period_bins;
    outfile__array_loihi_spikegeneratorgroup_2__period_bins.open(results_dir + "_array_loihi_spikegeneratorgroup_2__period_bins_670477497", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_2__period_bins.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_2__period_bins.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_2__period_bins), 1*sizeof(_array_loihi_spikegeneratorgroup_2__period_bins[0]));
        outfile__array_loihi_spikegeneratorgroup_2__period_bins.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_2__period_bins." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_2__spikespace;
    outfile__array_loihi_spikegeneratorgroup_2__spikespace.open(results_dir + "_array_loihi_spikegeneratorgroup_2__spikespace_2765667210", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_2__spikespace.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_2__spikespace.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_2__spikespace), 2*sizeof(_array_loihi_spikegeneratorgroup_2__spikespace[0]));
        outfile__array_loihi_spikegeneratorgroup_2__spikespace.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_2__spikespace." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_2_i;
    outfile__array_loihi_spikegeneratorgroup_2_i.open(results_dir + "_array_loihi_spikegeneratorgroup_2_i_1585984181", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_2_i.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_2_i.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_2_i), 1*sizeof(_array_loihi_spikegeneratorgroup_2_i[0]));
        outfile__array_loihi_spikegeneratorgroup_2_i.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_2_i." << endl;
    }
    ofstream outfile__array_loihi_spikegeneratorgroup_2_period;
    outfile__array_loihi_spikegeneratorgroup_2_period.open(results_dir + "_array_loihi_spikegeneratorgroup_2_period_3568868174", ios::binary | ios::out);
    if(outfile__array_loihi_spikegeneratorgroup_2_period.is_open())
    {
        outfile__array_loihi_spikegeneratorgroup_2_period.write(reinterpret_cast<char*>(_array_loihi_spikegeneratorgroup_2_period), 1*sizeof(_array_loihi_spikegeneratorgroup_2_period[0]));
        outfile__array_loihi_spikegeneratorgroup_2_period.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikegeneratorgroup_2_period." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor_1__source_idx;
    outfile__array_loihi_spikemonitor_1__source_idx.open(results_dir + "_array_loihi_spikemonitor_1__source_idx_3931193850", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor_1__source_idx.is_open())
    {
        outfile__array_loihi_spikemonitor_1__source_idx.write(reinterpret_cast<char*>(_array_loihi_spikemonitor_1__source_idx), 90000*sizeof(_array_loihi_spikemonitor_1__source_idx[0]));
        outfile__array_loihi_spikemonitor_1__source_idx.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor_1__source_idx." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor_1_count;
    outfile__array_loihi_spikemonitor_1_count.open(results_dir + "_array_loihi_spikemonitor_1_count_738507142", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor_1_count.is_open())
    {
        outfile__array_loihi_spikemonitor_1_count.write(reinterpret_cast<char*>(_array_loihi_spikemonitor_1_count), 90000*sizeof(_array_loihi_spikemonitor_1_count[0]));
        outfile__array_loihi_spikemonitor_1_count.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor_1_count." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor_1_N;
    outfile__array_loihi_spikemonitor_1_N.open(results_dir + "_array_loihi_spikemonitor_1_N_23179285", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor_1_N.is_open())
    {
        outfile__array_loihi_spikemonitor_1_N.write(reinterpret_cast<char*>(_array_loihi_spikemonitor_1_N), 1*sizeof(_array_loihi_spikemonitor_1_N[0]));
        outfile__array_loihi_spikemonitor_1_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor_1_N." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor__source_idx;
    outfile__array_loihi_spikemonitor__source_idx.open(results_dir + "_array_loihi_spikemonitor__source_idx_2254434688", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor__source_idx.is_open())
    {
        outfile__array_loihi_spikemonitor__source_idx.write(reinterpret_cast<char*>(_array_loihi_spikemonitor__source_idx), 90000*sizeof(_array_loihi_spikemonitor__source_idx[0]));
        outfile__array_loihi_spikemonitor__source_idx.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor__source_idx." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor_count;
    outfile__array_loihi_spikemonitor_count.open(results_dir + "_array_loihi_spikemonitor_count_2346572657", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor_count.is_open())
    {
        outfile__array_loihi_spikemonitor_count.write(reinterpret_cast<char*>(_array_loihi_spikemonitor_count), 90000*sizeof(_array_loihi_spikemonitor_count[0]));
        outfile__array_loihi_spikemonitor_count.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor_count." << endl;
    }
    ofstream outfile__array_loihi_spikemonitor_N;
    outfile__array_loihi_spikemonitor_N.open(results_dir + "_array_loihi_spikemonitor_N_3028026473", ios::binary | ios::out);
    if(outfile__array_loihi_spikemonitor_N.is_open())
    {
        outfile__array_loihi_spikemonitor_N.write(reinterpret_cast<char*>(_array_loihi_spikemonitor_N), 1*sizeof(_array_loihi_spikemonitor_N[0]));
        outfile__array_loihi_spikemonitor_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_spikemonitor_N." << endl;
    }
    ofstream outfile__array_loihi_synapses_1_N;
    outfile__array_loihi_synapses_1_N.open(results_dir + "_array_loihi_synapses_1_N_3176915960", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_1_N.is_open())
    {
        outfile__array_loihi_synapses_1_N.write(reinterpret_cast<char*>(_array_loihi_synapses_1_N), 1*sizeof(_array_loihi_synapses_1_N[0]));
        outfile__array_loihi_synapses_1_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_1_N." << endl;
    }
    ofstream outfile__array_loihi_synapses_1_sources;
    outfile__array_loihi_synapses_1_sources.open(results_dir + "_array_loihi_synapses_1_sources_2918766224", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_1_sources.is_open())
    {
        outfile__array_loihi_synapses_1_sources.write(reinterpret_cast<char*>(_array_loihi_synapses_1_sources), 358800*sizeof(_array_loihi_synapses_1_sources[0]));
        outfile__array_loihi_synapses_1_sources.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_1_sources." << endl;
    }
    ofstream outfile__array_loihi_synapses_1_targets;
    outfile__array_loihi_synapses_1_targets.open(results_dir + "_array_loihi_synapses_1_targets_3504778609", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_1_targets.is_open())
    {
        outfile__array_loihi_synapses_1_targets.write(reinterpret_cast<char*>(_array_loihi_synapses_1_targets), 358800*sizeof(_array_loihi_synapses_1_targets[0]));
        outfile__array_loihi_synapses_1_targets.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_1_targets." << endl;
    }
    ofstream outfile__array_loihi_synapses_2_N;
    outfile__array_loihi_synapses_2_N.open(results_dir + "_array_loihi_synapses_2_N_3206372769", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_2_N.is_open())
    {
        outfile__array_loihi_synapses_2_N.write(reinterpret_cast<char*>(_array_loihi_synapses_2_N), 1*sizeof(_array_loihi_synapses_2_N[0]));
        outfile__array_loihi_synapses_2_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_2_N." << endl;
    }
    ofstream outfile__array_loihi_synapses_2_sources;
    outfile__array_loihi_synapses_2_sources.open(results_dir + "_array_loihi_synapses_2_sources_2490755669", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_2_sources.is_open())
    {
        outfile__array_loihi_synapses_2_sources.write(reinterpret_cast<char*>(_array_loihi_synapses_2_sources), 358800*sizeof(_array_loihi_synapses_2_sources[0]));
        outfile__array_loihi_synapses_2_sources.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_2_sources." << endl;
    }
    ofstream outfile__array_loihi_synapses_2_targets;
    outfile__array_loihi_synapses_2_targets.open(results_dir + "_array_loihi_synapses_2_targets_3916140980", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_2_targets.is_open())
    {
        outfile__array_loihi_synapses_2_targets.write(reinterpret_cast<char*>(_array_loihi_synapses_2_targets), 358800*sizeof(_array_loihi_synapses_2_targets[0]));
        outfile__array_loihi_synapses_2_targets.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_2_targets." << endl;
    }
    ofstream outfile__array_loihi_synapses_3_N;
    outfile__array_loihi_synapses_3_N.open(results_dir + "_array_loihi_synapses_3_N_3202299798", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_3_N.is_open())
    {
        outfile__array_loihi_synapses_3_N.write(reinterpret_cast<char*>(_array_loihi_synapses_3_N), 1*sizeof(_array_loihi_synapses_3_N[0]));
        outfile__array_loihi_synapses_3_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_3_N." << endl;
    }
    ofstream outfile__array_loihi_synapses_3_sources;
    outfile__array_loihi_synapses_3_sources.open(results_dir + "_array_loihi_synapses_3_sources_2198797846", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_3_sources.is_open())
    {
        outfile__array_loihi_synapses_3_sources.write(reinterpret_cast<char*>(_array_loihi_synapses_3_sources), 1*sizeof(_array_loihi_synapses_3_sources[0]));
        outfile__array_loihi_synapses_3_sources.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_3_sources." << endl;
    }
    ofstream outfile__array_loihi_synapses_3_targets;
    outfile__array_loihi_synapses_3_targets.open(results_dir + "_array_loihi_synapses_3_targets_4262495735", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_3_targets.is_open())
    {
        outfile__array_loihi_synapses_3_targets.write(reinterpret_cast<char*>(_array_loihi_synapses_3_targets), 1*sizeof(_array_loihi_synapses_3_targets[0]));
        outfile__array_loihi_synapses_3_targets.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_3_targets." << endl;
    }
    ofstream outfile__array_loihi_synapses_4_N;
    outfile__array_loihi_synapses_4_N.open(results_dir + "_array_loihi_synapses_4_N_3146785043", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_4_N.is_open())
    {
        outfile__array_loihi_synapses_4_N.write(reinterpret_cast<char*>(_array_loihi_synapses_4_N), 1*sizeof(_array_loihi_synapses_4_N[0]));
        outfile__array_loihi_synapses_4_N.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_4_N." << endl;
    }
    ofstream outfile__array_loihi_synapses_4_sources;
    outfile__array_loihi_synapses_4_sources.open(results_dir + "_array_loihi_synapses_4_sources_3882849247", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_4_sources.is_open())
    {
        outfile__array_loihi_synapses_4_sources.write(reinterpret_cast<char*>(_array_loihi_synapses_4_sources), 1*sizeof(_array_loihi_synapses_4_sources[0]));
        outfile__array_loihi_synapses_4_sources.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_4_sources." << endl;
    }
    ofstream outfile__array_loihi_synapses_4_targets;
    outfile__array_loihi_synapses_4_targets.open(results_dir + "_array_loihi_synapses_4_targets_2591156286", ios::binary | ios::out);
    if(outfile__array_loihi_synapses_4_targets.is_open())
    {
        outfile__array_loihi_synapses_4_targets.write(reinterpret_cast<char*>(_array_loihi_synapses_4_targets), 1*sizeof(_array_loihi_synapses_4_targets[0]));
        outfile__array_loihi_synapses_4_targets.close();
    } else
    {
        std::cout << "Error writing output file for _array_loihi_synapses_4_targets." << endl;
    }

    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_1__timebins;
    outfile__dynamic_array_loihi_spikegeneratorgroup_1__timebins.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_1__timebins_3693937706", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_1__timebins.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_1__timebins.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_1__timebins.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_1__timebins[0]), _dynamic_array_loihi_spikegeneratorgroup_1__timebins.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_1__timebins[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_1__timebins.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_1__timebins." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_1_neuron_index;
    outfile__dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_1_neuron_index_3635268193", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_1_neuron_index[0]), _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_1_neuron_index[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_neuron_index.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_1_neuron_index." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_number;
    outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_number.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_1_spike_number_2873490769", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_number.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_1_spike_number.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_number.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_1_spike_number[0]), _dynamic_array_loihi_spikegeneratorgroup_1_spike_number.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_1_spike_number[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_number.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_1_spike_number." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_time;
    outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_time.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_1_spike_time_1965867983", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_time.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_1_spike_time.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_time.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_1_spike_time[0]), _dynamic_array_loihi_spikegeneratorgroup_1_spike_time.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_1_spike_time[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_1_spike_time.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_1_spike_time." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_2__timebins;
    outfile__dynamic_array_loihi_spikegeneratorgroup_2__timebins.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_2__timebins_1171218987", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_2__timebins.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_2__timebins.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_2__timebins.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_2__timebins[0]), _dynamic_array_loihi_spikegeneratorgroup_2__timebins.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_2__timebins[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_2__timebins.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_2__timebins." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_2_neuron_index;
    outfile__dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_2_neuron_index_2764894138", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_2_neuron_index[0]), _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_2_neuron_index[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_neuron_index.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_2_neuron_index." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_number;
    outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_number.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_2_spike_number_3609516170", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_number.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_2_spike_number.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_number.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_2_spike_number[0]), _dynamic_array_loihi_spikegeneratorgroup_2_spike_number.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_2_spike_number[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_number.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_2_spike_number." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_time;
    outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_time.open(results_dir + "_dynamic_array_loihi_spikegeneratorgroup_2_spike_time_45224255", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_time.is_open())
    {
        if (! _dynamic_array_loihi_spikegeneratorgroup_2_spike_time.empty() )
        {
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_time.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikegeneratorgroup_2_spike_time[0]), _dynamic_array_loihi_spikegeneratorgroup_2_spike_time.size()*sizeof(_dynamic_array_loihi_spikegeneratorgroup_2_spike_time[0]));
            outfile__dynamic_array_loihi_spikegeneratorgroup_2_spike_time.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikegeneratorgroup_2_spike_time." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikemonitor_1_i;
    outfile__dynamic_array_loihi_spikemonitor_1_i.open(results_dir + "_dynamic_array_loihi_spikemonitor_1_i_3886670442", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikemonitor_1_i.is_open())
    {
        if (! _dynamic_array_loihi_spikemonitor_1_i.empty() )
        {
            outfile__dynamic_array_loihi_spikemonitor_1_i.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikemonitor_1_i[0]), _dynamic_array_loihi_spikemonitor_1_i.size()*sizeof(_dynamic_array_loihi_spikemonitor_1_i[0]));
            outfile__dynamic_array_loihi_spikemonitor_1_i.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikemonitor_1_i." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikemonitor_1_t;
    outfile__dynamic_array_loihi_spikemonitor_1_t.open(results_dir + "_dynamic_array_loihi_spikemonitor_1_t_2226097843", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikemonitor_1_t.is_open())
    {
        if (! _dynamic_array_loihi_spikemonitor_1_t.empty() )
        {
            outfile__dynamic_array_loihi_spikemonitor_1_t.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikemonitor_1_t[0]), _dynamic_array_loihi_spikemonitor_1_t.size()*sizeof(_dynamic_array_loihi_spikemonitor_1_t[0]));
            outfile__dynamic_array_loihi_spikemonitor_1_t.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikemonitor_1_t." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikemonitor_i;
    outfile__dynamic_array_loihi_spikemonitor_i.open(results_dir + "_dynamic_array_loihi_spikemonitor_i_3459612717", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikemonitor_i.is_open())
    {
        if (! _dynamic_array_loihi_spikemonitor_i.empty() )
        {
            outfile__dynamic_array_loihi_spikemonitor_i.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikemonitor_i[0]), _dynamic_array_loihi_spikemonitor_i.size()*sizeof(_dynamic_array_loihi_spikemonitor_i[0]));
            outfile__dynamic_array_loihi_spikemonitor_i.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikemonitor_i." << endl;
    }
    ofstream outfile__dynamic_array_loihi_spikemonitor_t;
    outfile__dynamic_array_loihi_spikemonitor_t.open(results_dir + "_dynamic_array_loihi_spikemonitor_t_2905861364", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_spikemonitor_t.is_open())
    {
        if (! _dynamic_array_loihi_spikemonitor_t.empty() )
        {
            outfile__dynamic_array_loihi_spikemonitor_t.write(reinterpret_cast<char*>(&_dynamic_array_loihi_spikemonitor_t[0]), _dynamic_array_loihi_spikemonitor_t.size()*sizeof(_dynamic_array_loihi_spikemonitor_t[0]));
            outfile__dynamic_array_loihi_spikemonitor_t.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_spikemonitor_t." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1__synaptic_post;
    outfile__dynamic_array_loihi_synapses_1__synaptic_post.open(results_dir + "_dynamic_array_loihi_synapses_1__synaptic_post_178252123", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1__synaptic_post.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1__synaptic_post.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1__synaptic_post.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1__synaptic_post[0]), _dynamic_array_loihi_synapses_1__synaptic_post.size()*sizeof(_dynamic_array_loihi_synapses_1__synaptic_post[0]));
            outfile__dynamic_array_loihi_synapses_1__synaptic_post.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1__synaptic_post." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1__synaptic_pre;
    outfile__dynamic_array_loihi_synapses_1__synaptic_pre.open(results_dir + "_dynamic_array_loihi_synapses_1__synaptic_pre_2610288017", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1__synaptic_pre.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1__synaptic_pre.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1__synaptic_pre.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1__synaptic_pre[0]), _dynamic_array_loihi_synapses_1__synaptic_pre.size()*sizeof(_dynamic_array_loihi_synapses_1__synaptic_pre[0]));
            outfile__dynamic_array_loihi_synapses_1__synaptic_pre.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1__synaptic_pre." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_add_or_not;
    outfile__dynamic_array_loihi_synapses_1_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_1_add_or_not_4130764346", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_add_or_not[0]), _dynamic_array_loihi_synapses_1_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_1_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_1_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_delay;
    outfile__dynamic_array_loihi_synapses_1_delay.open(results_dir + "_dynamic_array_loihi_synapses_1_delay_4111774393", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_delay.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_delay.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_delay.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_delay[0]), _dynamic_array_loihi_synapses_1_delay.size()*sizeof(_dynamic_array_loihi_synapses_1_delay[0]));
            outfile__dynamic_array_loihi_synapses_1_delay.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_delay." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_delay_1;
    outfile__dynamic_array_loihi_synapses_1_delay_1.open(results_dir + "_dynamic_array_loihi_synapses_1_delay_1_1028415771", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_delay_1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_delay_1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_delay_1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_delay_1[0]), _dynamic_array_loihi_synapses_1_delay_1.size()*sizeof(_dynamic_array_loihi_synapses_1_delay_1[0]));
            outfile__dynamic_array_loihi_synapses_1_delay_1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_delay_1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_N_incoming;
    outfile__dynamic_array_loihi_synapses_1_N_incoming.open(results_dir + "_dynamic_array_loihi_synapses_1_N_incoming_1550781991", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_N_incoming.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_N_incoming.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_N_incoming.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_N_incoming[0]), _dynamic_array_loihi_synapses_1_N_incoming.size()*sizeof(_dynamic_array_loihi_synapses_1_N_incoming[0]));
            outfile__dynamic_array_loihi_synapses_1_N_incoming.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_N_incoming." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_N_outgoing;
    outfile__dynamic_array_loihi_synapses_1_N_outgoing.open(results_dir + "_dynamic_array_loihi_synapses_1_N_outgoing_2071166717", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_N_outgoing.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_N_outgoing.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_N_outgoing.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_N_outgoing[0]), _dynamic_array_loihi_synapses_1_N_outgoing.size()*sizeof(_dynamic_array_loihi_synapses_1_N_outgoing[0]));
            outfile__dynamic_array_loihi_synapses_1_N_outgoing.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_N_outgoing." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_w;
    outfile__dynamic_array_loihi_synapses_1_w.open(results_dir + "_dynamic_array_loihi_synapses_1_w_3855972359", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_w.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_w.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_w.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_w[0]), _dynamic_array_loihi_synapses_1_w.size()*sizeof(_dynamic_array_loihi_synapses_1_w[0]));
            outfile__dynamic_array_loihi_synapses_1_w.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_w." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_w_act;
    outfile__dynamic_array_loihi_synapses_1_w_act.open(results_dir + "_dynamic_array_loihi_synapses_1_w_act_161335874", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_w_act.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_w_act.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_w_act.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_w_act[0]), _dynamic_array_loihi_synapses_1_w_act.size()*sizeof(_dynamic_array_loihi_synapses_1_w_act[0]));
            outfile__dynamic_array_loihi_synapses_1_w_act.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_w_act." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_x0;
    outfile__dynamic_array_loihi_synapses_1_x0.open(results_dir + "_dynamic_array_loihi_synapses_1_x0_3988947765", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_x0.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_x0.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_x0.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_x0[0]), _dynamic_array_loihi_synapses_1_x0.size()*sizeof(_dynamic_array_loihi_synapses_1_x0[0]));
            outfile__dynamic_array_loihi_synapses_1_x0.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_x0." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_x1;
    outfile__dynamic_array_loihi_synapses_1_x1.open(results_dir + "_dynamic_array_loihi_synapses_1_x1_2596647843", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_x1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_x1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_x1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_x1[0]), _dynamic_array_loihi_synapses_1_x1.size()*sizeof(_dynamic_array_loihi_synapses_1_x1[0]));
            outfile__dynamic_array_loihi_synapses_1_x1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_x1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_x1_add_or_not;
    outfile__dynamic_array_loihi_synapses_1_x1_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_1_x1_add_or_not_1635985161", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_x1_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_x1_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_x1_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_x1_add_or_not[0]), _dynamic_array_loihi_synapses_1_x1_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_1_x1_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_1_x1_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_x1_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_y0;
    outfile__dynamic_array_loihi_synapses_1_y0.open(results_dir + "_dynamic_array_loihi_synapses_1_y0_4107907700", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_y0.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_y0.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_y0.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_y0[0]), _dynamic_array_loihi_synapses_1_y0.size()*sizeof(_dynamic_array_loihi_synapses_1_y0[0]));
            outfile__dynamic_array_loihi_synapses_1_y0.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_y0." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_y1;
    outfile__dynamic_array_loihi_synapses_1_y1.open(results_dir + "_dynamic_array_loihi_synapses_1_y1_2212397794", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_y1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_y1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_y1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_y1[0]), _dynamic_array_loihi_synapses_1_y1.size()*sizeof(_dynamic_array_loihi_synapses_1_y1[0]));
            outfile__dynamic_array_loihi_synapses_1_y1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_y1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_1_y1_add_or_not;
    outfile__dynamic_array_loihi_synapses_1_y1_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_1_y1_add_or_not_3155558028", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_1_y1_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_1_y1_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_1_y1_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_1_y1_add_or_not[0]), _dynamic_array_loihi_synapses_1_y1_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_1_y1_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_1_y1_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_1_y1_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2__synaptic_post;
    outfile__dynamic_array_loihi_synapses_2__synaptic_post.open(results_dir + "_dynamic_array_loihi_synapses_2__synaptic_post_592928169", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2__synaptic_post.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2__synaptic_post.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2__synaptic_post.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2__synaptic_post[0]), _dynamic_array_loihi_synapses_2__synaptic_post.size()*sizeof(_dynamic_array_loihi_synapses_2__synaptic_post[0]));
            outfile__dynamic_array_loihi_synapses_2__synaptic_post.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2__synaptic_post." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2__synaptic_pre;
    outfile__dynamic_array_loihi_synapses_2__synaptic_pre.open(results_dir + "_dynamic_array_loihi_synapses_2__synaptic_pre_2330509288", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2__synaptic_pre.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2__synaptic_pre.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2__synaptic_pre.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2__synaptic_pre[0]), _dynamic_array_loihi_synapses_2__synaptic_pre.size()*sizeof(_dynamic_array_loihi_synapses_2__synaptic_pre[0]));
            outfile__dynamic_array_loihi_synapses_2__synaptic_pre.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2__synaptic_pre." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_add_or_not;
    outfile__dynamic_array_loihi_synapses_2_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_2_add_or_not_2175313098", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_add_or_not[0]), _dynamic_array_loihi_synapses_2_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_2_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_2_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_delay;
    outfile__dynamic_array_loihi_synapses_2_delay.open(results_dir + "_dynamic_array_loihi_synapses_2_delay_3304892452", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_delay.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_delay.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_delay.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_delay[0]), _dynamic_array_loihi_synapses_2_delay.size()*sizeof(_dynamic_array_loihi_synapses_2_delay[0]));
            outfile__dynamic_array_loihi_synapses_2_delay.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_delay." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_delay_1;
    outfile__dynamic_array_loihi_synapses_2_delay_1.open(results_dir + "_dynamic_array_loihi_synapses_2_delay_1_79781342", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_delay_1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_delay_1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_delay_1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_delay_1[0]), _dynamic_array_loihi_synapses_2_delay_1.size()*sizeof(_dynamic_array_loihi_synapses_2_delay_1[0]));
            outfile__dynamic_array_loihi_synapses_2_delay_1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_delay_1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_N_incoming;
    outfile__dynamic_array_loihi_synapses_2_N_incoming.open(results_dir + "_dynamic_array_loihi_synapses_2_N_incoming_737270999", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_N_incoming.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_N_incoming.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_N_incoming.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_N_incoming[0]), _dynamic_array_loihi_synapses_2_N_incoming.size()*sizeof(_dynamic_array_loihi_synapses_2_N_incoming[0]));
            outfile__dynamic_array_loihi_synapses_2_N_incoming.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_N_incoming." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_N_outgoing;
    outfile__dynamic_array_loihi_synapses_2_N_outgoing.open(results_dir + "_dynamic_array_loihi_synapses_2_N_outgoing_216902669", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_N_outgoing.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_N_outgoing.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_N_outgoing.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_N_outgoing[0]), _dynamic_array_loihi_synapses_2_N_outgoing.size()*sizeof(_dynamic_array_loihi_synapses_2_N_outgoing[0]));
            outfile__dynamic_array_loihi_synapses_2_N_outgoing.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_N_outgoing." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_w;
    outfile__dynamic_array_loihi_synapses_2_w.open(results_dir + "_dynamic_array_loihi_synapses_2_w_3885221470", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_w.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_w.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_w.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_w[0]), _dynamic_array_loihi_synapses_2_w.size()*sizeof(_dynamic_array_loihi_synapses_2_w[0]));
            outfile__dynamic_array_loihi_synapses_2_w.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_w." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_w_act;
    outfile__dynamic_array_loihi_synapses_2_w_act.open(results_dir + "_dynamic_array_loihi_synapses_2_w_act_947245279", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_w_act.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_w_act.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_w_act.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_w_act[0]), _dynamic_array_loihi_synapses_2_w_act.size()*sizeof(_dynamic_array_loihi_synapses_2_w_act[0]));
            outfile__dynamic_array_loihi_synapses_2_w_act.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_w_act." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_x0;
    outfile__dynamic_array_loihi_synapses_2_x0.open(results_dir + "_dynamic_array_loihi_synapses_2_x0_4286000347", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_x0.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_x0.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_x0.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_x0[0]), _dynamic_array_loihi_synapses_2_x0.size()*sizeof(_dynamic_array_loihi_synapses_2_x0[0]));
            outfile__dynamic_array_loihi_synapses_2_x0.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_x0." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_x1;
    outfile__dynamic_array_loihi_synapses_2_x1.open(results_dir + "_dynamic_array_loihi_synapses_2_x1_2289048653", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_x1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_x1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_x1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_x1[0]), _dynamic_array_loihi_synapses_2_x1.size()*sizeof(_dynamic_array_loihi_synapses_2_x1[0]));
            outfile__dynamic_array_loihi_synapses_2_x1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_x1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_x1_add_or_not;
    outfile__dynamic_array_loihi_synapses_2_x1_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_2_x1_add_or_not_1895714160", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_x1_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_x1_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_x1_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_x1_add_or_not[0]), _dynamic_array_loihi_synapses_2_x1_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_2_x1_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_2_x1_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_x1_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_y0;
    outfile__dynamic_array_loihi_synapses_2_y0.open(results_dir + "_dynamic_array_loihi_synapses_2_y0_3865845146", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_y0.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_y0.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_y0.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_y0[0]), _dynamic_array_loihi_synapses_2_y0.size()*sizeof(_dynamic_array_loihi_synapses_2_y0[0]));
            outfile__dynamic_array_loihi_synapses_2_y0.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_y0." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_y1;
    outfile__dynamic_array_loihi_synapses_2_y1.open(results_dir + "_dynamic_array_loihi_synapses_2_y1_2439720204", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_y1.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_y1.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_y1.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_y1[0]), _dynamic_array_loihi_synapses_2_y1.size()*sizeof(_dynamic_array_loihi_synapses_2_y1[0]));
            outfile__dynamic_array_loihi_synapses_2_y1.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_y1." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_2_y1_add_or_not;
    outfile__dynamic_array_loihi_synapses_2_y1_add_or_not.open(results_dir + "_dynamic_array_loihi_synapses_2_y1_add_or_not_2909312245", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_2_y1_add_or_not.is_open())
    {
        if (! _dynamic_array_loihi_synapses_2_y1_add_or_not.empty() )
        {
            outfile__dynamic_array_loihi_synapses_2_y1_add_or_not.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_2_y1_add_or_not[0]), _dynamic_array_loihi_synapses_2_y1_add_or_not.size()*sizeof(_dynamic_array_loihi_synapses_2_y1_add_or_not[0]));
            outfile__dynamic_array_loihi_synapses_2_y1_add_or_not.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_2_y1_add_or_not." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3__synaptic_post;
    outfile__dynamic_array_loihi_synapses_3__synaptic_post.open(results_dir + "_dynamic_array_loihi_synapses_3__synaptic_post_2369768504", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3__synaptic_post.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3__synaptic_post.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3__synaptic_post.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3__synaptic_post[0]), _dynamic_array_loihi_synapses_3__synaptic_post.size()*sizeof(_dynamic_array_loihi_synapses_3__synaptic_post[0]));
            outfile__dynamic_array_loihi_synapses_3__synaptic_post.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3__synaptic_post." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3__synaptic_pre;
    outfile__dynamic_array_loihi_synapses_3__synaptic_pre.open(results_dir + "_dynamic_array_loihi_synapses_3__synaptic_pre_856908800", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3__synaptic_pre.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3__synaptic_pre.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3__synaptic_pre.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3__synaptic_pre[0]), _dynamic_array_loihi_synapses_3__synaptic_pre.size()*sizeof(_dynamic_array_loihi_synapses_3__synaptic_pre[0]));
            outfile__dynamic_array_loihi_synapses_3__synaptic_pre.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3__synaptic_pre." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3_delay;
    outfile__dynamic_array_loihi_synapses_3_delay.open(results_dir + "_dynamic_array_loihi_synapses_3_delay_1653318544", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3_delay.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3_delay.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3_delay.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3_delay[0]), _dynamic_array_loihi_synapses_3_delay.size()*sizeof(_dynamic_array_loihi_synapses_3_delay[0]));
            outfile__dynamic_array_loihi_synapses_3_delay.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3_delay." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3_N_incoming;
    outfile__dynamic_array_loihi_synapses_3_N_incoming.open(results_dir + "_dynamic_array_loihi_synapses_3_N_incoming_2958332088", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3_N_incoming.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3_N_incoming.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3_N_incoming.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3_N_incoming[0]), _dynamic_array_loihi_synapses_3_N_incoming.size()*sizeof(_dynamic_array_loihi_synapses_3_N_incoming[0]));
            outfile__dynamic_array_loihi_synapses_3_N_incoming.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3_N_incoming." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3_N_outgoing;
    outfile__dynamic_array_loihi_synapses_3_N_outgoing.open(results_dir + "_dynamic_array_loihi_synapses_3_N_outgoing_2538135650", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3_N_outgoing.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3_N_outgoing.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3_N_outgoing.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3_N_outgoing[0]), _dynamic_array_loihi_synapses_3_N_outgoing.size()*sizeof(_dynamic_array_loihi_synapses_3_N_outgoing[0]));
            outfile__dynamic_array_loihi_synapses_3_N_outgoing.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3_N_outgoing." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3_w;
    outfile__dynamic_array_loihi_synapses_3_w.open(results_dir + "_dynamic_array_loihi_synapses_3_w_3864112233", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3_w.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3_w.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3_w.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3_w[0]), _dynamic_array_loihi_synapses_3_w.size()*sizeof(_dynamic_array_loihi_synapses_3_w[0]));
            outfile__dynamic_array_loihi_synapses_3_w.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3_w." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_3_w_act;
    outfile__dynamic_array_loihi_synapses_3_w_act.open(results_dir + "_dynamic_array_loihi_synapses_3_w_act_2650987371", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_3_w_act.is_open())
    {
        if (! _dynamic_array_loihi_synapses_3_w_act.empty() )
        {
            outfile__dynamic_array_loihi_synapses_3_w_act.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_3_w_act[0]), _dynamic_array_loihi_synapses_3_w_act.size()*sizeof(_dynamic_array_loihi_synapses_3_w_act[0]));
            outfile__dynamic_array_loihi_synapses_3_w_act.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_3_w_act." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4__synaptic_post;
    outfile__dynamic_array_loihi_synapses_4__synaptic_post.open(results_dir + "_dynamic_array_loihi_synapses_4__synaptic_post_1892037709", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4__synaptic_post.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4__synaptic_post.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4__synaptic_post.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4__synaptic_post[0]), _dynamic_array_loihi_synapses_4__synaptic_post.size()*sizeof(_dynamic_array_loihi_synapses_4__synaptic_post[0]));
            outfile__dynamic_array_loihi_synapses_4__synaptic_post.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4__synaptic_post." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4__synaptic_pre;
    outfile__dynamic_array_loihi_synapses_4__synaptic_pre.open(results_dir + "_dynamic_array_loihi_synapses_4__synaptic_pre_2819779354", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4__synaptic_pre.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4__synaptic_pre.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4__synaptic_pre.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4__synaptic_pre[0]), _dynamic_array_loihi_synapses_4__synaptic_pre.size()*sizeof(_dynamic_array_loihi_synapses_4__synaptic_pre[0]));
            outfile__dynamic_array_loihi_synapses_4__synaptic_pre.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4__synaptic_pre." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4_delay;
    outfile__dynamic_array_loihi_synapses_4_delay.open(results_dir + "_dynamic_array_loihi_synapses_4_delay_2804718878", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4_delay.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4_delay.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4_delay.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4_delay[0]), _dynamic_array_loihi_synapses_4_delay.size()*sizeof(_dynamic_array_loihi_synapses_4_delay[0]));
            outfile__dynamic_array_loihi_synapses_4_delay.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4_delay." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4_N_incoming;
    outfile__dynamic_array_loihi_synapses_4_N_incoming.open(results_dir + "_dynamic_array_loihi_synapses_4_N_incoming_3301734711", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4_N_incoming.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4_N_incoming.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4_N_incoming.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4_N_incoming[0]), _dynamic_array_loihi_synapses_4_N_incoming.size()*sizeof(_dynamic_array_loihi_synapses_4_N_incoming[0]));
            outfile__dynamic_array_loihi_synapses_4_N_incoming.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4_N_incoming." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4_N_outgoing;
    outfile__dynamic_array_loihi_synapses_4_N_outgoing.open(results_dir + "_dynamic_array_loihi_synapses_4_N_outgoing_3822062061", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4_N_outgoing.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4_N_outgoing.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4_N_outgoing.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4_N_outgoing[0]), _dynamic_array_loihi_synapses_4_N_outgoing.size()*sizeof(_dynamic_array_loihi_synapses_4_N_outgoing[0]));
            outfile__dynamic_array_loihi_synapses_4_N_outgoing.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4_N_outgoing." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4_w;
    outfile__dynamic_array_loihi_synapses_4_w.open(results_dir + "_dynamic_array_loihi_synapses_4_w_3810441964", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4_w.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4_w.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4_w.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4_w[0]), _dynamic_array_loihi_synapses_4_w.size()*sizeof(_dynamic_array_loihi_synapses_4_w[0]));
            outfile__dynamic_array_loihi_synapses_4_w.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4_w." << endl;
    }
    ofstream outfile__dynamic_array_loihi_synapses_4_w_act;
    outfile__dynamic_array_loihi_synapses_4_w_act.open(results_dir + "_dynamic_array_loihi_synapses_4_w_act_1537598949", ios::binary | ios::out);
    if(outfile__dynamic_array_loihi_synapses_4_w_act.is_open())
    {
        if (! _dynamic_array_loihi_synapses_4_w_act.empty() )
        {
            outfile__dynamic_array_loihi_synapses_4_w_act.write(reinterpret_cast<char*>(&_dynamic_array_loihi_synapses_4_w_act[0]), _dynamic_array_loihi_synapses_4_w_act.size()*sizeof(_dynamic_array_loihi_synapses_4_w_act[0]));
            outfile__dynamic_array_loihi_synapses_4_w_act.close();
        }
    } else
    {
        std::cout << "Error writing output file for _dynamic_array_loihi_synapses_4_w_act." << endl;
    }

    // Write last run info to disk
    ofstream outfile_last_run_info;
    outfile_last_run_info.open(results_dir + "last_run_info.txt", ios::out);
    if(outfile_last_run_info.is_open())
    {
        outfile_last_run_info << (Network::_last_run_time) << " " << (Network::_last_run_completed_fraction) << std::endl;
        outfile_last_run_info.close();
    } else
    {
        std::cout << "Error writing last run info to file." << std::endl;
    }
}

void _dealloc_arrays()
{
    using namespace brian;


    // static arrays
    if(_static_array__array_loihi_synapses_1_sources!=0)
    {
        delete [] _static_array__array_loihi_synapses_1_sources;
        _static_array__array_loihi_synapses_1_sources = 0;
    }
    if(_static_array__array_loihi_synapses_1_targets!=0)
    {
        delete [] _static_array__array_loihi_synapses_1_targets;
        _static_array__array_loihi_synapses_1_targets = 0;
    }
    if(_static_array__array_loihi_synapses_2_sources!=0)
    {
        delete [] _static_array__array_loihi_synapses_2_sources;
        _static_array__array_loihi_synapses_2_sources = 0;
    }
    if(_static_array__array_loihi_synapses_2_targets!=0)
    {
        delete [] _static_array__array_loihi_synapses_2_targets;
        _static_array__array_loihi_synapses_2_targets = 0;
    }
}

