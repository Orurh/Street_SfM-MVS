// Pose.cc
#include "Pose.h"
namespace sr {
PoseResult EstimateRelativePose(const Keypoints& kq, const Keypoints& kt,
                                const Matches& m, const cv::Mat& K) {
  std::vector<cv::Point2f> q, t;
  q.reserve(m.size()); t.reserve(m.size());
  for (auto& d : m) { q.push_back(kq[d.queryIdx].pt); t.push_back(kt[d.trainIdx].pt); }
  cv::Mat mask;
  cv::Mat E = cv::findEssentialMat(q, t, K, cv::RANSAC, 0.999, 1.0, mask);
  cv::Mat R, tvec;
  int inl = cv::recoverPose(E, q, t, K, R, tvec, mask);
  PoseResult res{R, tvec, {}};
  res.inliersMask.assign(mask.begin<uchar>(), mask.end<uchar>());
  (void)inl; return res;
}
}