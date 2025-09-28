cmake_minimum_required(VERSION 3.20)
project(street_recon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ----- Options
option(USE_CUDA "Use OpenCV CUDA (if available)" ON)
option(WITH_CERES "Enable Ceres (for BA; will be added later)" OFF)

# ----- OpenCV
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs features2d calib3d)
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV libs: ${OpenCV_LIBS}")

# Проверим наличие заголовка cudafeatures2d.hpp (если хотим CUDA)
include(CheckIncludeFileCXX)
if (USE_CUDA)
  check_include_file_cxx("opencv2/cudafeatures2d.hpp" HAVE_OCV_CUDAFEATURES2D)
  if (HAVE_OCV_CUDAFEATURES2D)
    message(STATUS "OpenCV CUDA features detected: opencv2/cudafeatures2d.hpp present")
  else()
    message(STATUS "OpenCV built without CUDA features — falling back to CPU (SIFT)")
  endif()
endif()

# (Опционально) Ceres — подключим позже, при добавлении BA-модуля
if (WITH_CERES)
  find_package(Ceres QUIET)
  if (Ceres_FOUND)
    message(STATUS "Ceres found: ${Ceres_VERSION}")
  else()
    message(WARNING "Ceres requested (WITH_CERES=ON) but not found. BA will be disabled.")
  endif()
endif()

# ----- Library
add_library(street_core
    src/Common.h
    src/ImageIO.h  src/ImageIO.cc
    src/Intrinsics.h  src/Intrinsics.cc
    src/Features.h  src/Features.cc
    src/Matching.h  src/Matching.cc
    src/Pose.h  src/Pose.cc
    src/Triangulation.h  src/Triangulation.cc
    src/PLY.h  src/PLY.cc
)

target_include_directories(street_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(street_core PUBLIC ${OpenCV_LIBS})

# Если CUDA действительно доступен (и запросили USE_CUDA) — включаем дефайн и пробуем долинковать модули
if (USE_CUDA AND HAVE_OCV_CUDAFEATURES2D)
  target_compile_definitions(street_core PUBLIC STREET_USE_CUDA=1)

  # Попробуем явно долинковать cuda-модули, если они существуют в системе.
  # На некоторых сборках OpenCV они уже внутри ${OpenCV_LIBS}, но подстрахуемся.
  find_library(OPENCV_CUDAFEATURES2D_LIB NAMES opencv_cudafeatures2d)
  find_library(OPENCV_CUDAARITHM_LIB     NAMES opencv_cudaarithm)
  find_library(OPENCV_CUDAIMGPROC_LIB    NAMES opencv_cudaimgproc)

  if (OPENCV_CUDAFEATURES2D_LIB)
    target_link_libraries(street_core PUBLIC ${OPENCV_CUDAFEATURES2D_LIB})
  endif()
  if (OPENCV_CUDAARITHM_LIB)
    target_link_libraries(street_core PUBLIC ${OPENCV_CUDAARITHM_LIB})
  endif()
  if (OPENCV_CUDAIMGPROC_LIB)
    target_link_libraries(street_core PUBLIC ${OPENCV_CUDAIMGPROC_LIB})
  endif()
else()
  # CPU fallback (ничего не делаем, дефайн не ставим)
endif()

# Если когда-то добавим BA.cpp — тут подключим Ceres при наличии
if (WITH_CERES AND Ceres_FOUND)
  target_link_libraries(street_core PUBLIC Ceres::ceres)
  target_compile_definitions(street_core PUBLIC STREET_WITH_CERES=1)
endif()

# ----- Apps
add_executable(two_view apps/two_view.cc)
target_link_libraries(two_view PRIVATE street_core)
