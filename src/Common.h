#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

namespace sr {

using Keypoints = std::vector<cv::KeyPoint>;  // набор обнаруженных ключевых точек на изображении
using Descriptors = cv::Mat;                  // матрица дескрипторов: CV_32F (SIFT) или CV_8U (ORB)

struct Match {        // минимальная своя запись соответствия (опционально)
  int q_ = 0;         // индекс keypoint в «query» (левом/первом) изображении
  int t_ = 0;         // индекс keypoint в «train» (правом/втором) изображении
  float dist_ = 0.F;  // метрика сходства (меньше — лучше)
};  // упрощённо

using Matches =
    std::vector<cv::DMatch>;  // список совпадений OpenCV-формата (рекомендуется к использованию)

}  // namespace sr
