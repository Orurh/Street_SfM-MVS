// PLY.h
#pragma once
#include "Common.h"
#include <vector>
namespace sr {
void SavePLY(const std::string& path, const std::vector<cv::Point3d>& pts);
}