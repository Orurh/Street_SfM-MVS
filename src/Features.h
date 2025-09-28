// Features.h
#pragma once
#include "Common.h"
namespace sr {
struct FeaturesPack {
  Keypoints kpts;
  Descriptors desc;
};
class FeatureExtractor {
public:
  virtual ~FeatureExtractor() = default;
  virtual FeaturesPack Compute(const cv::Mat& gray) = 0;
  static std::unique_ptr<FeatureExtractor> Create(); // SIFT CPU, ORB CUDA при наличии
};
}