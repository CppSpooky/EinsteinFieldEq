#include "image.hpp"
#include <fstream>

int main() {

	std::ofstream file("test2.txt");

	black_hole h(1000, 1000, 550);

	std::vector<ray> all_rays = { ray(std::tuple<long, long>(100, 100), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 200), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 300), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 400), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 500), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 600), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 700), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 800), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 900), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1000), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1100), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1200), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1300), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1400), 2, 0, false, h),
								ray(std::tuple<long, long>(100, 1500), 2, 0, false, h)
	};

	//ray s(std::tuple<long, long>(100, 350), 5, 1, false, h);


	for (long i = 0; i < 300; i++) {

		// Create Filename
		std::string filename = "t_" + std::to_string(i) + ".webp";
		char* f = const_cast<char*>(filename.data());
		
		//Create Image
		Image image(2001, 2001, 3);
		h.draw(image);

		for (auto& x : all_rays) {
			x.draw(image);
			x.iterate(5.0);
		}

		image.export_image(f);
		file << "dwebp " + filename << " -o " + std::to_string(i) + ".png\n";
		std::cout << i << std::endl;
	}


	return 1;
}