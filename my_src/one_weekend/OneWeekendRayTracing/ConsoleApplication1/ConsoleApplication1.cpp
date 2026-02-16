// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <algorithm>

#include "color.h"
#include "vec3.h"
#include "ray.h"

double hit_sphere(const point3& center, double radius, const ray& r) {
	// CQ is the vector center - origin (of the ray)
	auto CQ = center - r.origin();
	auto a = r.direction().length_squared();
	auto h = dot(r.direction(), CQ);
	auto c = CQ.length_squared() - radius * radius;
	auto discriminant = h * h - a * c;

	if (discriminant < 0)
		return -1;

	// calculating discriminant of the quadratic equation to see if there are any solutions
	return (h - std::sqrt(discriminant)) / a;
}


color ray_color(const ray& r) {
	auto t = hit_sphere(point3(0, 0, -1), 0.5, r);
	if (t > 0)
	{
		vec3 N = unit_vector(r.at(t) - vec3(0, 0, -1));
		return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
	}

	auto unit_ray = unit_vector(r.direction());
	auto a = (unit_ray.y() + 1) * 0.5; // changing range to be from 0 to 1
	return (1 - a) * color(1, 1, 1) + a * color(0, 0, 1);
}

int main()
{
	// ratio = width / height 
	auto aspect_ration = 16.0 / 9.0;
	int width = 400;

	// Calculate the image height
	int height = std::max(int(width / aspect_ration), 1);

	// Camera 
	auto focal_length = 1.0;
	auto viewport_height = 2.0;
	auto viewport_width = viewport_height * (double(width) / height);
	auto camera_center = point3(0, 0, 0);

	// Vectors 
	auto viewport_u = vec3(viewport_width, 0, 0);
	auto viewport_v = vec3(0, -viewport_height, 0);

	// Calculate pixel deltas from pixel to pixel
	auto pixel_delta_u = viewport_u / width;
	auto pixel_delta_v = viewport_v / height;

	// 
	auto viewpor_upper_left = camera_center - (vec3(0, 0, focal_length) + viewport_u / 2 + viewport_v / 2);
	auto pixel_origin_location = viewpor_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

	// Render
	std::cout << "P3\n" << width << " " << height << "\n255\n";

	for (int j = 0; j < height; j++) {
		std::clog << "\rScanlines remaining: " << (height - j) << ' ' << std::flush;
		for (int i = 0; i < width; i++) {
			auto pixel_center = pixel_origin_location + (i * pixel_delta_u) + (j * pixel_delta_v);
			auto ray_direction = pixel_center - camera_center;
			ray r(camera_center, ray_direction);

			color pixel_color = ray_color(r);

			write_color(std::cout, pixel_color);
		}
	}
	std::clog << "\rDone.                        \n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
