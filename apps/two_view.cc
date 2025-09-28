// apps/two_view.cc
#include <iostream>
#include "../src/Features.h"
#include "../src/ImageIO.h"
#include "../src/Intrinsics.h"
#include "../src/Matching.h"
#include "../src/PLY.h"
#include "../src/Pose.h"
#include "../src/Triangulation.h"

auto main(int argc, char** argv) -> int {
  if (argc < 5) {
    std::cerr << "Usage: two_view intrinsics.yaml img1.jpg img2.jpg out.ply\n";
    return 1;
  }
  const std::string kYaml = argv[1];
  const std::string kImg1 = argv[2];
  const std::string kImg2 = argv[3];
  const std::string kOut = argv[4];

  auto kd = sr::LoadIntrinsicsYAML(kYaml);
  auto i1 = sr::LoadGray(kImg1);
  auto i2 = sr::LoadGray(kImg2);

  auto fe = sr::FeatureExtractor::Create();
  auto f1 = fe->Compute(i1);
  auto f2 = fe->Compute(i2);

  auto m = sr::MatchDescriptors(f1.desc, f2.desc, true, 0.75F);
  std::cout << "Raw matches: " << m.size() << "\n";

  auto pose = sr::EstimateRelativePose(f1.kpts, f2.kpts, m, kd.K);

  // берём только инлаеры
  sr::Matches inl;
  inl.reserve(m.size());
  for (size_t i = 0; i < m.size(); ++i) {
    if (pose.inliersMask[i] != 0) {
      inl.push_back(m[i]);
    }
  }
  std::cout << "Inliers: " << inl.size() << "\n";

  auto pts = sr::Triangulate(f1.kpts, f2.kpts, inl, kd.K, pose.R, pose.t);
  std::cout << "Triangulated: " << pts.size() << "\n";

  sr::SavePLY(kOut, pts);
  std::cout << "Saved: " << kOut << "\n";
  return 0;
}
