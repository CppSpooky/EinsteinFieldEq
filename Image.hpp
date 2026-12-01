#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include <encode.h>
#include <fstream>
#include <tuple>
#include <string>

const long c = 299792458;
const double G = 6.6743015 * pow(10.0, -11);

struct Image {

	Image(long width, long height, long depth);
	~Image();

	long width, height, depth;
	uint8_t* location;

	void export_image(std::string& path);
	//void plot_random_stars();
};

struct black_hole {

	black_hole(long x, long y, long rs);

	long schwarzschild_radius;
	double mass;
	long x, y;

	void draw(Image& image);
};

struct ray {

	ray(std::tuple<long, long> pos, double mov_x, double mov_y, black_hole& b);

	bool is_destroyed;
	std::vector<std::tuple<long, long>> history;

	double hole_x, hole_y, hole_rs;
	double r, phi, dr;
	double angular_momentum;

	unsigned int fade_stufe;

	void iterate(double step);
	void draw(Image& image);
};

void draw_circle(Image& image, long pos_x, long pos_y, long radius, uint8_t r, uint8_t g, uint8_t b);

void exportRawRGBtoWebP(const char* path, const uint8_t* data, const long width, const long height);

std::vector<uint8_t> raw_webp_data(const std::string& path);