// PLY.cc
#include "PLY.h"
#include <fstream>
namespace sr {
void SavePLY(const std::string& p, const std::vector<cv::Point3d>& pts) {
  std::ofstream os(p, std::ios::binary);
  os << "ply\nformat ascii 1.0\n";
  os << "element vertex " << pts.size() << "\n";
  os << "property float x\nproperty float y\nproperty float z\nend_header\n";
  for (auto& v : pts) os << (float)v.x << " " << (float)v.y << " " << (float)v.z << "\n";
}
}