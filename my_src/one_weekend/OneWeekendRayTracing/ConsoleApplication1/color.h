#pragma once

#include "utility.h"
#include "interval.h"

using color = vec3;

void write_color(std::ostream& out, const color& pixel_color)
{
	auto r = pixel_color.x();
	auto g = pixel_color.y();
	auto b = pixel_color.z();

	// Translate the [0,1] component values to the byte range [0,255]
	static const interval intensity_range(0.0, 0.999);
	int rbyte = int(256 * intensity_range.clamp(r));
	int gbyte = int(256 * intensity_range.clamp(g));
	int bbyte = int(256 * intensity_range.clamp(b));

	// Write out the pixel color components
	out << rbyte << " " << gbyte << " " << bbyte << "\n";
}