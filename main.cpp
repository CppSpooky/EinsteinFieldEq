#include "image.hpp"
#include <fstream>
#include <chrono>

size_t imageNumber = 0;

int main() {

	std::ofstream file("build_gif.cmd");

	black_hole h(2000, 2500, 1000);

	std::vector<ray> all_rays;
	all_rays.reserve(98);

	for (size_t i = 1; i < 99; i++) {
		all_rays.emplace_back(std::tuple<long, long>(500, 50 + 50 * static_cast<long>(i)), 2, 0, h);
	}

	auto TimepointA = std::chrono::high_resolution_clock::now();

	for (long i = 0; i < 2000; i++) {

		auto TimepointA1 = std::chrono::high_resolution_clock::now();

		// Create Filename
		std::string filename = "t_" + std::to_string(imageNumber) + ".webp";
		std::cout << filename << std::endl;
		//Create Image
		Image image(5000, 5000, 3);
		h.draw(image);

		for (auto& x : all_rays) {

			x.draw(image);

			if (!x.is_destroyed) {
				x.iterate(1.5);
			}
			if (!x.is_destroyed) {
				x.iterate(1.5);
			}
			if (!x.is_destroyed) {
				x.iterate(1.5);
			}
			if (!x.is_destroyed) {
				x.iterate(1.5);
			}
		}

		// Export webp file
		filename = "./sim/" + filename;
		image.export_image(filename);
		++imageNumber;

		//Create batch entry
		file << "C:/librarys/libwebp-1.6.0-windows-x64/bin/dwebp.exe " + filename << " -o ./sim/" + std::to_string(i) + ".png\n";

		auto TimepointB = std::chrono::high_resolution_clock::now();
		auto TimepointC = std::chrono::duration_cast<std::chrono::seconds>(TimepointB- TimepointA);
		auto TimepointD = std::chrono::duration_cast<std::chrono::milliseconds>(TimepointB - TimepointA) / imageNumber;
		auto TimepointE = std::chrono::duration_cast<std::chrono::milliseconds>(TimepointB - TimepointA1);

		// Console progress
		std::system("cls");
		std::cout << i << "\t Total: " << TimepointC << "\t Avg: " << TimepointD << "\t Last: " << TimepointE << "\n";
	}

	//std::system("build_gif.cmd");

}