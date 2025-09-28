// Features.cc
#include "Features.h"
#include <opencv2/features2d.hpp>
#ifdef STREET_USE_CUDA
#  include <opencv2/cudafeatures2d.hpp>
#  include <opencv2/cudaarithm.hpp>
#endif
#include <memory>

namespace sr {
namespace {
class SiftCPU final : public FeatureExtractor {
  cv::Ptr<cv::SIFT> sift_ = cv::SIFT::create(4000);
public:
  FeaturesPack Compute(const cv::Mat& g) override {
    FeaturesPack p; sift_->detectAndCompute(g, cv::noArray(), p.kpts, p.desc);
    return p;
  }
};

#ifdef STREET_USE_CUDA
class OrbCUDA final : public FeatureExtractor {
  cv::Ptr<cv::cuda::ORB> orb_ = cv::cuda::ORB::create(4000);
public:
  FeaturesPack Compute(const cv::Mat& g) override {
    cv::cuda::GpuMat gg(g), gkp, gdesc;
    std::vector<cv::KeyPoint> k; orb_->detectAndComputeAsync(gg, cv::noArray(), k, gdesc);
    FeaturesPack p; p.kpts = std::move(k); gdesc.download(p.desc); return p;
  }
};
#endif
} // namespace

std::unique_ptr<FeatureExtractor> FeatureExtractor::Create() {
#ifdef STREET_USE_CUDA
  try { return std::make_unique<OrbCUDA>(); } catch (...) { /*fallback*/ }
#endif
  return std::make_unique<SiftCPU>();
}
}