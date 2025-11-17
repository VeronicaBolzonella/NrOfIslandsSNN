#include "code_objects/loihi_synapses_1_stateupdater_codeobject.h"
#include "objects.h"
#include "brianlib/common_math.h"
#include "brianlib/stdint_compat.h"
#include<cmath>
#include<ctime>
#include<iostream>
#include<fstream>
#include<climits>

////// SUPPORT CODE ///////
namespace {
        
    #define _brian_abs std::abs
    template <typename T>
    static inline T _clip(const T value, const double a_min, const double a_max)
    {
        if (value < a_min)
            return a_min;
        if (value > a_max)
            return a_max;
        return value;
    }
    template <typename T> static inline int _sign(T val) {
        return (T(0) < val) - (val < T(0));
    }
    template < typename T1, typename T2 > struct _higher_type;
    template < > struct _higher_type<int32_t,int32_t> { typedef int32_t type; };
    template < > struct _higher_type<int32_t,int64_t> { typedef int64_t type; };
    template < > struct _higher_type<int32_t,float> { typedef float type; };
    template < > struct _higher_type<int32_t,double> { typedef double type; };
    template < > struct _higher_type<int32_t,long double> { typedef long double type; };
    template < > struct _higher_type<int64_t,int32_t> { typedef int64_t type; };
    template < > struct _higher_type<int64_t,int64_t> { typedef int64_t type; };
    template < > struct _higher_type<int64_t,float> { typedef float type; };
    template < > struct _higher_type<int64_t,double> { typedef double type; };
    template < > struct _higher_type<int64_t,long double> { typedef long double type; };
    template < > struct _higher_type<float,int32_t> { typedef float type; };
    template < > struct _higher_type<float,int64_t> { typedef float type; };
    template < > struct _higher_type<float,float> { typedef float type; };
    template < > struct _higher_type<float,double> { typedef double type; };
    template < > struct _higher_type<float,long double> { typedef long double type; };
    template < > struct _higher_type<double,int32_t> { typedef double type; };
    template < > struct _higher_type<double,int64_t> { typedef double type; };
    template < > struct _higher_type<double,float> { typedef double type; };
    template < > struct _higher_type<double,double> { typedef double type; };
    template < > struct _higher_type<double,long double> { typedef long double type; };
    template < > struct _higher_type<long double,int32_t> { typedef long double type; };
    template < > struct _higher_type<long double,int64_t> { typedef long double type; };
    template < > struct _higher_type<long double,float> { typedef long double type; };
    template < > struct _higher_type<long double,double> { typedef long double type; };
    template < > struct _higher_type<long double,long double> { typedef long double type; };
    // General template, used for floating point types
    template < typename T1, typename T2 >
    static inline typename _higher_type<T1,T2>::type
    _brian_mod(T1 x, T2 y)
    {
        return x-y*floor(1.0*x/y);
    }
    // Specific implementations for integer types
    // (from Cython, see LICENSE file)
    template <>
    inline int32_t _brian_mod(int32_t x, int32_t y)
    {
        int32_t r = x % y;
        r += ((r != 0) & ((r ^ y) < 0)) * y;
        return r;
    }
    template <>
    inline int64_t _brian_mod(int32_t x, int64_t y)
    {
        int64_t r = x % y;
        r += ((r != 0) & ((r ^ y) < 0)) * y;
        return r;
    }
    template <>
    inline int64_t _brian_mod(int64_t x, int32_t y)
    {
        int64_t r = x % y;
        r += ((r != 0) & ((r ^ y) < 0)) * y;
        return r;
    }
    template <>
    inline int64_t _brian_mod(int64_t x, int64_t y)
    {
        int64_t r = x % y;
        r += ((r != 0) & ((r ^ y) < 0)) * y;
        return r;
    }
    // General implementation, used for floating point types
    template < typename T1, typename T2 >
    static inline typename _higher_type<T1,T2>::type
    _brian_floordiv(T1 x, T2 y)
    {{
        return floor(1.0*x/y);
    }}
    // Specific implementations for integer types
    // (from Cython, see LICENSE file)
    template <>
    inline int32_t _brian_floordiv<int32_t, int32_t>(int32_t a, int32_t b) {
        int32_t q = a / b;
        int32_t r = a - q*b;
        q -= ((r != 0) & ((r ^ b) < 0));
        return q;
    }
    template <>
    inline int64_t _brian_floordiv<int32_t, int64_t>(int32_t a, int64_t b) {
        int64_t q = a / b;
        int64_t r = a - q*b;
        q -= ((r != 0) & ((r ^ b) < 0));
        return q;
    }
    template <>
    inline int64_t _brian_floordiv<int64_t, int>(int64_t a, int32_t b) {
        int64_t q = a / b;
        int64_t r = a - q*b;
        q -= ((r != 0) & ((r ^ b) < 0));
        return q;
    }
    template <>
    inline int64_t _brian_floordiv<int64_t, int64_t>(int64_t a, int64_t b) {
        int64_t q = a / b;
        int64_t r = a - q*b;
        q -= ((r != 0) & ((r ^ b) < 0));
        return q;
    }
    #ifdef _MSC_VER
    #define _brian_pow(x, y) (pow((double)(x), (y)))
    #else
    #define _brian_pow(x, y) (pow((x), (y)))
    #endif

}

