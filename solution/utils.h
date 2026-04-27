#pragma once

#include <vector>
#include <cmath>
#include <stdexcept>

template <typename X> double compute_mean (const std::vector<X>& data)
{
  if (data.empty())
    throw std::runtime_error ("cannot compute mean: vector is empty");

  double sum = 0.0;
  for (double v : data)
    sum += v;

  return sum / data.size();
}

template <typename X> double compute_variance (const std::vector<X>& data)
{
    if (data.empty())
      throw std::runtime_error ("cannot compute variance: vector is empty");

    const double m = compute_mean (data);
    double acc = 0.0;
    for (double v : data) {
      const double d = v - m;
      acc += d * d;
    }

    return acc / static_cast<double>(data.size());
}
