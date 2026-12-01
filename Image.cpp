#include "Image.hpp"

Image::Image(long width, long height, long depth)
{
	this->width = width;
	this->height = height;
	this->depth = depth;
	this->location = static_cast<uint8_t*>(malloc(width * height * depth));

	if (this->location == nullptr) {
		throw std::runtime_error("Image::Image this->location == nullptr");
	}

	memset(location, 5, width * height * depth);

}

Image::~Image() {
	free(this->location);
}

void Image::export_image(std::string& path) {

	uint8_t* webp_data = nullptr;

	size_t webp_size = WebPEncodeLosslessRGB(location, static_cast<int>(width), static_cast<int>(height), static_cast<int>(width) * static_cast<int>(depth), &webp_data);

	if (webp_size == 0) {
		throw std::runtime_error("Export_WebP failure: webp_size == 0");
	}

	std::ofstream file;
	file.open(path, std::ios::out | std::ios::binary);

	if (!file.is_open()) {
		WebPFree(webp_data);
		std::string export_path(path);
		throw std::runtime_error("Export_WebP: fopen false: " + export_path);
	}

	file.write(reinterpret_cast<char*>(webp_data), webp_size);
	file.close();

	WebPFree(webp_data);
}


black_hole::black_hole(long x, long y, long rs)
{
	this->x = x;
	this->y = y;
	this->schwarzschild_radius = rs;

	this->mass = (static_cast<double>(schwarzschild_radius) * pow(c, 2)) / G;
}

void black_hole::draw(Image& image)
{
	draw_circle(image, this->x, this->y, this->schwarzschild_radius, 0, 0, 0);
}

ray::ray(std::tuple<long, long> pos, double mov_x, double mov_y, black_hole& b)
{
	this->hole_x = b.x;
	this->hole_y = b.y;
	this->hole_rs = b.schwarzschild_radius;
	this->history.push_back(pos);
	this->fade_stufe = 0;


	double dx = static_cast<double>(std::get<0>(pos)) - hole_x;		// Offset von Ray relativ zum schwarzen Loch
	double dy = static_cast<double>(std::get<1>(pos)) - hole_y;

	this->r = std::hypot(dx, dy);									// berechne r
	this->phi = atan2(dy, dx);										// berechne phi

	if (r < b.schwarzschild_radius) {
		std::cout << "Ray innerhalb des Ereignishorizontes\n";
		return;
	}		

	double radial = (dx * mov_x + dy * mov_y) / r;					// berechne radiale und tangentialen Bewegungsvektor aus mov_x und mov_y
	double tangential = (-dy * mov_x + dx * mov_y) / r;
	double f = 1.0 - hole_rs / r;									// berechne Schwarzschild Faktor = 1 - (2Gm) / (rc^2)

	const double norm = std::hypot(radial, std::sqrt(f) * tangential);
	if (norm == 0.0) {
		throw std::invalid_argument("Ray direction muss ungleich null sein");
	}

	this->dr = radial / norm;
	this->angular_momentum = r * (tangential / norm);

	this->is_destroyed = false;
}

void ray::iterate(double step)
{
	if (this->is_destroyed) {
		if (this->history.size() > 0) {
			this->history.erase(history.begin());
		}

		return;
	}
		
	double tangential_vel = this->angular_momentum / this->r;
	double radial_acc = (tangential_vel * tangential_vel / this->r) * (1.0 - 1.5 * this->hole_rs / this->r);		// Schwarzschild radial acc
	double d_angular = tangential_vel / this->r;

	double next_dr = this->dr + radial_acc * step;
	double next_r = this->r + next_dr * step;

	if (next_r <= this->hole_rs) {
		this->is_destroyed = true;
		return;
	}

	this->dr = next_dr;
	this->r = next_r;
	this->phi = this->phi + d_angular * step;

	// Convert polare in kartesische koordinaten

	long record_x = static_cast<long>(std::lround(hole_x + r * std::cos(phi)));
	long record_y = static_cast<long>(std::lround(hole_y + r * std::sin(phi)));

	history.emplace_back(record_x, record_y);
}

void ray::draw(Image& image)
{
	size_t history_length = history.size();

	if (!this->is_destroyed) {
		for (long i = 0; i < static_cast<long>([history_length] {return history_length < 51z ? history_length : 51z; }()); i++) {
			uint8_t brightness = 255 - static_cast<uint8_t>(i) * 5;
			draw_circle(image, std::get<0>(history[history_length - i - 1]), std::get<1>(history[history_length - i - 1]), 5, brightness, brightness, brightness);
		}

		if (history_length > 51) {
			history.erase(history.begin());
		}
	}

	else {
		
		if (history_length == 0) {
			return;
		}

		int brightness = 255 - fade_stufe * 5;
		size_t i = 0;
		size_t index = 0;

		while ((brightness > 5) && (i < history_length)) {

			index = (history_length - 1) - i;

			draw_circle(image, std::get<0>(history[index]), std::get<1>(history[index]), 5, brightness, brightness, brightness);

			++i;
			brightness -= 5;
		}

		history.erase(history.begin());
		++fade_stufe;

	}
}

void draw_circle(Image& image, long pos_x, long pos_y, long radius, uint8_t r, uint8_t g, uint8_t b)
{
	double c_sq;		// c^2 = a^2 + b^2
	size_t position;	// Pixel position in the array image.location
	long radius_squared = radius * radius;

	long x0, x1, y0, y1;	// Coordiantes of the smallest square that inscribes the circle
	x0 = pos_x - radius;
	x1 = pos_x + radius;
	y0 = pos_y - radius;
	y1 = pos_y + radius;

	if (x0 < 0) {
		x0 = 0;
	}

	if (x1 >= image.width) {
		x1 = image.width - 1;
	}

	if (y0 < 0) {
		y0 = 0;
	}

	if (y1 >= image.height) {
		y1 = image.height - 1;
	}

	// Iterate over all pixels of the square inscribing the circle
	for (long x = x0; x <= x1; x++) {
		for (long y = y0; y <= y1; y++) {

			// c^2 = x^2 + y^2
			c_sq = (pos_x - x) * (pos_x - x) + (pos_y - y) * (pos_y - y);

			// Check if the pixel is contained in the circle
			if (c_sq <= radius_squared) {
				// Plot the point
				position = image.depth * (static_cast<long>(image.width) * static_cast<size_t>(y) + static_cast<size_t>(x));
				image.location[static_cast<size_t>(position)]		= r;
				image.location[static_cast<size_t>(position + 1)]	= g;
				image.location[static_cast<size_t>(position) + 2]	= b;
			}

		}
	}

}

