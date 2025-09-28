// Triangulation.h
#pragma once
#include "Common.h"
namespace sr {
std::vector<cv::Point3d> Triangulate(const Keypoints& kq, const Keypoints& kt,
                                     const Matches& inliers,
                                     const cv::Mat& K,
                                     const cv::Mat& R, const cv::Mat& t);
}
