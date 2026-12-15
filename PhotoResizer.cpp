#include "PhotoResizer.h"

void PhotoResizer::checkNumberOfFiles()
{
	int count{ };

	std::filesystem::path p1{ "Game/Textures/Items/Sprites_64" };
	int a = 1;
	for (auto& p : std::filesystem::directory_iterator(p1))
	{
		std::string structName = "image" + std::to_string(count);
		imageStruct img {
			p.path().string(),
			p.path().filename().string(),
		};
		files.push_back(img);
		++count;
	}
}

void PhotoResizer::resizePictures()
{	
	isResizing = true;

	checkNumberOfFiles();
	for (int i = 0; i < files.size(); i++) {

        cv::Mat image = cv::imread(files[i].dir);
		if (image.size().height != 32 && image.size().width != 32) {
			if (image.empty()) {
				std::cout << "Could not open or find the image!" << std::endl;
			}
			int new_width = 32;
			int new_height = 32;
			cv::Mat resized_image;
			cv::resize(image, resized_image, cv::Size(new_width, new_height));
			cv::imwrite(files[i].dir, resized_image);
		}
		else
		{
			std::cout << i << " is Resized";
		}
	}
	isResizing = false;
}
