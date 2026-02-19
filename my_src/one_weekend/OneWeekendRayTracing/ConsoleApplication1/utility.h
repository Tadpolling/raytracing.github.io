#pragma once

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <cstdlib>



// Usings
using std::make_shared;
using std::shared_ptr;

// Constants 
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// utility functions 

inline double degrees_to_radians(double degrees) {
	return degrees * pi / 180.0;
}

inline double random_double() {
	// returns random real value in range [0,1)
	return std::rand() / (RAND_MAX + 1.0);
}


inline double random_double(double min, double max) {
	// returns random real in range [min,max)
	return (max - min) * random_double() + min;
}
#include "vec3.h"
#include "color.h"
#include "ray.h"
#include "interval.h"