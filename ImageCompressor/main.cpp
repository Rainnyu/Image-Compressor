#include <opencv2/opencv.hpp>
#define CVUI_IMPLEMENTATION
#include "cvui.h"
#include <iostream>
#include <chrono>
#include "SeamCarver.h"

#define WINDOW_NAME "Seam Carving Project"
#define COMPARISM_WINDOW_NAME "Comparison Dynamic & Greedy"

int SeamCarveComparism(cv::Mat& finalImg);

int main()
{
	try
	{
		// Disables all warning that are not errors
		cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);
		cv::Mat window = cv::Mat(768, 1024, CV_8UC3);
		cv::Mat cmpImg;
		cv::Mat cmpImgResize;
		bool showImageGenerated = false;
		cv::namedWindow(WINDOW_NAME, cv::WINDOW_NORMAL);
		cvui::init(WINDOW_NAME);
		while (true)
		{
			cvui::context(WINDOW_NAME);
			// Set window Background color
			window = cv::Scalar(49, 52, 49);

			cvui::beginColumn(window, 50, 50, -1, -1, 10);

			cvui::printf(0.5, 0xff0000, "Main Menu");
			//cvui::beginRow(-1, -1, 20);
			if (cvui::button("Comparison: Dynamic vs Greedy"))
			{
				if (!showImageGenerated)
				{

					if (SeamCarveComparism(cmpImg) == 1)
					{
						showImageGenerated = true;
						cv::namedWindow(COMPARISM_WINDOW_NAME, cv::WINDOW_NORMAL);
					}

				}
			}
			//cvui::endRow();

			//cvui::beginRow(-1, -1, 20);
			if (cvui::button("Exit Program"))
			{
				break;
			}
			//cvui::endRow();

			cvui::endColumn();

			// 2nd window
			if (showImageGenerated)
			{
				if (cv::getWindowProperty(COMPARISM_WINDOW_NAME, cv::WND_PROP_VISIBLE) >= 0.5)
				{
					cvui::context(COMPARISM_WINDOW_NAME);
					auto dim = cv::getWindowImageRect(COMPARISM_WINDOW_NAME);

					cvui::update(COMPARISM_WINDOW_NAME);
					cv::resize(cmpImg, cmpImgResize, cv::Size(dim.width, dim.height));
					cvui::imshow(COMPARISM_WINDOW_NAME, cmpImgResize);
				}
				else
					showImageGenerated = false;
			}

			cvui::update();
			cv::imshow(WINDOW_NAME, window);

			if (cv::waitKey(20) == 27)
				break;
		}

		return 0;
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << "..." << std::endl;
		return -1;
	}
}

int SeamCarveComparism(cv::Mat& finalImg)
{
	cv::Mat originalImg = cv::imread("Images/image.jpg");
	if (originalImg.empty())
	{
		std::cout << "ERROR: Could not load image..." << std::endl;
		return -1;
	}

	std::cout << "Origial size: " << originalImg.cols << "x" << originalImg.rows << std::endl;

	int seamsToRemove = 200;
	std::cout << "RUNNING Dynamic Programming..." << std::endl;
	SeamCarver carverDP(originalImg.clone());
	auto startDP = std::chrono::high_resolution_clock::now();

	for (int i = 0; i < seamsToRemove; i++)
	{
		carverDP.removeVerticalSeam(false);
		//carverDP.removeHorizontalSeam(false);
	}

	auto endDP = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> durationDP = endDP - startDP;
	std::cout << "Compressed DP Time: " << durationDP.count() << " seconds..." << std::endl;

	cv::imwrite("Images/compressed.jpg", carverDP.getImage());

	std::cout << "RUNNING Greedy Algorithm..." << std::endl;
	SeamCarver carverGreedy(originalImg.clone());
	auto startGreedy = std::chrono::high_resolution_clock::now();

	for (int i = 0; i < seamsToRemove; i++)
	{
		carverGreedy.removeVerticalSeam(true);
		//carverGreedy.removeHorizontalSeam(true);
	}

	auto endGreedy = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> durationGreedy = endGreedy - startGreedy;
	std::cout << "Compressed Greedy Time: " << durationGreedy.count() << " seconds..." << std::endl;

	cv::imwrite("Images/compressedGreedy.jpg", carverGreedy.getImage());

	cv::Mat dpImg = carverDP.getImage();
	cv::Mat greedyImg = carverGreedy.getImage();

	if (dpImg.rows != originalImg.rows)
	{
		int bottomPadding = originalImg.rows - dpImg.rows;
		cv::copyMakeBorder(dpImg, dpImg, 0, bottomPadding, 0, 0, cv::BORDER_CONSTANT, cv::Scalar(0, 0, 0));
		cv::copyMakeBorder(greedyImg, greedyImg, 0, bottomPadding, 0, 0, cv::BORDER_CONSTANT, cv::Scalar(0, 0, 0));
	}

	cv::putText(originalImg, "Original", cv::Point(20, 50), cv::FONT_HERSHEY_SIMPLEX, 1.5, cv::Scalar(0, 0, 255), 3);
	cv::putText(dpImg, "DP Carved", cv::Point(20, 50), cv::FONT_HERSHEY_SIMPLEX, 1.5, cv::Scalar(0, 0, 255), 3);
	cv::putText(greedyImg, "Greedy Carved", cv::Point(20, 50), cv::FONT_HERSHEY_SIMPLEX, 1.5, cv::Scalar(0, 0, 255), 3);

	int thickness = 20;
	cv::Scalar blackColor(0, 0, 0);

	cv::Mat separator(originalImg.rows, thickness, originalImg.type(), blackColor);

	//cv::Mat combined;
	std::vector<cv::Mat> imagesToCombine = { originalImg, separator, dpImg, separator, greedyImg };
	cv::hconcat(imagesToCombine, finalImg);

	//cv::namedWindow("Comparison: Original VS DP VS Greedy", cv::WINDOW_NORMAL);
	//cv::imshow("Comparison: Original VS DP VS Greedy", combined);

	//cv::waitKey(20);
	return 1;
}
