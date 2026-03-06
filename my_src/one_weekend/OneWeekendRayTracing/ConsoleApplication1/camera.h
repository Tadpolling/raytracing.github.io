#pragma once
#include "utility.h"
#include "hittable.h"
#include "material.h"

class camera {
public:
	// ratio = width / height 
	double aspect_ratio = 16.0 / 9.0;
	int width = 400;
	int num_samples_per_pixel = 10;
	int max_bounces = 10;
	double vfov = 90; // vertical view angle (field of view)

	point3 lookfrom = point3(0, 0, 0);
	point3 lookat = point3(0, 0, -1);
	point3 vup = point3(0, 1, 0);

	double defocus_angle = 0;
	double focus_dist = 10;

	void render(const hittable& world) {

		initialize();
		// Render
		std::cout << "P3\n" << width << " " << height << "\n255\n";

		for (int j = 0; j < height; j++) {
			std::clog << "\rScanlines remaining: " << (height - j) << ' ' << std::flush;
			for (int i = 0; i < width; i++) {
				color pixel_color(0, 0, 0);
				for (int sample = 0; sample < num_samples_per_pixel; sample++) {
					ray r = sample_random_ray(i, j);
					pixel_color += ray_color(r, max_bounces, world);
				}
				write_color(std::cout, pixel_samples_scale * pixel_color);
			}
		}
		std::clog << "\rDone.                        \n";
	}

private:
	int height;
	double pixel_samples_scale;
	point3 center;
	point3 pixel_origin_location;
	vec3 pixel_delta_u;
	vec3 pixel_delta_v;
	vec3 u, v, w; // Camera frame basis vectors
	vec3 defocus_disk_u;
	vec3 defocus_disk_v;

	color ray_color(const ray& r, int depth, const hittable& world) {

		if (depth <= 0)
			return color(0, 0, 0);

		hit_record rec;
		if (world.hit(r, interval(0.001, infinity), rec)) {

			ray scattered;
			color attenuation;
			if (rec.mat->scatter(r, rec, attenuation, scattered))
				return attenuation * ray_color(scattered, depth - 1, world);
			return color(0, 0, 0);
		}

		auto unit_ray = unit_vector(r.direction());
		auto a = (unit_ray.y() + 1) * 0.5; // changing range to be from 0 to 1
		return (1 - a) * color(1, 1, 1) + a * color(0.5, 0.7, 1);
	}

	void initialize() {
		// Calculate the image height
		height = std::max(int(width / aspect_ratio), 1);

		pixel_samples_scale = 1.0 / num_samples_per_pixel;

		center = lookfrom;

		// Camera 
		auto theta = degrees_to_radians(vfov);
		auto h = std::tan(theta / 2);
		auto viewport_height = 2 * h * focus_dist;
		auto viewport_width = viewport_height * (double(width) / height);

		// Calculate u,v,w basis vectors 
		w = unit_vector(lookfrom - lookat);
		u = unit_vector(cross(vup, w));
		v = cross(w, u);

		// Vectors 
		auto viewport_u = viewport_width * u; // Vector across viewport horizontal edge
		auto viewport_v = viewport_height * -v; // Vector down viewoprt vertical edge

		// Calculate pixel deltas from pixel to pixel
		pixel_delta_u = viewport_u / width;
		pixel_delta_v = viewport_v / height;

		// Calculate the location of the upper left pixel 
		auto viewport_upper_left = center - (focus_dist * w + viewport_u / 2 + viewport_v / 2);
		pixel_origin_location = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

		// Calculate the camera defocus disk basis vectors
		auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
		defocus_disk_u = u * defocus_radius;
		defocus_disk_v = v * defocus_radius;
	}

	ray sample_random_ray(int i, int j) const
	{
		// Construct a camera ray originating from the defocus disk and directed at a randomly sampled point around the pixel location i,j
		auto offset = sample_square();
		auto pixel_sample = pixel_origin_location + ((i + offset.x()) * pixel_delta_u) + ((j + offset.y()) * pixel_delta_v);

		auto ray_origin = defocus_angle <=0? center : defocus_disk_sample();
		auto ray_direction = pixel_sample - ray_origin;

		return ray(ray_origin, ray_direction);
	}

	vec3 sample_square() const
	{
		// Returns vector in unit square around 0,0
		return vec3(random_double() - 0.5, random_double() - 0.5, 0);
	}

	point3 defocus_disk_sample() const {
		// Returns a random point in the camra defocus disk
		auto p = random_in_unit_disk();
		return center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
	}

};