#include "code_objects/loihi_synapses_1_subexpression_update_codeobject.h"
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
    inline double _rand(const int _vectorisation_idx) {
        return brian::_random_generators[omp_get_thread_num()].rand();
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



void _run_loihi_synapses_1_subexpression_update_codeobject()
{
    using namespace brian;


    ///// CONSTANTS ///////////
    const size_t _numN = 1;
double* const _array_loihi_synapses_1_add_or_not = _dynamic_array_loihi_synapses_1_add_or_not.empty()? 0 : &_dynamic_array_loihi_synapses_1_add_or_not[0];
const size_t _numadd_or_not = _dynamic_array_loihi_synapses_1_add_or_not.size();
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
    double* __restrict  _ptr_array_loihi_synapses_1_x0 = _array_loihi_synapses_1_x0;
    double* __restrict  _ptr_array_loihi_synapses_1_x1 = _array_loihi_synapses_1_x1;
    double* __restrict  _ptr_array_loihi_synapses_1_x1_add_or_not = _array_loihi_synapses_1_x1_add_or_not;
    double* __restrict  _ptr_array_loihi_synapses_1_y0 = _array_loihi_synapses_1_y0;
    double* __restrict  _ptr_array_loihi_synapses_1_y1 = _array_loihi_synapses_1_y1;
    double* __restrict  _ptr_array_loihi_synapses_1_y1_add_or_not = _array_loihi_synapses_1_y1_add_or_not;


    //// MAIN CODE ////////////
    // scalar code
    const size_t _vectorisation_idx = -1;
        


    const int _N = _array_loihi_synapses_1_N[0];
    #pragma omp parallel for schedule(static)
    for(int _idx=0; _idx<_N; _idx++)
    {
        // vector code
        const size_t _vectorisation_idx = _idx;
                
        const double x0 = _ptr_array_loihi_synapses_1_x0[_idx];
        const double x1 = _ptr_array_loihi_synapses_1_x1[_idx];
        const double y0 = _ptr_array_loihi_synapses_1_y0[_idx];
        const double y1 = _ptr_array_loihi_synapses_1_y1[_idx];
        double add_or_not;
        double x1_add_or_not;
        double y1_add_or_not;
        const double x1_new = 0.9 * x1;
        const double x1_int = int_(x1_new);
        const double x1_frac = x1_new - x1_int;
        x1_add_or_not = int_(x1_frac > _rand(_vectorisation_idx));
        const double y1_new = 0.9 * y1;
        const double y1_int = int_(y1_new);
        const double y1_frac = y1_new - y1_int;
        y1_add_or_not = int_(y1_frac > _rand(_vectorisation_idx));
        const double dw_rounded = int_(_sign((x0 * y1) - (y0 * x1)) * ceil(_brian_abs((x0 * y1) - (y0 * x1))));
        const double remainder = _brian_mod(_brian_abs(dw_rounded), 2);
        const double prob = 0.5 * remainder;
        add_or_not = _sign(dw_rounded) * int_(prob > _rand(_vectorisation_idx));
        _ptr_array_loihi_synapses_1_add_or_not[_idx] = add_or_not;
        _ptr_array_loihi_synapses_1_x1_add_or_not[_idx] = x1_add_or_not;
        _ptr_array_loihi_synapses_1_y1_add_or_not[_idx] = y1_add_or_not;

    }

}


