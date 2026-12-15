#include<opencv2/opencv.hpp>
#include<iostream>
#include <filesystem>
#include <vector>
class PhotoResizer
{
public:
	void checkNumberOfFiles();
	void resizePictures();
	bool isResizing = false;
	int startNum = 0;
	struct imageStruct {
		cv::String dir; 
		cv::String filename;
	};
	std::vector<imageStruct> files;
	int maxNum = files.size();

private:

};


