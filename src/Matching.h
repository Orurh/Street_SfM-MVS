// Matching.h
#pragma once
#include "Common.h"

namespace sr {

    /**
 * @brief Сопоставляет дескрипторы двух изображений (query vs train) и возвращает отфильтрованные совпадения.
 *
 * Точность — приоритет: по умолчанию включён строгий ratio-test (0.70) и cross-check.
 * Норма расстояния выбирается автоматически по типу дескрипторов:
 *  - CV_32F → L2 (SIFT и др.)
 *  - CV_8U  → Hamming (ORB и др.)
 *
 * @param q            Матрица дескрипторов "query" (Nq x D, CV_32F или CV_8U). Каждая строка — дескриптор точки.
 * @param t            Матрица дескрипторов "train" (Nt x D, тот же тип и размерность, что и у q).
 * @param cross_check  Если true, оставляет лишь взаимно-лучшие соответствия (симметричная проверка). По умолчанию: true.
 * @param ratio        Порог Lowe ratio для KNN-сопоставления (строгость фильтрации вторых ближайших). По умолчанию: 0.70.
 *
 * @return Matches     Вектор cv::DMatch с индексами строк q/t и значением distance.
 *
 * @note Требования:
 *  - q.type() == t.type(), q.cols == t.cols
 *  - Для максимальной точности перед матчингом приведите точки к undistort/нормализованным координатам (геометрия downstream).
 *  - Если нужно больше полноты (recall), можно ослабить фильтр: cross_check=false или ratio≈0.75–0.8,
 *    но это увеличит число ложных совпадений (компенсируется RANSAC на этапе позы).
 * @note Альтернативы:
 *  - FLANN (cv::FlannBasedMatcher) — быстрее на больших наборах, но менее точен.
 *  - GMS (cv::xfeatures2d::matchGMS) — фильтр по сетке, может помочь с ложными совпадениями.
 */
auto MatchDescriptors(const Descriptors& q, const Descriptors& t, bool cross_check = true,
                      float ratio = 0.70F) -> Matches;
}
