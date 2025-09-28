// ImageIO.cc
#include "ImageIO.h"
#include <stdexcept>
namespace sr {
cv::Mat LoadGray(const std::string& path) {
  cv::Mat bgr = cv::imread(path, cv::IMREAD_COLOR);
  if (bgr.empty()) throw std::runtime_error("Failed to read image: " + path);
  cv::Mat g; cv::cvtColor(bgr, g, cv::COLOR_BGR2GRAY);
  return g;
}
}
