// Intrinsics.h
#pragma once
#include "Common.h"
namespace sr {
struct Intrinsics {
  cv::Mat K;        // 3x3, CV_64F
  cv::Mat dist;     // 1xN, CV_64F
};
Intrinsics LoadIntrinsicsYAML(const std::string& yaml_path);
}