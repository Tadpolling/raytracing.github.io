#pragma once

#include "utility.h"

class sphere : public hittable {
public:
	sphere(const point3& center, double radius, shared_ptr<material> mat) : center(center), radius(std::fmax(0, radius)), mat(mat) {}

	bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
		// CQ is the vector center - origin (of the ray)
		auto CQ = center - r.origin();
		auto a = r.direction().length_squared();
		auto h = dot(r.direction(), CQ);
		auto c = CQ.length_squared() - radius * radius;
		auto discriminant = h * h - a * c;

		if (discriminant < 0)
			return false;
		auto sqrt_discriminant = std::sqrt(discriminant);

		auto root = (h - sqrt_discriminant) / a;
		if (!ray_t.surrounds(root)) {
			root = (h + sqrt_discriminant) / a;
			if (!ray_t.surrounds(root))
				return false;
		}
		rec.t = root;
		rec.p = r.at(rec.t);
		vec3 outward_normal = (rec.p - center) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.mat = mat;

		return true;
	}
private:
	point3 center;
	double radius;
	shared_ptr<material> mat;
};