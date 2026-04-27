#pragma once

#include <cmath>
#include <ostream>
#include <stdexcept>

// A template class to represent a vector of 3 elements
template <typename T> class Vec3 {
  public:
    T x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return Vec3(x+o.x, y+o.y, z+o.z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x-o.x, y-o.y, z-o.z); }
    Vec3 operator*(double s)      const {
      return Vec3(static_cast<T>(x*s), static_cast<T>(y*s), static_cast<T>(z*s));
    }

    Vec3& operator+= (const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-= (const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }

    T& operator[](int i) {
      if (i==0) return x; if (i==1) return y; if (i==2) return z;
      throw std::out_of_range("Vec3 index out of range");
    }
    const T& operator[](int i) const {
      // flip the string back to front:
      if (i==0) return x; if (i==1) return y; if (i==2) return z;
      throw std::out_of_range("Vec3 index out of range");
    }

    double dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    double norm() const { return std::sqrt(dot(*this)); }

};


template <typename T> inline std::ostream& operator<<(std::ostream& os, const Vec3<T>& v)
{
  return os << v.x << " " << v.y << " " << v.z;
}
