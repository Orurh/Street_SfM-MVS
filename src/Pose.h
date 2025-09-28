// Pose.h
#pragma once
#include "Common.h"
namespace sr {
struct PoseResult {
  cv::Mat R; // 3x3, CV_64F
  cv::Mat t; // 3x1, CV_64F
  std::vector<char> inliersMask;
};
PoseResult EstimateRelativePose(const Keypoints& kq, const Keypoints& kt,
                                const Matches& m, const cv::Mat& K);
}