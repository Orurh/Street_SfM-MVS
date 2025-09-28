// Triangulation.cc
#include "Triangulation.h"
namespace sr {
std::vector<cv::Point3d> Triangulate(const Keypoints& kq, const Keypoints& kt,
                                     const Matches& inl, const cv::Mat& K,
                                     const cv::Mat& R, const cv::Mat& t) {
  cv::Mat P0 = K * cv::Mat::eye(3,4,CV_64F);
  cv::Mat P1(3,4,CV_64F); R.copyTo(P1(cv::Rect(0,0,3,3))); t.copyTo(P1(cv::Rect(3,0,1,3)));
  P1 = K * P1;

  std::vector<cv::Point2f> q, tt;
  q.reserve(inl.size()); tt.reserve(inl.size());
  for (auto& d : inl) { q.push_back(kq[d.queryIdx].pt); tt.push_back(kt[d.trainIdx].pt); }

  cv::Mat pts4d; cv::triangulatePoints(P0, P1, q, tt, pts4d);
  std::vector<cv::Point3d> xyz; xyz.reserve(pts4d.cols);
  for (int i=0;i<pts4d.cols;++i) {
    cv::Vec4d X = pts4d.col(i);
    if (std::abs(X[3]) < 1e-9) continue;
    xyz.emplace_back(X[0]/X[3], X[1]/X[3], X[2]/X[3]);
  }
  return xyz;
}
}