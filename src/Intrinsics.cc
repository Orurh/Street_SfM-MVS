// Intrinsics.cc
#include "Intrinsics.h"
#include <opencv2/core.hpp>
#include <opencv2/core/persistence.hpp>
#include <stdexcept>
namespace sr {
Intrinsics LoadIntrinsicsYAML(const std::string& p) {
  cv::FileStorage fs(p, cv::FileStorage::READ);
  if (!fs.isOpened()) throw std::runtime_error("Open intrinsics YAML failed: " + p);
  Intrinsics I;
  fs["K"] >> I.K;
  fs["dist"] >> I.dist;
  if (I.K.empty()) throw std::runtime_error("K missing in " + p);
  if (I.dist.empty()) I.dist = cv::Mat::zeros(1,5,CV_64F);
  I.K.convertTo(I.K, CV_64F);
  I.dist.convertTo(I.dist, CV_64F);
  return I;
}
}