////// HASH DEFINES ///////



void _run_loihi_synapses_1_stateupdater_codeobject()
{
    using namespace brian;


    ///// CONSTANTS ///////////
    const size_t _numN = 1;
double* const _array_loihi_synapses_1_add_or_not = _dynamic_array_loihi_synapses_1_add_or_not.empty()? 0 : &_dynamic_array_loihi_synapses_1_add_or_not[0];
const size_t _numadd_or_not = _dynamic_array_loihi_synapses_1_add_or_not.size();
const size_t _numdt = 1;
const double ms = 0.001;
double* const _array_loihi_synapses_1_w = _dynamic_array_loihi_synapses_1_w.empty()? 0 : &_dynamic_array_loihi_synapses_1_w[0];
const size_t _numw = _dynamic_array_loihi_synapses_1_w.size();
double* const _array_loihi_synapses_1_w_act = _dynamic_array_loihi_synapses_1_w_act.empty()? 0 : &_dynamic_array_loihi_synapses_1_w_act[0];
const size_t _numw_act = _dynamic_array_loihi_synapses_1_w_act.size();
double* const _array_loihi_synapses_1_x0 = _dynamic_array_loihi_synapses_1_x0.empty()? 0 : &_dynamic_array_loihi_synapses_1_x0[0];
const size_t _numx0 = _dynamic_array_loihi_synapses_1_x0.size();
double* const _array_loihi_synapses_1_x1 = _dynamic_array_loihi_synapses_1_x1.empty()? 0 : &_dynamic_array_loihi_synapses_1_x1[0];
const size_t _numx1 = _dynamic_array_loihi_synapses_1_x1.size();
double* const _array_loihi_synapses_1_x1_add_or_not = _dynamic_array_loihi_synapses_1_x1_add_or_not.empty()? 0 : &_dynamic_array_loihi_synapses_1_x1_add_or_not[0];
const size_t _numx1_add_or_not = _dynamic_array_loihi_synapses_1_x1_add_or_not.size();
double* const _array_loihi_synapses_1_y0 = _dynamic_array_loihi_synapses_1_y0.empty()? 0 : &_dynamic_array_loihi_synapses_1_y0[0];
const size_t _numy0 = _dynamic_array_loihi_synapses_1_y0.size();
double* const _array_loihi_synapses_1_y1 = _dynamic_array_loihi_synapses_1_y1.empty()? 0 : &_dynamic_array_loihi_synapses_1_y1[0];
const size_t _numy1 = _dynamic_array_loihi_synapses_1_y1.size();
double* const _array_loihi_synapses_1_y1_add_or_not = _dynamic_array_loihi_synapses_1_y1_add_or_not.empty()? 0 : &_dynamic_array_loihi_synapses_1_y1_add_or_not[0];
const size_t _numy1_add_or_not = _dynamic_array_loihi_synapses_1_y1_add_or_not.size();
    ///// POINTERS ////////////
        
    int32_t*   _ptr_array_loihi_synapses_1_N = _array_loihi_synapses_1_N;
    double* __restrict  _ptr_array_loihi_synapses_1_add_or_not = _array_loihi_synapses_1_add_or_not;
    double*   _ptr_array_defaultclock_dt = _array_defaultclock_dt;
    double* __restrict  _ptr_array_loihi_synapses_1_w = _array_loihi_synapses_1_w;
    double* __restrict  _ptr_array_loihi_synapses_1_w_act = _array_loihi_synapses_1_w_act;
    double* __restrict  _ptr_array_loihi_synapses_1_x0 = _array_loihi_synapses_1_x0;
    double* __restrict  _ptr_array_loihi_synapses_1_x1 = _array_loihi_synapses_1_x1;
    double* __restrict  _ptr_array_loihi_synapses_1_x1_add_or_not = _array_loihi_synapses_1_x1_add_or_not;
    double* __restrict  _ptr_array_loihi_synapses_1_y0 = _array_loihi_synapses_1_y0;
    double* __restrict  _ptr_array_loihi_synapses_1_y1 = _array_loihi_synapses_1_y1;
    double* __restrict  _ptr_array_loihi_synapses_1_y1_add_or_not = _array_loihi_synapses_1_y1_add_or_not;


    //// MAIN CODE ////////////
    // scalar code
    const size_t _vectorisation_idx = -1;
        
    const double dt = _ptr_array_defaultclock_dt[0];
    const int64_t __x_0_x0 = 0;
    const int64_t __x_0_y0 = 0;
    const int64_t _x0 = int_(__x_0_x0);
    const int64_t _y0 = int_(__x_0_y0);
    const double _lio_1 = 1.0f*dt/ms;


    const int _N = _array_loihi_synapses_1_N[0];
    #pragma omp parallel for schedule(static)
    for(int _idx=0; _idx<_N; _idx++)
    {
        // vector code
        const size_t _vectorisation_idx = _idx;
                
        const double add_or_not = _ptr_array_loihi_synapses_1_add_or_not[_idx];
        double w = _ptr_array_loihi_synapses_1_w[_idx];
        double x0 = _ptr_array_loihi_synapses_1_x0[_idx];
        double x1 = _ptr_array_loihi_synapses_1_x1[_idx];
        const double x1_add_or_not = _ptr_array_loihi_synapses_1_x1_add_or_not[_idx];
        double y0 = _ptr_array_loihi_synapses_1_y0[_idx];
        double y1 = _ptr_array_loihi_synapses_1_y1[_idx];
        const double y1_add_or_not = _ptr_array_loihi_synapses_1_y1_add_or_not[_idx];
        double w_act;
        const double __x_0_w = _lio_1 * _clip(((2.0 * add_or_not) + w) + (2 * int_(0.5 * int_(ceil(_brian_abs((x0 * y1) - (x1 * y0))) * _sign((x0 * y1) - (x1 * y0))))), - 256, 254);
        const double __x_0_w_act = _lio_1 * _clip(64 * int_(floor(_clip(((2.0 * add_or_not) + w) + (2 * int_(0.5 * int_(ceil(_brian_abs((x0 * y1) - (x1 * y0))) * _sign((x0 * y1) - (x1 * y0))))), - 256, 254))), - 2097088, 2097088);
        const double __x_0_x1 = _lio_1 * (x1_add_or_not + int_(0.9 * x1));
        const double __x_0_y1 = _lio_1 * (y1_add_or_not + int_(0.9 * y1));
        const int64_t _w = int_(__x_0_w);
        const int64_t _w_act = int_(__x_0_w_act);
        const int64_t _x1 = int_(__x_0_x1);
        const int64_t _y1 = int_(__x_0_y1);
        w = _w;
        w_act = _w_act;
        x0 = _x0;
        x1 = _x1;
        y0 = _y0;
        y1 = _y1;
        _ptr_array_loihi_synapses_1_w[_idx] = w;
        _ptr_array_loihi_synapses_1_w_act[_idx] = w_act;
        _ptr_array_loihi_synapses_1_x0[_idx] = x0;
        _ptr_array_loihi_synapses_1_x1[_idx] = x1;
        _ptr_array_loihi_synapses_1_y0[_idx] = y0;
        _ptr_array_loihi_synapses_1_y1[_idx] = y1;

    }

}


