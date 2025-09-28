
// Matching.cc
#include "Matching.h"
#include <opencv2/features2d.hpp>
namespace sr {
static inline auto NormByType(const cv::Mat& d) -> int {
  return d.type() == CV_8U ? cv::NORM_HAMMING : cv::NORM_L2;
}
auto MatchDescriptors(const Descriptors& qd, const Descriptors& td, bool cross_check, float ratio)
    -> Matches {
  float r = std::min(ratio, 0.70F);  // строже для точности
  cv::BFMatcher bf(NormByType(qd), cross_check);
  std::vector<std::vector<cv::DMatch>> knn;
  bf.knnMatch(qd, td, knn, 2);
  Matches good;
  good.reserve(knn.size());
  for (auto& v : knn) {
    if (v.size() < 2) {
      continue;
    }
    if (v[0].distance < r * v[1].distance) {
      good.push_back(v[0]);
    }
  }
  return good;
}

}  // namespace sr