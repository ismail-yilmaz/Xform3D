// SPDX-License-Identifier: BSD 3-Clause "New" or "Revised" License
// Copyright (c) 2025-26, İsmail Yılmaz

#ifndef _XForm3D_Xform3D_h_
#define _XForm3D_Xform3D_h_

#include <Core/Core.h>
#include <type_traits>

namespace Upp {

template<typename T> struct Point3_;
template<typename T> struct Point4_;
template<typename T> struct Box3_;
template<typename T> struct Ray3_;
template<typename T> struct Matrix4_;
template<typename T> struct Matrix4GL_;

template<typename T>
struct Point3_ : Moveable<Point3_<T>> {
    T         x, y, z;

    static_assert(std::is_floating_point<T>::value, "Upp::Point3_<T>: T must be a floating point type");

    Point3_() : x(0), y(0), z(0)                                       {}
    Point3_(T x, T y, T z) : x(x), y(y), z(z)                          {}
    Point3_(Point_<T> p, T z) : x(p.x), y(p.y), z(z)                   {}
    Point3_(Point_<T> p) : Point3_(p, 0)                               {}
    Point3_(const Nuller&)                                             { x = y = z = Null; }

    void           Clear()                                             { x = y = z = 0; }
    bool           IsZero() const                                      { return x == 0 && y == 0 && z == 0; }

    void           SetNull()                                           { x = y = z = Null; }
    bool           IsNullInstance() const                              { return UPP::IsNull(x); }

    Pointf         ToPointf() const                                    { return Pointf(x, y); }
    Pointf         ToPointfAffine() const                              { return !IsNullInstance() && z ? Pointf(x / z, y / z) : Null; }

    void           Offset(T dx, T dy, T dz)                            { x += dx; y += dy; z += dz; }
    Point3_        Offseted(T dx, T dy, T dz)  const                   { return Point3_(x + dx, y + dy, z + dz); }

    T              Squared() const                                     { return x * x + y * y + z * z; }

    T              Length() const                                      { return sqrt(x * x + y * y + z * z); }

    bool           IsUnit() const                                      { return abs(Squared() - T(1)) <= T(4) * std::numeric_limits<T>::epsilon(); }

    Point3_&       Normalize();
    Point3_        Normalized() const;

    Point3_        FarthestAxis() const;
    int            FarthestAxisIndex() const;

    T              XYDirection() const                                 { return atan2(y, x); }
    T              YZDirection() const                                 { return atan2(z, y); }
    T              ZXDirection() const                                 { return atan2(x, z); }

    T              Distance(const Point3_& p) const                                                 { return Point3_(*this - p).Length(); }
    T              DistanceToLine(const Point3_& p, const Point3_& direction) const;
    T              DistanceToPlane(const Point3_& p, const Point3_& normal) const;
    T              DistanceToPlane(const Point3_& a, const Point3_& b, const Point3_& c) const      { return DistanceToPlane(a, (b - a) % (c - a)); }

    Point3_&       operator=(const Point_<T>& p)                       { x = p.x; y = p.y; z = 0;  return *this;  }
    Point3_&       operator=(const Point4_<T>& p)                      { x = p.x; y = p.y; z = p.z; return *this; }
    Point3_&       operator=(const Nuller&)                            { SetNull(); return *this; }
    
    Point3_&       operator+=(const Point3_& p)                        { x += p.x;  y += p.y;  z += p.z; return *this; }
    Point3_&       operator+=(T t)                                     { x += t;    y += t;    z += t;   return *this; }
    Point3_&       operator-=(const Point3_& p)                        { x -= p.x;  y -= p.y;  z -= p.z; return *this; }
    Point3_&       operator-=(T t)                                     { x -= t;    y -= t;    z -= t;   return *this; }
    Point3_&       operator*=(const Point3_& p)                        { x *= p.x;  y *= p.y;  z *= p.z; return *this; }
    Point3_&       operator*=(T t)                                     { x *= t;    y *= t;    z *= t;   return *this; }
    Point3_&       operator/=(const Point3_& p)                        { x /= p.x;  y /= p.y;  z /= p.z; return *this; }
    Point3_&       operator/=(T t)                                     { x /= t;    y /= t;    z /= t;   return *this; }

    Point3_&       operator++()                                        { ++x; ++y; ++z; return *this; }
    Point3_&       operator--()                                        { --x; --y; --z; return *this; }

    friend Point3_ operator+(const Point3_& p)                         { return p; }
    friend Point3_ operator-(const Point3_& p)                         { return Point3_(-p.x, -p.y, -p.z); }

    friend Point3_ operator+(const Point3_& a, const Point3_& b)       { return Point3_(a.x + b.x, a.y + b.y, a.z + b.z); }
    friend Point3_ operator+(const Point3_& a, T t)                    { return Point3_(a.x + t, a.y + t, a.z + t); }
    friend Point3_ operator-(const Point3_& a, const Point3_& b)       { return Point3_(a.x - b.x, a.y - b.y, a.z - b.z); }
    friend Point3_ operator-(const Point3_& a, T t)                    { return Point3_(a.x - t, a.y - t, a.z - t); }
    friend Point3_ operator*(const Point3_& a, const Point3_& b)       { return Point3_(a.x * b.x, a.y * b.y, a.z * b.z); }
    friend Point3_ operator*(const Point3_& a, T t)                    { return Point3_(a.x * t, a.y * t, a.z * t); }
    friend Point3_ operator/(const Point3_& a, const Point3_& b)       { return Point3_(a.x / b.x, a.y / b.y, a.z / b.z); }
    friend Point3_ operator/(const Point3_& a, T t)                    { return Point3_(a.x / t, a.y / t, a.z / t); }

    friend T       operator^(const Point3_& a, const Point3_& b)       { return a.x * b.x + a.y * b.y + a.z * b.z; }
    friend Point3_ operator%(const Point3_& a, const Point3_& b)       { return Point3_(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }

    friend bool    operator==(const Point3_& a, const Point3_& b)      { return a.x == b.x && a.y == b.y && a.z == b.z; }
    friend bool    operator!=(const Point3_& a, const Point3_& b)      { return !(a == b); }

    friend Point3_ min(const Point3_& a, const Point3_& b)             { return Point3_(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z));}
    friend Point3_ max(const Point3_& a, const Point3_& b)             { return Point3_(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z));}

    friend Point3_ Nvl(const Point3_& a, const Point3_& b)             { return IsNull(a) ? b : a; }

    T              Min() const                                         { return min(min(x, y), z); }
    T              Max() const                                         { return max(max(x, y), z); }

    T              AbsMin() const                                      { return min(min(abs(x), abs(y)), abs(z)); }
    T              AbsMax() const                                      { return max(max(abs(x), abs(y)), abs(z)); }

    Point_<T>      XY() const                                          { return Point_<T>(x, y); }
    Point_<T>      YX() const                                          { return Point_<T>(y, x); }

    Point_<T>      YZ() const                                          { return Point_<T>(y, z); }
    Point_<T>      ZY() const                                          { return Point_<T>(z, y); }

    Point_<T>      ZX() const                                          { return Point_<T>(z, x); }
    Point_<T>      XZ() const                                          { return Point_<T>(x, z); }

    hash_t         GetHashValue() const                                { return CombineHash(x, y, z); }

    String         ToString() const                                    { return Format("[x: %f, y: %f, z: %f]", x, y, z); }

    operator       Value() const                                       { return FitsSvoValue<Point3_>() ? SvoToValue(*this) : RichToValue(*this); }
    Point3_(const  Value& src)                                         { *this = src.Get<Point3_>(); }

    operator       Ref()                                               { return AsRef(*this); }

    void           Serialize(Stream& s)                                { s % x % y % z; }
    void           Jsonize(JsonIO& jio)                                { jio("x", x)("y", y)("z", z); }
    void           Xmlize(XmlIO& xio)                                  { xio.Attr("x", x).Attr("y", y).Attr("z", z); }

    int            Compare(const Point3_&) const                       { NEVER(); return 0; }
    int            PolyCompare(const Value&) const                     { NEVER(); return 0; }
};

template<typename T>
Point3_<T>& Point3_<T>::Normalize()
{
    if(IsNullInstance())
        return *this;
    T m = AbsMax();
    if(m > T(0) && IsFin(m)) {
        T sx = x / m, sy = y / m, sz = z / m;
        T l = sqrt(sx * sx + sy * sy + sz * sz);
        if(l > T(0) && IsFin(l)) {
            x = sx / l;
            y = sy / l;
            z = sz / l;
        }
    }
    return *this;
}

template<typename T>
Point3_<T> Point3_<T>::Normalized() const
{
    if(IsNullInstance())
        return Null;
    T m = AbsMax();
    if(m == T(0) || !IsFin(m))
        return Null;
    T sx = x / m, sy = y / m, sz = z / m;
    T l = sqrt(sx * sx + sy * sy + sz * sz);
    return (l > T(0) && IsFin(l)) ? Point3_(sx / l, sy / l, sz / l) : Null;
}

template<typename T>
Point3_<T> Point3_<T>::FarthestAxis() const
{
    if(IsZero() || IsNullInstance())
        return Point3_(1, 0, 0);
    T tx = abs(x), ty = abs(y), tz = abs(z);
    return tx > ty && tx > tz ? Point3_(1, 0, 0)
        :  ty > tx && ty > tz ? Point3_(0, 1, 0)
        :  tz > tx && tz > ty ? Point3_(0, 0, 1)
        // Handle ties by prioritizing axes in order: x, y, z
        : tx >= ty && tx >= tz ? Point3_(1, 0, 0)
        : ty >= tz ? Point3_(0, 1, 0)
        : Point3_(0, 0, 1);
}

template<typename T>
int Point3_<T>::FarthestAxisIndex() const
{
    if(IsZero() || IsNullInstance())
        return 0;

    // Below will likely be branchless in modern devices.

    T tx = abs(x), ty = abs(y), tz = abs(z);

    int x_ge_y = static_cast<int>(tx >= ty);
    int x_ge_z = static_cast<int>(tx >= tz);
    int y_ge_z = static_cast<int>(ty >= tz);

    // Handle ties by prioritizing axes in order: x, y, z
    int is_x = x_ge_y & x_ge_z;
    int is_y = (1 - is_x) & y_ge_z;
    int is_z = 1 - is_x - is_y;

    return is_y * 1 + is_z * 2;
}

template<typename T>
Point3_<T> Intersect(const Point3_<T>& p, const Point3_<T>& n, const Point3_<T>& start, const Point3_<T>& end)
{
    if(p.IsNullInstance() || n.IsNullInstance() || start.IsNullInstance() || end.IsNullInstance() || start == end)
        return Null;
    Point3_<T> plane_n = n.IsUnit() ? n : n.Normalized();
    if(plane_n.IsNullInstance())
        return Null;
    T plane_d = -(plane_n ^ p);
    T ad = (start ^ plane_n) + plane_d;
    T bd = (end ^ plane_n) + plane_d;
    T d  = ad - bd;
    T scale = (end - start).Length();
    if(abs(d) <= std::numeric_limits<T>::epsilon() * scale) // Line is parallel to plane
        return Null;
    return start + (end - start) * (ad / d);
}

template<typename T>
T Point3_<T>::DistanceToLine(const Point3_<T>& p, const Point3_<T>& direction) const
{
    if(IsNullInstance() || p.IsNullInstance() || direction.IsNullInstance())
        return Null;
    Point3_<T> dir = direction.IsUnit() ? direction : direction.Normalized();
    if(dir.IsNullInstance())
        return Null;
    Point3_<T> v = *this - p;
    T projection = v ^ dir;
    Point3_<T> closestPoint = p + dir * projection;
    return Distance(closestPoint);
}

template<typename T>
T Point3_<T>::DistanceToPlane(const Point3_& p, const Point3_& normal) const
{
    if(IsNullInstance() || p.IsNullInstance() || normal.IsNullInstance())
        return Null;
    Point3_<T> n = normal.IsUnit() ? normal : normal.Normalized();
    if(n.IsNullInstance())
        return Null;
    Point3_<T> v = *this - p;
    return v ^ n;
}

template<typename T> inline    Point3_<T> PolarXY(T angle)                                                           { return { cos(angle), sin(angle), 0 }; }
template<typename T> inline    Point3_<T> PolarYZ(T angle)                                                           { return { 0, cos(angle), sin(angle) }; }
template<typename T> inline    Point3_<T> PolarXZ(T angle)                                                           { return { sin(angle), 0, cos(angle) }; }
template<typename T> constexpr Point3_<T> Mid(const Point3_<T>& a, const Point3_<T>& b)                              { return (a + b) * T(0.5); }
template<typename T> constexpr Point3_<T> Mid(const Point3_<T>& a, const Point3_<T>& b, T w)                         { return a + (b - a) * w; }
template<typename T> inline    Point3_<T> Length(const Point3_<T>& p, T l)                                           { Point3_<T> n = p.Normalized(); return n.IsNullInstance() ? Point3_<T>(Null) : n * l; }
template<typename T> inline    Point3_<T> UnitVector(const Point3_<T>& p)                                            { return p.Normalized(); }
template<typename T> constexpr T          DotProduct(const Point3_<T>& a, const Point3_<T>& b)                       { return a ^ b; }
template<typename T> constexpr Point3_<T> CrossProduct(const Point3_<T>& a, const Point3_<T>& b)                     { return a % b; }
template<typename T> constexpr T          Determinant(const Point3_<T>& a, const Point3_<T>& b, const Point3_<T>& c) { return (a % b) ^ c; }
template<typename T> inline    Point3_<T> Normal(const Point3_<T>& a, const Point3_<T>& b)                           { return (a % b).Normalized(); }
template<typename T> inline    Point3_<T> Normal(const Point3_<T>& a, const Point3_<T>& b, const Point3_<T>& c)      { return ((b - a) % (c - a)).Normalized(); }
template<typename T> inline    Point3_<T> Orthogonal(const Point3_<T>& p, const Point3_<T>& against)                 { if(p.IsNullInstance() || against.IsNullInstance()) return Null; T sq = against.Squared(); return (sq > T(0) && IsFin(sq)) ? p - against * ((p ^ against) / sq) : Point3_<T>(Null); }
template<typename T> inline    Point3_<T> Orthonormal(const Point3_<T>& p, const Point3_<T>& against)                { return UnitVector(Orthogonal(p, against)); }

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Point3_<T>& p1, const Point3_<T>& p2, T epsilon = std::numeric_limits<T>::epsilon())
{
    static_assert(std::is_floating_point<T>::value, "IsEpsqual: T must be a floating-point type");

    const auto Epsqual = [epsilon](T a, T b) {
        return abs(a - b) <= epsilon * max(T(1), max(abs(a), abs(b)));
    };

    return Epsqual(p1.x, p2.x) && Epsqual(p1.y, p2.y) && Epsqual(p1.z, p2.z);
}

using Point3D  = Point3_<float>;

template<typename T>
struct Point4_ : Moveable<Point4_<T>> {
    T         x, y, z, w;

    static_assert(std::is_floating_point<T>::value, "Upp::Point4_<T>: T must be a floating point type");

    Point4_() : x(0), y(0), z(0), w(0) {}
    Point4_(T x, T y, T z, T w) : x(x), y(y), z(z), w(w)           {}
    Point4_(Point_<T> p, T z, T w) : x(p.x), y(p.y), z(z), w(w)    {}
    Point4_(Point_<T> p) : Point4_(p, 0, 0)                        {}
    Point4_(Point3_<T> p, T w) : x(p.x), y(p.y), z(p.z), w(w)      {}
    Point4_(Point3_<T> p): Point4_(p, 0)                           {}
    Point4_(const Nuller&)                                         { x = y = z = w = Null; }

    void           Clear()                                         { x = y = z = w = 0; }
    bool           IsZero() const                                  { return x == 0 && y == 0 && z == 0 && w == 0; }

    void           SetNull()                                       { x = y = z = w = Null; }
    bool           IsNullInstance() const                          { return UPP::IsNull(x); }

    Pointf         ToPointf() const                                { return Pointf(x, y); }
    Pointf         ToPointfAffine() const                          { return !IsNullInstance() && z ? Pointf(x / z, y / z) : Null; }
    Point3_<T>     ToPoint3D() const                               { return Point3_<T>(x, y, z); }
    Point3_<T>     ToPoint3DAffine() const                         { return !IsNullInstance() && w ? Point3_<T>(x / w, y / w, z / w) : Null; }

    void           Offset(T dx, T dy, T dz, T dw)                  { x += dx; y += dy; z += dz; w += dw; }
    Point4_        Offseted(T dx, T dy, T dz, T dw)  const         { return Point4_(x + dx, y + dy, z + dz, w + dw); }

    T              Squared() const                                 { return x * x + y * y + z * z + w * w; }

    T              Length() const                                  { return sqrt(x * x + y * y + z * z + w * w); }

    bool           IsUnit() const                                  { return abs(Squared() - T(1)) <= T(4) * std::numeric_limits<T>::epsilon(); }

    Point4_&       Normalize();
    Point4_        Normalized() const;

    Point4_        FarthestAxis() const;
    int            FarthestAxisIndex() const;

    T              XYDirection() const                             { return atan2(y, x); }
    T              YZDirection() const                             { return atan2(z, y); }
    T              ZWDirection() const                             { return atan2(w, z); }
    T              WXDirection() const                             { return atan2(x, w); }

    Point4_&       operator=(const Point_<T>& p)                   { x = p.x; y = p.y; z = 0; w = 0;  return *this;  }
    Point4_&       operator=(const Point3_<T>& p)                  { x = p.x; y = p.y; z = p.z; w = 0; return *this; }
    Point4_&       operator=(const Nuller&)                        { SetNull(); return *this; }
    
    Point4_&       operator+=(const Point4_& p)                    { x += p.x;  y += p.y;  z += p.z; w += p.w; return *this; }
    Point4_&       operator+=(T t)                                 { x += t;    y += t;    z += t;   w += t;   return *this; }
    Point4_&       operator-=(const Point4_& p)                    { x -= p.x;  y -= p.y;  z -= p.z; w -= p.w; return *this; }
    Point4_&       operator-=(T t)                                 { x -= t;    y -= t;    z -= t;   w -= t;   return *this; }
    Point4_&       operator*=(const Point4_& p)                    { x *= p.x;  y *= p.y;  z *= p.z; w *= p.w; return *this; }
    Point4_&       operator*=(T t)                                 { x *= t;    y *= t;    z *= t;   w *= t;   return *this; }
    Point4_&       operator/=(const Point4_& p)                    { x /= p.x;  y /= p.y;  z /= p.z; w /= p.w; return *this; }
    Point4_&       operator/=(T t)                                 { x /= t;    y /= t;    z /= t;   w /= t;   return *this; }

    Point4_&       operator++()                                    { ++x; ++y; ++z; ++w; return *this; }
    Point4_&       operator--()                                    { --x; --y; --z; --w; return *this; }

    friend Point4_ operator+(const Point4_& p)                     { return p; }
    friend Point4_ operator-(const Point4_& p)                     { return Point4_(-p.x, -p.y, -p.z, -p.w); }

    friend Point4_ operator+(const Point4_& a, const Point4_& b)   { return Point4_(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
    friend Point4_ operator+(const Point4_& a, T t)                { return Point4_(a.x + t, a.y + t, a.z + t, a.w + t); }
    friend Point4_ operator-(const Point4_& a, const Point4_& b)   { return Point4_(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w); }
    friend Point4_ operator-(const Point4_& a, T t)                { return Point4_(a.x - t, a.y - t, a.z - t, a.w - t); }
    friend Point4_ operator*(const Point4_& a, const Point4_& b)   { return Point4_(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w); }
    friend Point4_ operator*(const Point4_& a, T t)                { return Point4_(a.x * t, a.y * t, a.z * t,  a.w * t); }
    friend Point4_ operator/(const Point4_& a, const Point4_& b)   { return Point4_(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w); }
    friend Point4_ operator/(const Point4_& a, T t)                { return Point4_(a.x / t, a.y / t, a.z / t, a.w / t); }

    friend T  operator^(const Point4_& a, const Point4_& b)        { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }

    friend bool    operator==(const Point4_& a, const Point4_& b)  { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
    friend bool    operator!=(const Point4_& a, const Point4_& b)  { return !(a == b); }

    friend Point4_ min(const Point4_& a, const Point4_& b)         { return Point4_(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z), min(a.w, b.w));}
    friend Point4_ max(const Point4_& a, const Point4_& b)         { return Point4_(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z), max(a.w, b.w));}

    friend Point4_ Nvl(const Point4_& a, const Point4_& b)         { return IsNull(a) ? b : a; }

    T              Min() const                                     { return min(min(min(x, y), z), w); }
    T              Max() const                                     { return max(max(max(x, y), z), w); }

    T              AbsMin() const                                  { return min(min(min(abs(x), abs(y)), abs(z)), abs(w)); }
    T              AbsMax() const                                  { return max(max(max(abs(x), abs(y)), abs(z)), abs(w)); }

    Point_<T>      XY() const                                      { return Point_<T>(x, y); }
    Point_<T>      YX() const                                      { return Point_<T>(y, x); }

    Point_<T>      YZ() const                                      { return Point_<T>(y, z); }
    Point_<T>      ZY() const                                      { return Point_<T>(z, y); }

    Point_<T>      ZW() const                                      { return Point_<T>(z, w); }
    Point_<T>      WZ() const                                      { return Point_<T>(w, z); }

    Point_<T>      WX() const                                      { return Point_<T>(w, x); }
    Point_<T>      XW() const                                      { return Point_<T>(x, w); }

    hash_t         GetHashValue() const                            { return CombineHash(x, y, z, w); }

    String         ToString() const                                { return Format("[x: %f, y: %f, z: %f, w: %f]", x, y, z, w); }

    operator       Value() const                                   { return FitsSvoValue<Point4_>() ? SvoToValue(*this) : RichToValue(*this); }
    Point4_(const  Value& src)                                     { *this = src.Get<Point4_>(); }

    operator       Ref()                                           { return AsRef(*this); }

    void           Serialize(Stream& s)                            { s % x % y % z % w; }
    void           Jsonize(JsonIO& jio)                            { jio("x", x)("y", y)("z", z)("w", w); }
    void           Xmlize(XmlIO& xio)                              { xio.Attr("x", x).Attr("y", y).Attr("z", z).Attr("w", w); }

    int            Compare(const Point4_&) const                   { NEVER(); return 0; }
    int            PolyCompare(const Value&) const                 { NEVER(); return 0; }
};

template<typename T>
Point4_<T>& Point4_<T>::Normalize()
{
    if(IsNullInstance())
        return *this;
    T m = AbsMax();
    if(m > T(0) && IsFin(m)) {
        T sx = x / m, sy = y / m, sz = z / m, sw = w / m;
        T l = sqrt(sx * sx + sy * sy + sz * sz + sw * sw);
        if(l > T(0) && IsFin(l)) {
            x = sx / l;
            y = sy / l;
            z = sz / l;
            w = sw / l;
        }
    }
    return *this;
}

template<typename T>
Point4_<T> Point4_<T>::Normalized() const
{
    if(IsNullInstance())
        return Null;
    T m = AbsMax();
    if(m == T(0) || !IsFin(m))
        return Null;
    T sx = x / m, sy = y / m, sz = z / m, sw = w / m;
    T l = sqrt(sx * sx + sy * sy + sz * sz + sw * sw);
    return (l > T(0) && IsFin(l)) ? Point4_(sx / l, sy / l, sz / l, sw / l) : Null;
}

template<typename T>
Point4_<T> Point4_<T>::FarthestAxis() const
{
    if(IsZero() || IsNullInstance())
        return Point4_(1, 0, 0, 0);
    T tx = abs(x), ty = abs(y), tz = abs(z), tw = abs(w);
    return  tx > ty && tx > tz && tx > tw ? Point4_(1, 0, 0, 0)
         :  ty > tx && ty > tz && ty > tw ? Point4_(0, 1, 0, 0)
         :  tz > tx && tz > ty && tz > tw ? Point4_(0, 0, 1, 0)
         :  tw > tx && tw > ty && tw > tz ? Point4_(0, 0, 0, 1)
         // Handle ties by prioritizing axes in order: x, y, z, w
         :  tx >= ty && tx >= tz && tx >= tw ? Point4_(1, 0, 0, 0)
         :  ty >= tz && ty >= tw ? Point4_(0, 1, 0, 0)
         :  tz >= tw ? Point4_(0, 0, 1, 0)
         :  Point4_(0, 0, 0, 1);
}

template<typename T>
int Point4_<T>::FarthestAxisIndex() const
{
    if(IsZero() || IsNullInstance())
        return 0;

    // Below will likely be branchless in modern devices.

    T tx = abs(x), ty = abs(y), tz = abs(z), tw = abs(w);

    int x_ge_y = static_cast<int>(tx >= ty);
    int x_ge_z = static_cast<int>(tx >= tz);
    int x_ge_w = static_cast<int>(tx >= tw);

    int y_ge_z = static_cast<int>(ty >= tz);
    int y_ge_w = static_cast<int>(ty >= tw);

    int z_ge_w = static_cast<int>(tz >= tw);

    // Handle ties by prioritizing axes in order: x, y, z, w
    int is_x = x_ge_y & x_ge_z & x_ge_w;
    int is_y = (1 - is_x) & y_ge_z & y_ge_w;
    int is_z = (1 - is_x) & (1 - is_y) & z_ge_w;
    int is_w = 1 - is_x - is_y - is_z;

    return is_y * 1 + is_z * 2 + is_w * 3;
}

template<typename T> constexpr Point4_<T> Mid(const Point4_<T>& a, const Point4_<T>& b)                              { return (a + b) * T(0.5); }
template<typename T> constexpr Point4_<T> Mid(const Point4_<T>& a, const Point4_<T>& b, T w)                         { return a + (b - a) * w; }
template<typename T> inline    Point4_<T> Length(const Point4_<T>& p, T l)                                           { Point4_<T> n = p.Normalized(); return n.IsNullInstance() ? Point4_<T>(Null) : n * l; }
template<typename T> inline    Point4_<T> UnitVector(const Point4_<T>& p)                                            { return p.Normalized(); }
template<typename T> constexpr T          DotProduct(const Point4_<T>& a, const Point4_<T>& b)                       { return a ^ b; }
template<typename T> inline    Point4_<T> Orthogonal(const Point4_<T>& p, const Point4_<T>& against)                 { if(p.IsNullInstance() || against.IsNullInstance()) return Null; T sq = against.Squared(); return (sq > T(0) && IsFin(sq)) ? p - against * ((p ^ against) / sq) : Point4_<T>(Null); }
template<typename T> inline    Point4_<T> Orthonormal(const Point4_<T>& p, const Point4_<T>& against)                { return UnitVector(Orthogonal(p, against)); }

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Point4_<T>& p1, const Point4_<T>& p2, T epsilon = std::numeric_limits<T>::epsilon())
{
    static_assert(std::is_floating_point<T>::value, "IsEpsqual: T must be a floating-point type");

    const auto Epsqual = [epsilon](T a, T b) {
        return abs(a - b) <= epsilon * max(T(1), max(abs(a), abs(b)));
    };

    return Epsqual(p1.x, p2.x) && Epsqual(p1.y, p2.y) && Epsqual(p1.z, p2.z) && Epsqual(p1.w, p2.w);
}

using Point4D  = Point4_<float>;

template<typename T>
struct Box3_ : Moveable<Box3_<T>> {
    Point3_<T> lo, hi;

    static_assert(std::is_floating_point<T>::value, "Upp::Box3_<T>: T must be a floating point type");

    Box3_()                                                                     {}
    Box3_(Point3_<T> lo, Point3_<T> hi) : lo(lo), hi(hi)                        {}
    Box3_(T lx, T ly, T lz, T hx, T hy, T hz) : lo(lx, ly, lz), hi(hx, hy, hz)  {}
    Box3_(const Nuller&)                                                        { SetNull(); }

    void           Clear()                                         { lo.Clear(); hi.Clear(); }
    bool           IsZero() const                                  { return lo.IsZero() && hi.IsZero(); }

    void           SetNull()                                       { lo.SetNull(); hi.SetNull(); }
    bool           IsNullInstance() const                          { return lo.IsNullInstance() || hi.IsNullInstance(); }

    T              Width() const                                   { return hi.x - lo.x; }
    T              Height() const                                  { return hi.y - lo.y; }
    T              Depth() const                                   { return hi.z - lo.z; }
    Point3_<T>     Size() const                                    { return hi - lo;     }
    T              Volume() const                                  { Point3_<T> p = Size(); return p.x * p.y * p.z; }
    Point3_<T>     Center() const                                  { return (lo + hi) * T(0.5); }
    T              Diagonal() const                                { return sqrt(Size().Squared()); }

    void           OffsetX(T dx)                                   { lo.x += dx; hi.x += dx; }
    void           OffsetY(T dy)                                   { lo.y += dy; hi.y += dy; }
    void           OffsetZ(T dz)                                   { lo.z += dz; hi.z += dz; }
    void           Offset(T d)                                     { lo += d; hi += d; }
    void           Offset(T dx, T dy, T dz)                        { lo.Offset(dx, dy, dz); hi.Offset(dx, dy, dz); }
    void           Offset(const Point3_<T>& p)                     { lo += p;  hi += p; }

    Box3_          OffsetedX(T dx) const                           { return { lo.x + dx, lo.y, lo.z, hi.x + dx, hi.y, hi.z }; }
    Box3_          OffsetedY(T dy) const                           { return { lo.x, lo.y + dy, lo.z, hi.x, hi.y + dy, hi.z }; }
    Box3_          OffsetedZ(T dz) const                           { return { lo.x, lo.y, lo.z + dz, hi.x, hi.y, hi.z + dz }; }
    Box3_          Offseted(T d) const                             { return { lo + d, hi + d }; }
    Box3_          Offseted(T dx, T dy, T dz) const                { return { lo.x + dx, lo.y + dy, lo.z + dz, hi.x + dx, hi.y + dy, hi.z + dz }; }
    Box3_          Offseted(const Point3_<T>& p) const             { return { lo + p, hi + p }; }

    void           InflateX(T dx)                                  { lo.x -= dx; hi.x += dx; }
    void           InflateY(T dy)                                  { lo.y -= dy; hi.y += dy; }
    void           InflateZ(T dz)                                  { lo.z -= dz; hi.z += dz; }
    void           Inflate(T d)                                    { lo -= d; hi += d; }
    void           Inflate(T dx, T dy, T dz)                       { lo.Offset(-dx, -dy, -dz); hi.Offset(dx, dy, dz); }
    void           Inflate(const Point3_<T>& p)                    { lo -= p; hi += p; }

    Box3_          InflatedX(T dx) const                           { return { lo.x - dx, lo.y, lo.z, hi.x + dx, hi.y, hi.z }; }
    Box3_          InflatedY(T dy) const                           { return { lo.x, lo.y - dy, lo.z, hi.x, hi.y + dy, hi.z }; }
    Box3_          InflatedZ(T dz) const                           { return { lo.x, lo.y, lo.z - dz, hi.x, hi.y, hi.z + dz }; }
    Box3_          Inflated(T d) const                             { return { lo - d,  hi + d }; }
    Box3_          Inflated(T dx, T dy, T dz) const                { return { lo - Point3_<T>(dx, dy, dz), hi + Point3_<T>( dx, dy, dz) };  }
    Box3_          Inflated(const Point3_<T>& p) const             { return { lo - p, hi + p }; }

    void           DeflateX(T dx)                                  { lo.x += dx; hi.x -= dx; }
    void           DeflateY(T dy)                                  { lo.y += dy; hi.y -= dy; }
    void           DeflateZ(T dz)                                  { lo.z += dz; hi.z -= dz; }
    void           Deflate(T d)                                    { lo += d; hi -= d; }
    void           Deflate(T dx, T dy, T dz)                       { lo.Offset(dx, dy, dz); hi.Offset(-dx, -dy, -dz); }
    void           Deflate(const Point3_<T>& p)                    { lo += p; hi -= p; }

    Box3_          DeflatedX(T dx) const                           { return { lo.x + dx, lo.y, lo.z, hi.x - dx, hi.y, hi.z }; }
    Box3_          DeflatedY(T dy) const                           { return { lo.x, lo.y + dy, lo.z, hi.x, hi.y - dy, hi.z }; }
    Box3_          DeflatedZ(T dz) const                           { return { lo.x, lo.y, lo.z + dz, hi.x, hi.y, hi.z - dz }; }
    Box3_          Deflated(T d) const                             { return { lo + d,  hi - d }; }
    Box3_          Deflated(T dx, T dy, T dz) const                { return { lo + Point3_<T>(dx, dy, dz), hi - Point3_<T>( dx, dy, dz) };  }
    Box3_          Deflated(const Point3_<T>& p) const             { return { lo + p, hi - p }; }

    void           Expand(const Point3_<T>& p)
    {
        if(IsNull(p))
            return;
        if(IsNullInstance()) {
            lo = hi = p;
            return;
        }
        lo = min(lo, p);
        hi = max(hi, p);
    }

    void           Expand(const Box3_& box)
    {
        if(IsNull(box))
            return;
        Expand(box.lo);
        Expand(box.hi);
    }

    Box3_          Expanded(const Point3_<T>& p) const             { Box3_ b(lo, hi); b.Expand(p); return b;   }
    Box3_          Expanded(const Box3_& box) const                { Box3_ b(lo, hi); b.Expand(box); return b; }

    bool           Contains(const Point3_<T>& p) const             { return !IsNullInstance() && !IsNull(p) && p.x >= lo.x && p.x <= hi.x && p.y >= lo.y && p.y <= hi.y && p.z >= lo.z && p.z <= hi.z; }
    bool           Contains(const Box3_& box) const                { return !IsNullInstance() && !box.IsNullInstance() && Contains(box.lo) && Contains(box.hi); }

    bool           Intersects(const Box3_& box) const              { return !IsNullInstance() && !box.IsNullInstance() && !(box.hi.x < lo.x || box.lo.x > hi.x || box.hi.y < lo.y || box.lo.y > hi.y || box.hi.z < lo.z || box.lo.z > hi.z); }

    bool           Intersects(const Ray3_<T>& ray, T maxdist = std::numeric_limits<T>::max()) const         { return ray.Intersects(*this, maxdist); }
    typename Ray3_<T>::Hit Intersect(const Ray3_<T>& ray, T maxdist = std::numeric_limits<T>::max()) const  { return ray.Intersect(*this, maxdist);  }
    
    Box3_          Intersection(const Box3_& box) const            { return Intersects(box) ? Box3_(max(lo, box.lo), min (hi, box.hi)) : Null; }

    Box3_          Clamped(const Box3_& box) const                 { return { max(lo, box.lo), min(hi, box.hi) }; }

    Tuple<Point3_<T>, T>  EnclosingCircle() const                  { return MakeTuple(Center(), Diagonal() * T(0.5)); }

    Point3_<T>     ClosestPointTo(const Point3_<T>& p) const       { return max(lo, min(hi, p)); }

    Vector<Point3_<T>> GetCorners() const;

    Box3_&         operator=(const Box3_<T>& box)                  { lo = box.lo; hi = box.hi; return *this;  }

    Box3_&         operator+=(const Box3_& box)                    { lo += box.lo; hi += box.hi; return *this; }
    Box3_&         operator+=(T t)                                 { lo += t; hi += t; return *this; }
    Box3_&         operator-=(const Box3_& box)                    { lo -= box.lo ;  hi -= box.hi; return *this; }
    Box3_&         operator-=(T t)                                 { lo -= t; hi -= t; return *this; }
    Box3_&         operator*=(const Box3_& box)                    { lo *= box.lo;  hi *= box.hi; return *this; }
    Box3_&         operator*=(T t)                                 { lo *= t;  hi *= t; return *this; }
    Box3_&         operator/=(const Box3_& box)                    { lo /= box.lo;  hi /= box.hi; return *this; }
    Box3_&         operator/=(T t)                                 { lo /= t; hi /= t; return *this; }

    Box3_&         operator++()                                    { ++lo; ++hi; return *this; }
    Box3_&         operator--()                                    { --lo; --hi; return *this; }

    friend Box3_   operator+(const Box3_& box)                     { return box; }
    friend Box3_   operator-(const Box3_& box)                     { return Box3_(-box.lo, -box.hi); }

    friend Box3_   operator+(const Box3_& a, const Box3_& b)       { return Box3_(a.lo + b.lo, a.hi + b.hi); }
    friend Box3_   operator+(const Box3_& a, T t)                  { return Box3_(a.lo + t, a.hi + t); }
    friend Box3_   operator-(const Box3_& a, const Box3_& b)       { return Box3_(a.lo - b.lo, a.hi - b.hi); }
    friend Box3_   operator-(const Box3_& a, T t)                  { return Box3_(a.lo - t, a.hi - t); }
    friend Box3_   operator*(const Box3_& a, const Box3_& b)       { return Box3_(a.lo * b.lo, a.hi * b.hi); }
    friend Box3_   operator*(const Box3_& a, T t)                  { return Box3_(a.lo * t, a.hi * t); }
    friend Box3_   operator/(const Box3_& a, const Box3_& b)       { return Box3_(a.lo / b.lo, a.hi / b.hi); }
    friend Box3_   operator/(const Box3_& a, T t)                  { return Box3_(a.lo / t, a.hi / t); }

    friend bool    operator==(const Box3_& a, const Box3_& b)      { return a.lo == b.lo && a.hi == b.hi; }
    friend bool    operator!=(const Box3_& a, const Box3_& b)      { return !(a == b); }

    friend Box3_   min(const Box3_& a, const Box3_& b)             { return Box3_(min(a.lo, b.lo), min(a.hi, b.hi)); }
    friend Box3_   max(const Box3_& a, const Box3_& b)             { return Box3_(max(a.lo, b.lo), max(a.hi, b.hi)); }

    friend Box3_   Nvl(const Box3_& a, const Box3_& b)             { return IsNull(a) ? b : a; }

    hash_t         GetHashValue() const                            { return CombineHash(lo, hi); }

    String         ToString() const                                { return Format("[lo: %s, hi: %s]", lo, hi); }

    operator       Value() const                                   { return FitsSvoValue<Box3_>() ? SvoToValue(*this) : RichToValue(*this); }
    Box3_(const  Value& src)                                       { *this = src.Get<Box3_>(); }

    operator       Ref()                                           { return AsRef(*this); }

    void           Serialize(Stream& s)                            { s % lo % hi; }
    void           Jsonize(JsonIO& jio)                            { jio("lo_x", lo.x)("lo_y", lo.y)("lo_z", lo.z)("hi_x", hi.x)("hi_y", hi.y)("hi_z", hi.z); }
    void           Xmlize(XmlIO& xio)                              { xio.Attr("lo_x", lo.x).Attr("lo_y", lo.y).Attr("lo_z", lo.z).Attr("hi_x", hi.x).Attr("hi_y", hi.y).Attr("hi_z", hi.z); }

    int            Compare(const Box3_&) const                     { NEVER(); return 0; }
    int            PolyCompare(const Value&) const                 { NEVER(); return 0; }

};

template<typename T>
Vector<Point3_<T>> Box3_<T>::GetCorners() const
{
    Vector<Point3_<T>> v;
    v.Reserve(8);

    v << Point3_<T>(lo.x, lo.y, lo.z)
      << Point3_<T>(hi.x, lo.y, lo.z)
      << Point3_<T>(lo.x, hi.y, lo.z)
      << Point3_<T>(hi.x, hi.y, lo.z)
      << Point3_<T>(lo.x, lo.y, hi.z)
      << Point3_<T>(hi.x, lo.y, hi.z)
      << Point3_<T>(lo.x, hi.y, hi.z)
      << Point3_<T>(hi.x, hi.y, hi.z);

    return v;
}

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Box3_<T>& b1, const Box3_<T>& b2, T epsilon = std::numeric_limits<T>::epsilon())
{
    return IsEpsqual(b1.lo, b2.lo, epsilon) && IsEpsqual(b1.hi, b2.hi, epsilon);
}

using Box3D = Box3_<float>;

template<typename T>
struct Matrix4_ : Moveable<Matrix4_<T>> {
    Point4_<T> x, y, z, w;

    Matrix4_() {}
    Matrix4_(Point4_<T> x, Point4_<T> y, Point4_<T> z, Point4_<T> w) : x(x), y(y), z(z), w(w) {}
    Matrix4_(T xx, T xy, T xz, T xw, T yx, T yy, T yz, T yw,
             T zx, T zy, T zz, T zw, T wx = 0, T wy = 0, T wz = 0, T ww = 0)
                 : x(xx, xy, xz, xw)
                 , y(yx, yy, yz, yw)
                 , z(zx, zy, zz, zw)
                 , w(wx, wy, wz, ww)                                           {}

    Matrix4_(const Nuller&)                                                    { SetNull(); }

    static Matrix4_    Zero()                                                  { return Matrix4_(); }
    static Matrix4_    Identity()                                              { return Matrix4_( 1, 0, 0 ,0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4_    MirrorX()                                               { return Matrix4_(-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4_    MirrorY()                                               { return Matrix4_( 1, 0, 0, 0, 0,-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4_    MirrorZ()                                               { return Matrix4_( 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,-1, 0, 0, 0, 0, 1); }

    void               SetNull()                                               { x.SetNull(); y.SetNull(); z.SetNull(); w.SetNull(); }

    bool               IsIdentity() const;
    bool               IsZero() const                                          { return x.IsZero() && y.IsZero() && z.IsZero() && w.IsZero(); }
    bool               IsNullInstance() const                                  { return IsNull(w); }
    bool               IsAffine() const                                        { return w.w == 1 && x.w == 0 && y.w == 0 && z.w == 0; }

    static Matrix4_    Translation(const Point3_<T>& p);
    static Matrix4_    Translation(T x, T y, T z);
    static Matrix4_    Scale(const Point3_<T>& scale);
    static Matrix4_    Scale(T sx, T sy, T sz);
    static Matrix4_    Scale(T scale);
    static Matrix4_    RotationX(T angle);
    static Matrix4_    RotationY(T angle);
    static Matrix4_    RotationZ(T angle);
    static Matrix4_    Rotation(const Point3_<T>& angles);
    static Matrix4_    Rotation(T anglex, T angley, T anglez);
    static Matrix4_    Rotation(const Point3_<T>& axis, T angle);
    static Matrix4_    Rotation(T ax, T ay, T az, T angle);
    static Matrix4_    Perspective(T fov, T aspectratio, T fnear, T ffar);
    static Matrix4_    Frustum(T left, T right, T bottom, T top, T fnear, T ffar);
    static Matrix4_    Frustum(const Rect_<T>& view, T fnear, T ffar);
    static Matrix4_    Orthographic(T left, T right, T bottom, T top, T fnear, T ffar);
    static Matrix4_    Orthographic(const Rect_<T>& view, T fnear, T ffar);
    static Matrix4_    Isometric(Rect_<T> r, T fnear, T ffar);
    static Matrix4_    Isometric(T zoom, T aspectratio, T fnear, T ffar);
    static Matrix4_    LookAt(const Point3_<T>& eye, const Point3_<T>& center, const Point3_<T>& up);

    T                  Determinant() const;
    Matrix4_           Inverse() const;
    Matrix4_           FastInverse() const;

    Point4_<T>         CX() const                                              { return Point4_<T>(x.x, y.x, z.x, w.x); }
    Point4_<T>         CY() const                                              { return Point4_<T>(x.y, y.y, z.y, w.y); }
    Point4_<T>         CZ() const                                              { return Point4_<T>(x.z, y.z, z.z, w.z); }
    Point4_<T>         CW() const                                              { return Point4_<T>(x.w, y.w, z.w, w.w); }

    void               Serialize(Stream& s)                                    { s % x % y % z % w; }
    void               Jsonize(JsonIO& jio)                                    { jio("rx", x)("ry", y)("rz", z)("rw", w); }
    void               Xmlize(XmlIO& xio)                                      { xio("rx", x)("ry", y)("rz", z)("rw", w); }
    
    String             ToString() const                                        { String s; s << "rx: " << x << '\n' << "ry: " << y << '\n' << "rz: " << z << '\n' << "rw: " << w; return s; }

};

template<typename T>
bool Matrix4_<T>::IsIdentity() const
{
    return x.x == 1 && y.y == 1 && z.z == 1 && w.w == 1
        && x.y == 0 && x.z == 0 && x.w == 0 && y.x == 0
        && y.z == 0 && y.w == 0 && z.x == 0 && z.y == 0
        && z.w == 0 && w.x == 0 && w.y == 0 && w.z == 0;
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Translation(const Point3_<T>& p)
{
    return Matrix4_<T>(1, 0, 0, 0,  0, 1, 0, 0, 0, 0, 1, 0, p.x, p.y, p.z, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Translation(T x, T y, T z)
{
    return Translation(Point3_<T>(x, y, z));
}
template<typename T>
Matrix4_<T> Matrix4_<T>::Scale(const Point3_<T>& scale)
{
    return Matrix4_<T>(scale.x, 0, 0, 0, 0, scale.y, 0, 0, 0, 0, scale.z, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Scale(T sx, T sy, T sz)
{
    return Matrix4_<T>(sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Scale(T scale)
{
    return Matrix4_<T>(scale, 0, 0, 0, 0, scale, 0, 0, 0, 0, scale, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::RotationX(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4_<T>(1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::RotationY(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4_<T>(c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::RotationZ(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4_<T>(c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Rotation(const Point3_<T>& angles)
{
    return RotationX(angles.x) * RotationY(angles.y) * RotationZ(angles.z);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Rotation(T anglex, T angley, T anglez)
{
    return RotationX(anglex) * RotationY(angley) * RotationZ(anglez);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Rotation(const Point3_<T>& axis, T angle)
{
    Point3_<T> ax = axis.Normalized();
    if(ax.IsNullInstance())
        return Identity();
    T c = cos(angle);
    T s = sin(angle);
    T t = T(1) - c;
    T x = ax.x, y = ax.y, z = ax.z;
    return Matrix4_<T>(
        t * x * x + c, t * x * y + s * z, t * x * z - s * y, 0,
        t * x * y - s * z, t * y * y + c, t * y * z + s * x, 0,
        t * x * z + s * y, t * y * z - s * x, t * z * z + c, 0,
        0, 0, 0, 1);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Rotation(T ax, T ay, T az, T angle)
{
    return Rotation(Point3_<T>(ax, ay, az), angle);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Perspective(T fov, T aspectratio, T fnear, T ffar)
{
    if(fov <= T(0) || fov >= T(M_PI) || aspectratio <= T(0) || fnear <= T(0) || ffar <= T(0) || fnear == ffar)
        return Null;

    T f = T(1) / tan(fov * T(0.5));
    T depth = ffar - fnear;

    Matrix4_<T> m = Zero();
    m.x.x = f / aspectratio;
    m.y.y = f;
    m.z.z = -(ffar + fnear) / depth;
    m.z.w = -T(1);
    m.w.z = -(T(2) * fnear * ffar) / depth;

    return m;
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Frustum(T left, T right, T bottom, T top, T fnear, T ffar)
{
    T w = right - left;
    T h = top - bottom;
    if(w == T(0) || h == T(0) || fnear <= T(0) || ffar <= T(0) || fnear == ffar)
        return Null;

    T clip = ffar - fnear;

    Matrix4_<T> m = Zero();

    m.x.x = (T(2) * fnear) / w;
    m.y.y = (T(2) * fnear) / h;
    m.z.x = (left + right) / w;
    m.z.y = (bottom + top) / h;
    m.z.z = -(ffar + fnear) / clip;
    m.z.w = -T(1);
    m.w.z = -(T(2) * fnear * ffar) / clip;

    return m;
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Frustum(const Rect_<T>& view, T fnear, T ffar)
{
    if(view.IsEmpty())
        return Null;
    return Frustum(view.left, view.right, view.top, view.bottom, fnear, ffar);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Orthographic(T left, T right, T bottom, T top, T fnear, T ffar)
{
    T w = right - left;
    T h = top - bottom;
    if(w == T(0) || h == T(0) || fnear == ffar)
        return Null;

    T clip = ffar - fnear;

    Matrix4_<T> m = Identity();

    m.x.x = T(2) / w;
    m.w.x = -(left + right) / w;
    m.y.y = T(2) / h;
    m.w.y = -(bottom + top) / h;
    m.z.z = -T(2) / clip;
    m.w.z = -(ffar + fnear) / clip;

    return m;
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Orthographic(const Rect_<T>& view, T fnear, T ffar)
{
    if(view.IsEmpty())
        return Null;
    return Orthographic(view.left, view.right, view.top, view.bottom, fnear, ffar);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Isometric(Rect_<T> r, T fnear, T ffar)
{
    Matrix4_ m = Orthographic(r, fnear, ffar);
    if(m.IsNullInstance())
        return Null;
    T px = atan(T(1) / sqrt(T(2)));
    T py = -atan(T(1));
    return (RotationY(py) * RotationX(px)) * m;
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Isometric(T zoom, T aspectratio, T fnear, T ffar)
{
    if(zoom <= T(0) || aspectratio <= T(0) || fnear == ffar)
        return Null;
    T hcx = zoom;
    T hcy = zoom / aspectratio;
    T px = atan(T(1) / sqrt(T(2)));
    T py = -atan(T(1));
    return (RotationY(py) * RotationX(px)) * Orthographic(-hcx, hcx, -hcy, hcy, fnear, ffar);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::LookAt(const Point3_<T>& eye, const Point3_<T>& center, const Point3_<T>& up)
{
    if(IsNull(eye) || IsNull(center) || IsNull(up))
        return Null;
    Point3_<T> fwd = (center - eye).Normalized();
    if(fwd.IsNullInstance())
        return Null;
    Point3_<T> right = CrossProduct(fwd, up).Normalized();
    if(right.IsNullInstance())
        return Null;
    Point3_<T> new_up = CrossProduct(right, fwd);

    Matrix4_<T> m = Identity();

    m.x.x = right.x;
    m.x.y = new_up.x;
    m.x.z = -fwd.x;
    m.y.x = right.y;
    m.y.y = new_up.y;
    m.y.z = -fwd.y;
    m.z.x = right.z;
    m.z.y = new_up.z;
    m.z.z = -fwd.z;

    m.w.x = -DotProduct(right, eye);
    m.w.y = -DotProduct(new_up, eye);
    m.w.z = DotProduct(fwd, eye);

    return m;
}

template<typename T>
T Matrix4_<T>::Determinant() const
{
    // Cache
    T A = z.z * w.w - z.w * w.z;
    T B = z.y * w.w - z.w * w.y;
    T C = z.y * w.z - z.z * w.y;
    T D = z.x * w.w - z.w * w.x;
    T E = z.x * w.z - z.z * w.x;
    T F = z.x * w.y - z.y * w.x;

    // Laplace expansion along the first row (x)
    return x.x * (y.y * A - y.z * B + y.w * C)
         - x.y * (y.x * A - y.z * D + y.w * E)
         + x.z * (y.x * B - y.y * D + y.w * F)
         - x.w * (y.x * C - y.y * E + y.z * F);
}

template<typename T>
Matrix4_<T> Matrix4_<T>::Inverse() const
{
    if(IsNullInstance())
        return Null;
    bool aff = IsAffine();
    T sx = x.AbsMax(), sy = y.AbsMax(), sz = z.AbsMax();
    T sw = aff ? T(1) : w.AbsMax();
    if(sx == T(0) || sy == T(0) || sz == T(0) || sw == T(0)
       || !IsFin(sx) || !IsFin(sy) || !IsFin(sz) || !IsFin(sw))
        return Null;
    Matrix4_<T> r(x / sx, y / sy, z / sz, w / sw);
    T d = r.Determinant();
    T scale = aff
        ? r.x.ToPoint3D().Length() * r.y.ToPoint3D().Length() * r.z.ToPoint3D().Length()
        : r.x.Length() * r.y.Length() * r.z.Length() * r.w.Length();
    if(scale == T(0) || !IsFin(d) || abs(d) <= std::numeric_limits<T>::epsilon() * scale)
        return Null;
    d = T(1) / d;
    T dx = d / sx, dy = d / sy, dz = d / sz, dw = d / sw;

    // Compute cofactors using 2x2 determinants (cache)
    T A2323 = r.z.z * r.w.w - r.z.w * r.w.z;
    T A1323 = r.z.y * r.w.w - r.z.w * r.w.y;
    T A1223 = r.z.y * r.w.z - r.z.z * r.w.y;
    T A0323 = r.z.x * r.w.w - r.z.w * r.w.x;
    T A0223 = r.z.x * r.w.z - r.z.z * r.w.x;
    T A0123 = r.z.x * r.w.y - r.z.y * r.w.x;

    T A2313 = r.y.z * r.w.w - r.y.w * r.w.z;
    T A1313 = r.y.y * r.w.w - r.y.w * r.w.y;
    T A1213 = r.y.y * r.w.z - r.y.z * r.w.y;
    T A0313 = r.y.x * r.w.w - r.y.w * r.w.x;
    T A0213 = r.y.x * r.w.z - r.y.z * r.w.x;
    T A0113 = r.y.x * r.w.y - r.y.y * r.w.x;

    T A2303 = r.y.z * r.z.w - r.y.w * r.z.z;
    T A1303 = r.y.y * r.z.w - r.y.w * r.z.y;
    T A1203 = r.y.y * r.z.z - r.y.z * r.z.y;
    T A0303 = r.y.x * r.z.w - r.y.w * r.z.x;
    T A0203 = r.y.x * r.z.z - r.y.z * r.z.x;
    T A0103 = r.y.x * r.z.y - r.y.y * r.z.x;

    Matrix4_<T> m;
    m.x.x =  (r.y.y * A2323 - r.y.z * A1323 + r.y.w * A1223) * dx;
    m.x.y = -(r.x.y * A2323 - r.x.z * A1323 + r.x.w * A1223) * dy;
    m.x.z =  (r.x.y * A2313 - r.x.z * A1313 + r.x.w * A1213) * dz;
    m.x.w = -(r.x.y * A2303 - r.x.z * A1303 + r.x.w * A1203) * dw;

    m.y.x = -(r.y.x * A2323 - r.y.z * A0323 + r.y.w * A0223) * dx;
    m.y.y =  (r.x.x * A2323 - r.x.z * A0323 + r.x.w * A0223) * dy;
    m.y.z = -(r.x.x * A2313 - r.x.z * A0313 + r.x.w * A0213) * dz;
    m.y.w =  (r.x.x * A2303 - r.x.z * A0303 + r.x.w * A0203) * dw;

    m.z.x =  (r.y.x * A1323 - r.y.y * A0323 + r.y.w * A0123) * dx;
    m.z.y = -(r.x.x * A1323 - r.x.y * A0323 + r.x.w * A0123) * dy;
    m.z.z =  (r.x.x * A1313 - r.x.y * A0313 + r.x.w * A0113) * dz;
    m.z.w = -(r.x.x * A1303 - r.x.y * A0303 + r.x.w * A0103) * dw;

    m.w.x = -(r.y.x * A1223 - r.y.y * A0223 + r.y.z * A0123) * dx;
    m.w.y =  (r.x.x * A1223 - r.x.y * A0223 + r.x.z * A0123) * dy;
    m.w.z = -(r.x.x * A1213 - r.x.y * A0213 + r.x.z * A0113) * dz;
    m.w.w =  (r.x.x * A1203 - r.x.y * A0203 + r.x.z * A0103) * dw;

    return m;
}

template<typename T> // Works only with rotation and translation matrices.
Matrix4_<T> Matrix4_<T>::FastInverse() const
{
    if(IsNullInstance())
        return Null;
    return Matrix4_<T>(x.x, y.x, z.x, 0,
                       x.y, y.y, z.y, 0,
                       x.z, y.z, z.z, 0,
                       -(w.x * x.x + w.y * x.y + w.z * x.z),
                       -(w.x * y.x + w.y * y.y + w.z * y.z),
                       -(w.x * z.x + w.y * z.y + w.z * z.z), 1);
}

template<typename T>
Matrix4_<T> operator*(const Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    Matrix4_<T> m;
    m.x.x = m1.x.x * m2.x.x + m1.x.y * m2.y.x + m1.x.z * m2.z.x + m1.x.w * m2.w.x;
    m.x.y = m1.x.x * m2.x.y + m1.x.y * m2.y.y + m1.x.z * m2.z.y + m1.x.w * m2.w.y;
    m.x.z = m1.x.x * m2.x.z + m1.x.y * m2.y.z + m1.x.z * m2.z.z + m1.x.w * m2.w.z;
    m.x.w = m1.x.x * m2.x.w + m1.x.y * m2.y.w + m1.x.z * m2.z.w + m1.x.w * m2.w.w;

    m.y.x = m1.y.x * m2.x.x + m1.y.y * m2.y.x + m1.y.z * m2.z.x + m1.y.w * m2.w.x;
    m.y.y = m1.y.x * m2.x.y + m1.y.y * m2.y.y + m1.y.z * m2.z.y + m1.y.w * m2.w.y;
    m.y.z = m1.y.x * m2.x.z + m1.y.y * m2.y.z + m1.y.z * m2.z.z + m1.y.w * m2.w.z;
    m.y.w = m1.y.x * m2.x.w + m1.y.y * m2.y.w + m1.y.z * m2.z.w + m1.y.w * m2.w.w;

    m.z.x = m1.z.x * m2.x.x + m1.z.y * m2.y.x + m1.z.z * m2.z.x + m1.z.w * m2.w.x;
    m.z.y = m1.z.x * m2.x.y + m1.z.y * m2.y.y + m1.z.z * m2.z.y + m1.z.w * m2.w.y;
    m.z.z = m1.z.x * m2.x.z + m1.z.y * m2.y.z + m1.z.z * m2.z.z + m1.z.w * m2.w.z;
    m.z.w = m1.z.x * m2.x.w + m1.z.y * m2.y.w + m1.z.z * m2.z.w + m1.z.w * m2.w.w;

    m.w.x = m1.w.x * m2.x.x + m1.w.y * m2.y.x + m1.w.z * m2.z.x + m1.w.w * m2.w.x;
    m.w.y = m1.w.x * m2.x.y + m1.w.y * m2.y.y + m1.w.z * m2.z.y + m1.w.w * m2.w.y;
    m.w.z = m1.w.x * m2.x.z + m1.w.y * m2.y.z + m1.w.z * m2.z.z + m1.w.w * m2.w.z;
    m.w.w = m1.w.x * m2.x.w + m1.w.y * m2.y.w + m1.w.z * m2.z.w + m1.w.w * m2.w.w;
    return m;
}

template<typename T>
Matrix4_<T>& operator*=(Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    return m1 = m1 * m2;
}

template<typename T>
Matrix4_<T> operator/(const Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    if(IsNull(m1) || IsNull(m2))
        return Null;
    Matrix4_<T> inv = m2.Inverse();
    return inv.IsNullInstance() ? Matrix4_<T>(Null) : m1 * inv;
}

template<typename T>
Matrix4_<T>& operator/=(Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    return m1 = m1 / m2;
}

template<typename T>
Point4_<T> operator*(const Point4_<T>& p, const Matrix4_<T>& m)
{
    return Point4_<T>(m.CX() ^ p, m.CY() ^ p, m.CZ() ^ p, m.CW() ^ p);
}

template<typename T>
Point4_<T>& operator*=(Point4_<T>& p, const Matrix4_<T>& m)
{
    return p = p * m;
}

template<typename T>
Point3_<T> operator*(const Point3_<T>& p, const Matrix4_<T>& m)
{
    return Point4_<T>(
        p.x * m.x.x + p.y * m.y.x + p.z * m.z.x + m.w.x,
        p.x * m.x.y + p.y * m.y.y + p.z * m.z.y + m.w.y,
        p.x * m.x.z + p.y * m.y.z + p.z * m.z.z + m.w.z,
        p.x * m.x.w + p.y * m.y.w + p.z * m.z.w + m.w.w).ToPoint3DAffine();
}


template<typename T>
Point3_<T>& operator*=(Point3_<T>& p, const Matrix4_<T>& m)
{
    return p = p * m;
}

template<typename T>
Point_<T> operator*(const Point_<T>& p, const Matrix4_<T>& m)
{
    return Point3_<T>(
        p.x * m.x.x + p.y * m.y.x + m.w.x,
        p.x * m.x.y + p.y * m.y.y + m.w.y,
        p.x * m.x.w + p.y * m.y.w + m.w.w).ToPointfAffine();
}

template<typename T>
Box3_<T> operator*(const Box3_<T>& box, const Matrix4_<T>& m)
{
    if(IsNull(box) || IsNull(m))
        return Null;
    Box3_<T> q(Null);
    for(const Point3_<T>& corner : box.GetCorners())
        q.Expand(corner * m);
    return q; // AABB
}

template<typename T>
Box3_<T> Transform(const Box3_<T>& box, const Matrix4_<T>& m)
{
    return box * m;
}

template<typename T>
Box3_<T> operator^(const Box3_<T>& box, const Matrix4_<T>& m)
{
    if(IsNull(box) || IsNull(m))
        return Null;

    Point3_<T> center = box.Center();
    Point3_<T> extent = box.Size() * T(0.5);

    Point3_<T> newcenter = center * m;
    Point3_<T> newextent;

    newextent.x = extent.x * abs(m.x.x) + extent.y * abs(m.y.x) + extent.z * abs(m.z.x);
    newextent.y = extent.x * abs(m.x.y) + extent.y * abs(m.y.y) + extent.z * abs(m.z.y);
    newextent.z = extent.x * abs(m.x.z) + extent.y * abs(m.y.z) + extent.z * abs(m.z.z);

    return Box3_<T>(newcenter - newextent, newcenter + newextent);
}

template<typename T>
Box3_<T> TransformAffine(const Box3_<T>& box, const Matrix4_<T>& m)
{
    return box ^ m;
}

template<typename T>
Box3_<T> operator%(const Box3_<T>& box, const Matrix4_<T>& m)
{
    return m.IsAffine() ? TransformAffine(box, m) : Transform(box, m);
}

template<typename T>
Box3_<T> OptimizedTransform(const Box3_<T>& box, const Matrix4_<T>& m)
{
    return box % m;
}

template<typename T>
Point_<T>& operator*=(Point_<T>& p, const Matrix4_<T>& m)
{
    return p = p * m;
}

template<typename T>
bool operator==(const Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    return m1.x == m2.x && m1.y == m2.y && m1.z == m2.z && m1.w == m2.w; // Useful in many cases. See IsEpsqual for fuzzy comparison
}

template<typename T>
bool operator!=(const Matrix4_<T>& m1, const Matrix4_<T>& m2)
{
    return !(m1 == m2);
}

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Matrix4_<T>& m1, const Matrix4_<T>& m2, T epsilon = std::numeric_limits<T>::epsilon())
{
    return IsEpsqual(m1.x, m2.x, epsilon) && IsEpsqual(m1.y, m2.y, epsilon)
        && IsEpsqual(m1.z, m2.z, epsilon) && IsEpsqual(m1.w, m2.w, epsilon);
}

using Matrix4D  = Matrix4_<float>;

// Added for OpenGL (column-major) compatibility
template<typename T>
struct Matrix4GL_ : Moveable<Matrix4GL_<T>> {
    Point4_<T> x, y, z, w;

    Matrix4GL_() {}
    Matrix4GL_(Point4_<T> x, Point4_<T> y, Point4_<T> z, Point4_<T> w) : x(x), y(y), z(z), w(w) {}
    Matrix4GL_(T xx, T xy, T xz, T xw, T yx, T yy, T yz, T yw,
               T zx, T zy, T zz, T zw, T wx = 0, T wy = 0, T wz = 0, T ww = 0)
                 : x(xx, xy, xz, xw)
                 , y(yx, yy, yz, yw)
                 , z(zx, zy, zz, zw)
                 , w(wx, wy, wz, ww)                                           {}

    Matrix4GL_(const Nuller&)                                                  { SetNull(); }

    static Matrix4GL_    Zero()                                                { return Matrix4GL_(); }
    static Matrix4GL_    Identity()                                            { return Matrix4GL_( 1, 0, 0 ,0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4GL_    MirrorX()                                             { return Matrix4GL_(-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4GL_    MirrorY()                                             { return Matrix4GL_( 1, 0, 0, 0, 0,-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1); }
    static Matrix4GL_    MirrorZ()                                             { return Matrix4GL_( 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,-1, 0, 0, 0, 0, 1); }

    void                 SetNull()                                             { x.SetNull(); y.SetNull(); z.SetNull(); w.SetNull(); }

    bool                 IsIdentity() const;
    bool                 IsZero() const                                        { return x.IsZero() && y.IsZero() && z.IsZero() && w.IsZero(); }
    bool                 IsNullInstance() const                                { return IsNull(w); }
    bool                 IsAffine() const                                      { return w.w == 1 && x.w == 0 && y.w == 0 && z.w == 0; }

    static Matrix4GL_    Translation(const Point3_<T>& p);
    static Matrix4GL_    Translation(T x, T y, T z);
    static Matrix4GL_    Scale(const Point3_<T>& scale);
    static Matrix4GL_    Scale(T sx, T sy, T sz);
    static Matrix4GL_    Scale(T scale);
    static Matrix4GL_    RotationX(T angle);
    static Matrix4GL_    RotationY(T angle);
    static Matrix4GL_    RotationZ(T angle);
    static Matrix4GL_    Rotation(const Point3_<T>& angles);
    static Matrix4GL_    Rotation(T anglex, T angley, T anglez);
    static Matrix4GL_    Rotation(const Point3_<T>& axis, T angle);
    static Matrix4GL_    Rotation(T ax, T ay, T az, T angle);
    static Matrix4GL_    Perspective(T fov, T aspectratio, T fnear, T ffar);
    static Matrix4GL_    Frustum(T left, T right, T bottom, T top, T fnear, T ffar);
    static Matrix4GL_    Frustum(const Rect_<T>& view, T fnear, T ffar);
    static Matrix4GL_    Orthographic(T left, T right, T bottom, T top, T fnear, T ffar);
    static Matrix4GL_    Orthographic(const Rect_<T>& view, T fnear, T ffar);
    static Matrix4GL_    Isometric(Rect_<T> r, T fnear, T ffar);
    static Matrix4GL_    Isometric(T zoom, T aspectratio, T fnear, T ffar);
    static Matrix4GL_    LookAt(const Point3_<T>& eye, const Point3_<T>& center, const Point3_<T>& up);

    T                    Determinant() const;
    Matrix4GL_           Inverse() const;
    Matrix4GL_           FastInverse() const;

    Point4_<T>           CX() const                                            { return Point4_<T>(x.x, y.x, z.x, w.x); }
    Point4_<T>           CY() const                                            { return Point4_<T>(x.y, y.y, z.y, w.y); }
    Point4_<T>           CZ() const                                            { return Point4_<T>(x.z, y.z, z.z, w.z); }
    Point4_<T>           CW() const                                            { return Point4_<T>(x.w, y.w, z.w, w.w); }

    void                 Serialize(Stream& s)                                  { s % x % y % z % w; }
    void                 Jsonize(JsonIO& jio)                                  { jio("cx", x)("cy", y)("cz", z)("cw", w); }
    void                 Xmlize(XmlIO& xio)                                    { xio("cx", x)("cy", y)("cz", z)("cw", w); }

    String               ToString() const                                      { String s; s << "cx: " << x << '\n' << "cy: " << y << '\n' << "cz: " << z << '\n' << "cw: " << w; return s; }

};

template<typename T>
bool Matrix4GL_<T>::IsIdentity() const
{
    return x.x == 1 && y.y == 1 && z.z == 1 && w.w == 1
        && x.y == 0 && x.z == 0 && x.w == 0 && y.x == 0
        && y.z == 0 && y.w == 0 && z.x == 0 && z.y == 0
        && z.w == 0 && w.x == 0 && w.y == 0 && w.z == 0;
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Translation(const Point3_<T>& p)
{
    return Matrix4GL_<T>(1, 0, 0, 0,  0, 1, 0, 0, 0, 0, 1, 0, p.x, p.y, p.z, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Translation(T x, T y, T z)
{
    return Translation(Point3_<T>(x, y, z));
}
template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Scale(const Point3_<T>& scale)
{
    return Matrix4GL_<T>(scale.x, 0, 0, 0, 0, scale.y, 0, 0, 0, 0, scale.z, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Scale(T sx, T sy, T sz)
{
    return Matrix4GL_<T>(sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Scale(T scale)
{
    return Matrix4GL_<T>(scale, 0, 0, 0, 0, scale, 0, 0, 0, 0, scale, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::RotationX(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4GL_<T>(1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::RotationY(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4GL_<T>(c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::RotationZ(T angle)
{
    T c = cos(angle);
    T s = sin(angle);
    return Matrix4GL_<T>(c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Rotation(const Point3_<T>& angles)
{
    return RotationZ(angles.z) * RotationY(angles.y) * RotationX(angles.x);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Rotation(T anglex, T angley, T anglez)
{
    return RotationZ(anglez) * RotationY(angley) * RotationX(anglex);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Rotation(const Point3_<T>& axis, T angle)
{
    Point3_<T> ax = axis.Normalized();
    if(ax.IsNullInstance())
        return Identity();
    T c = cos(angle);
    T s = sin(angle);
    T t = T(1) - c;
    T x = ax.x, y = ax.y, z = ax.z;
    return Matrix4GL_<T>(
        t * x * x + c, t * x * y + s * z, t * x * z - s * y, 0,
        t * x * y - s * z, t * y * y + c, t * y * z + s * x, 0,
        t * x * z + s * y, t * y * z - s * x, t * z * z + c, 0,
        0, 0, 0, 1);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Rotation(T ax, T ay, T az, T angle)
{
    return Rotation(Point3_<T>(ax, ay, az), angle);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Perspective(T fov, T aspectratio, T fnear, T ffar)
{
    if(fov <= T(0) || fov >= T(M_PI) || aspectratio <= T(0) || fnear <= T(0) || ffar <= T(0) || fnear == ffar)
        return Null;

    T f = T(1) / tan(fov * T(0.5));
    T depth = ffar - fnear;

    Matrix4GL_<T> m = Zero();
    m.x.x = f / aspectratio;
    m.y.y = f;
    m.z.z = -(ffar + fnear) / depth;
    m.z.w = -T(1);
    m.w.z = -(T(2) * ffar * fnear) / depth;

    return m;
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Frustum(T left, T right, T bottom, T top, T fnear, T ffar)
{
    T w = right - left;
    T h = top - bottom;
    if(w == T(0) || h == T(0) || fnear <= T(0) || ffar <= T(0) || fnear == ffar)
        return Null;

    T clip = ffar - fnear;

    Matrix4GL_<T> m = Zero();

    m.x.x = (T(2) * fnear) / w;
    m.y.y = (T(2) * fnear) / h;
    m.z.x = (left + right) / w;
    m.z.y = (bottom + top) / h;
    m.z.z = -(ffar + fnear) / clip;
    m.z.w = -T(1);
    m.w.z = -(T(2) * ffar * fnear) / clip;

    return m;
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Frustum(const Rect_<T>& view, T fnear, T ffar)
{
    if(view.IsEmpty())
        return Null;
    return Frustum(view.left, view.right, view.top, view.bottom, fnear, ffar);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Orthographic(T left, T right, T bottom, T top, T fnear, T ffar)
{
    T w = right - left;
    T h = top - bottom;
    if(w == T(0) || h == T(0) || fnear == ffar)
        return Null;

    T clip = ffar - fnear;

    Matrix4GL_<T> m = Identity();

    m.x.x = T(2) / w;
    m.w.x = -(left + right) / w;
    m.y.y = T(2) / h;
    m.w.y = -(bottom + top) / h;
    m.z.z = -T(2) / clip;
    m.w.z = -(ffar + fnear) / clip;

    return m;
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Orthographic(const Rect_<T>& view, T fnear, T ffar)
{
    if(view.IsEmpty())
        return Null;
    return Orthographic(view.left, view.right, view.top, view.bottom, fnear, ffar);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Isometric(Rect_<T> r, T fnear, T ffar)
{
    Matrix4GL_ m = Orthographic(r, fnear, ffar);
    if(m.IsNullInstance())
        return Null;
    T px = atan(T(1) / sqrt(T(2)));
    T py = -atan(T(1));
    return m * (RotationX(px) * RotationY(py));
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Isometric(T zoom, T aspectratio, T fnear, T ffar)
{
    if(zoom <= T(0) || aspectratio <= T(0) || fnear == ffar)
        return Null;
    T hcx = zoom;
    T hcy = zoom / aspectratio;
    T px = atan(T(1) / sqrt(T(2)));
    T py = -atan(T(1));
    return Orthographic(-hcx, hcx, -hcy, hcy, fnear, ffar) * (RotationX(px) * RotationY(py));
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::LookAt(const Point3_<T>& eye, const Point3_<T>& center, const Point3_<T>& up)
{
    if(IsNull(eye) || IsNull(center) || IsNull(up))
        return Null;
    Point3_<T> fwd = (center - eye).Normalized();
    if(fwd.IsNullInstance())
        return Null;
    Point3_<T> right = CrossProduct(fwd, up).Normalized();
    if(right.IsNullInstance())
        return Null;
    Point3_<T> new_up = CrossProduct(right, fwd);

    Matrix4GL_<T> m = Identity();

    m.x.x = right.x;
    m.x.y = new_up.x;
    m.x.z = -fwd.x;
    m.y.x = right.y;
    m.y.y = new_up.y;
    m.y.z = -fwd.y;
    m.z.x = right.z;
    m.z.y = new_up.z;
    m.z.z = -fwd.z;

    m.w.x = -DotProduct(right, eye);
    m.w.y = -DotProduct(new_up, eye);
    m.w.z = DotProduct(fwd, eye);

    return m;
}

template<typename T>
T Matrix4GL_<T>::Determinant() const
{
    // Cache
    T A = z.z * w.w - z.w * w.z;
    T B = z.y * w.w - z.w * w.y;
    T C = z.y * w.z - z.z * w.y;
    T D = z.x * w.w - z.w * w.x;
    T E = z.x * w.z - z.z * w.x;
    T F = z.x * w.y - z.y * w.x;

    // Laplace expansion along the first row (x)
    return x.x * (y.y * A - y.z * B + y.w * C)
         - x.y * (y.x * A - y.z * D + y.w * E)
         + x.z * (y.x * B - y.y * D + y.w * F)
         - x.w * (y.x * C - y.y * E + y.z * F);
}

template<typename T>
Matrix4GL_<T> Matrix4GL_<T>::Inverse() const
{
    if(IsNullInstance())
        return Null;
    
    bool aff = IsAffine();
    T sx = x.AbsMax(), sy = y.AbsMax(), sz = z.AbsMax();
    T sw = aff ? T(1) : w.AbsMax();
    if(sx == T(0) || sy == T(0) || sz == T(0) || sw == T(0)
       || !IsFin(sx) || !IsFin(sy) || !IsFin(sz) || !IsFin(sw))
        return Null;
    Matrix4GL_<T> r(x / sx, y / sy, z / sz, w / sw);
    T d = r.Determinant();
    T scale = aff
        ? r.x.ToPoint3D().Length() * r.y.ToPoint3D().Length() * r.z.ToPoint3D().Length()
        : r.x.Length() * r.y.Length() * r.z.Length() * r.w.Length();
    if(scale == T(0) || !IsFin(d) || abs(d) <= std::numeric_limits<T>::epsilon() * scale)
        return Null;
    d = T(1) / d;
    T dx = d / sx, dy = d / sy, dz = d / sz, dw = d / sw;

    // Compute cofactors using 2x2 determinants (cache)
    T A2323 = r.z.z * r.w.w - r.z.w * r.w.z;
    T A1323 = r.z.y * r.w.w - r.z.w * r.w.y;
    T A1223 = r.z.y * r.w.z - r.z.z * r.w.y;
    T A0323 = r.z.x * r.w.w - r.z.w * r.w.x;
    T A0223 = r.z.x * r.w.z - r.z.z * r.w.x;
    T A0123 = r.z.x * r.w.y - r.z.y * r.w.x;

    T A2313 = r.y.z * r.w.w - r.y.w * r.w.z;
    T A1313 = r.y.y * r.w.w - r.y.w * r.w.y;
    T A1213 = r.y.y * r.w.z - r.y.z * r.w.y;
    T A0313 = r.y.x * r.w.w - r.y.w * r.w.x;
    T A0213 = r.y.x * r.w.z - r.y.z * r.w.x;
    T A0113 = r.y.x * r.w.y - r.y.y * r.w.x;

    T A2303 = r.y.z * r.z.w - r.y.w * r.z.z;
    T A1303 = r.y.y * r.z.w - r.y.w * r.z.y;
    T A1203 = r.y.y * r.z.z - r.y.z * r.z.y;
    T A0303 = r.y.x * r.z.w - r.y.w * r.z.x;
    T A0203 = r.y.x * r.z.z - r.y.z * r.z.x;
    T A0103 = r.y.x * r.z.y - r.y.y * r.z.x;

    Matrix4GL_<T> m;
    m.x.x =  (r.y.y * A2323 - r.y.z * A1323 + r.y.w * A1223) * dx;
    m.x.y = -(r.x.y * A2323 - r.x.z * A1323 + r.x.w * A1223) * dy;
    m.x.z =  (r.x.y * A2313 - r.x.z * A1313 + r.x.w * A1213) * dz;
    m.x.w = -(r.x.y * A2303 - r.x.z * A1303 + r.x.w * A1203) * dw;

    m.y.x = -(r.y.x * A2323 - r.y.z * A0323 + r.y.w * A0223) * dx;
    m.y.y =  (r.x.x * A2323 - r.x.z * A0323 + r.x.w * A0223) * dy;
    m.y.z = -(r.x.x * A2313 - r.x.z * A0313 + r.x.w * A0213) * dz;
    m.y.w =  (r.x.x * A2303 - r.x.z * A0303 + r.x.w * A0203) * dw;

    m.z.x =  (r.y.x * A1323 - r.y.y * A0323 + r.y.w * A0123) * dx;
    m.z.y = -(r.x.x * A1323 - r.x.y * A0323 + r.x.w * A0123) * dy;
    m.z.z =  (r.x.x * A1313 - r.x.y * A0313 + r.x.w * A0113) * dz;
    m.z.w = -(r.x.x * A1303 - r.x.y * A0303 + r.x.w * A0103) * dw;

    m.w.x = -(r.y.x * A1223 - r.y.y * A0223 + r.y.z * A0123) * dx;
    m.w.y =  (r.x.x * A1223 - r.x.y * A0223 + r.x.z * A0123) * dy;
    m.w.z = -(r.x.x * A1213 - r.x.y * A0213 + r.x.z * A0113) * dz;
    m.w.w =  (r.x.x * A1203 - r.x.y * A0203 + r.x.z * A0103) * dw;

    return m;
}

template<typename T> // Works only with rotation and translation matrices.
Matrix4GL_<T> Matrix4GL_<T>::FastInverse() const
{
    if(IsNullInstance())
        return Null;
    return Matrix4GL_<T>(x.x, y.x, z.x, 0, x.y, y.y, z.y, 0, x.z, y.z, z.z, 0,
                         -(x.x * w.x + x.y * w.y + x.z * w.z),
                         -(y.x * w.x + y.y * w.y + y.z * w.z),
                         -(z.x * w.x + z.y * w.y + z.z * w.z), 1);
}

template<typename T>
Matrix4GL_<T> operator*(const Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    Matrix4GL_<T> m;
    m.x.x = m1.x.x * m2.x.x + m1.y.x * m2.x.y + m1.z.x * m2.x.z + m1.w.x * m2.x.w;
    m.x.y = m1.x.y * m2.x.x + m1.y.y * m2.x.y + m1.z.y * m2.x.z + m1.w.y * m2.x.w;
    m.x.z = m1.x.z * m2.x.x + m1.y.z * m2.x.y + m1.z.z * m2.x.z + m1.w.z * m2.x.w;
    m.x.w = m1.x.w * m2.x.x + m1.y.w * m2.x.y + m1.z.w * m2.x.z + m1.w.w * m2.x.w;

    m.y.x = m1.x.x * m2.y.x + m1.y.x * m2.y.y + m1.z.x * m2.y.z + m1.w.x * m2.y.w;
    m.y.y = m1.x.y * m2.y.x + m1.y.y * m2.y.y + m1.z.y * m2.y.z + m1.w.y * m2.y.w;
    m.y.z = m1.x.z * m2.y.x + m1.y.z * m2.y.y + m1.z.z * m2.y.z + m1.w.z * m2.y.w;
    m.y.w = m1.x.w * m2.y.x + m1.y.w * m2.y.y + m1.z.w * m2.y.z + m1.w.w * m2.y.w;

    m.z.x = m1.x.x * m2.z.x + m1.y.x * m2.z.y + m1.z.x * m2.z.z + m1.w.x * m2.z.w;
    m.z.y = m1.x.y * m2.z.x + m1.y.y * m2.z.y + m1.z.y * m2.z.z + m1.w.y * m2.z.w;
    m.z.z = m1.x.z * m2.z.x + m1.y.z * m2.z.y + m1.z.z * m2.z.z + m1.w.z * m2.z.w;
    m.z.w = m1.x.w * m2.z.x + m1.y.w * m2.z.y + m1.z.w * m2.z.z + m1.w.w * m2.z.w;

    m.w.x = m1.x.x * m2.w.x + m1.y.x * m2.w.y + m1.z.x * m2.w.z + m1.w.x * m2.w.w;
    m.w.y = m1.x.y * m2.w.x + m1.y.y * m2.w.y + m1.z.y * m2.w.z + m1.w.y * m2.w.w;
    m.w.z = m1.x.z * m2.w.x + m1.y.z * m2.w.y + m1.z.z * m2.w.z + m1.w.z * m2.w.w;
    m.w.w = m1.x.w * m2.w.x + m1.y.w * m2.w.y + m1.z.w * m2.w.z + m1.w.w * m2.w.w;
    return m;
}

template<typename T>
Matrix4GL_<T>& operator*=(Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    return m1 = m1 * m2;
}

template<typename T>
Matrix4GL_<T> operator/(const Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    if(IsNull(m1) || IsNull(m2))
        return Null;
    Matrix4GL_<T> inv = m2.Inverse();
    return inv.IsNullInstance() ? Matrix4GL_<T>(Null) : m1 * inv;
}

template<typename T>
Matrix4GL_<T>& operator/=(Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    return m1 = m1 / m2;
}

template<typename T>
Point4_<T> operator*(const Point4_<T>& p, const Matrix4GL_<T>& m)
{
    return Point4_<T>(m.CX() ^ p, m.CY() ^ p, m.CZ() ^ p, m.CW() ^ p);
}

template<typename T>
Point4_<T>& operator*=(Point4_<T>& p, const Matrix4GL_<T>& m)
{
    return p = p * m;
}

template<typename T>
Point3_<T> operator*(const Point3_<T>& p, const Matrix4GL_<T>& m)
{
    return Point4_<T>(
        p.x * m.x.x + p.y * m.y.x + p.z * m.z.x + m.w.x,
        p.x * m.x.y + p.y * m.y.y + p.z * m.z.y + m.w.y,
        p.x * m.x.z + p.y * m.y.z + p.z * m.z.z + m.w.z,
        p.x * m.x.w + p.y * m.y.w + p.z * m.z.w + m.w.w).ToPoint3DAffine();
}


template<typename T>
Point3_<T>& operator*=(Point3_<T>& p, const Matrix4GL_<T>& m)
{
    return p = p * m;
}

template<typename T>
Point_<T> operator*(const Point_<T>& p, const Matrix4GL_<T>& m)
{
    return Point3_<T>(
        p.x * m.x.x + p.y * m.y.x + m.w.x,
        p.x * m.x.y + p.y * m.y.y + m.w.y,
        p.x * m.x.w + p.y * m.y.w + m.w.w).ToPointfAffine();
}

template<typename T>
Box3_<T> operator*(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    if(IsNull(box) || IsNull(m))
        return Null;
    Box3_<T> q(Null);
    for(const Point3_<T>& corner : box.GetCorners())
        q.Expand(corner * m);
    return q; // AABB
}

template<typename T>
Box3_<T> Transform(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    return box * m;
}

template<typename T>
Box3_<T> operator^(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    if(IsNull(box) || IsNull(m))
        return Null;

    Point3_<T> center = box.Center();
    Point3_<T> extent = box.Size() * T(0.5);

    Point3_<T> newcenter = center * m;
    Point3_<T> newextent;

    newextent.x = extent.x * abs(m.x.x) + extent.y * abs(m.y.x) + extent.z * abs(m.z.x);
    newextent.y = extent.x * abs(m.x.y) + extent.y * abs(m.y.y) + extent.z * abs(m.z.y);
    newextent.z = extent.x * abs(m.x.z) + extent.y * abs(m.y.z) + extent.z * abs(m.z.z);

    return Box3_<T>(newcenter - newextent, newcenter + newextent);
}

template<typename T>
Box3_<T> TransformAffine(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    return box ^ m;
}

template<typename T>
Box3_<T> operator%(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    return m.IsAffine() ? TransformAffine(box, m) : Transform(box, m);
}

template<typename T>
Box3_<T> OptimizedTransform(const Box3_<T>& box, const Matrix4GL_<T>& m)
{
    return box % m;
}

template<typename T>
Point_<T>& operator*=(Point_<T>& p, const Matrix4GL_<T>& m)
{
    return p = p * m;
}

template<typename T>
bool operator==(const Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    return m1.x == m2.x && m1.y == m2.y && m1.z == m2.z && m1.w == m2.w; // Useful in many cases. See IsEpsqual for fuzzy comparison
}

template<typename T>
bool operator!=(const Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2)
{
    return !(m1 == m2);
}

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Matrix4GL_<T>& m1, const Matrix4GL_<T>& m2, T epsilon = std::numeric_limits<T>::epsilon())
{
    return IsEpsqual(m1.x, m2.x, epsilon) && IsEpsqual(m1.y, m2.y, epsilon)
        && IsEpsqual(m1.z, m2.z, epsilon) && IsEpsqual(m1.w, m2.w, epsilon);
}

using MatrixGL = Matrix4GL_<float>;

template<typename T>
struct Ray3_ : Moveable<Ray3_<T>> {
    struct Hit : Moveable<Hit> {
        bool       hit;
        T          distance;
        Point3_<T> point;
        Point3_<T> normal;
        Point3_<T> barycentric;
        int        triangle;

        Hit() : hit(false), distance(std::numeric_limits<T>::max()), triangle(-1) {}
        Hit(const Nuller&) : hit(false), distance(std::numeric_limits<T>::max()), triangle(-1) {}

        void           Clear()                                              { hit = false; distance = std::numeric_limits<T>::max(); point.Clear(); normal.Clear(); barycentric.Clear(); triangle = -1; }
        void           SetNull()                                            { Clear(); }
        bool           IsNullInstance() const                               { return !hit; }

        operator       bool() const                                         { return hit; }

        Hit            Transformed(const Matrix4_<T>& m) const;
        Hit            Transformed(const Matrix4_<T>& m, const Point3_<T>& rayorigin) const;
        Hit            Transformed(const Matrix4GL_<T>& m) const;
        Hit            Transformed(const Matrix4GL_<T>& m, const Point3_<T>& rayorigin) const;

        friend Hit     operator*(const Hit& h, const Matrix4_<T>& m)        { return h.Transformed(m); }
        friend Hit&    operator*=(Hit& h, const Matrix4_<T>& m)             { return h = h.Transformed(m); }
        friend Hit     Transform(const Hit& h, const Matrix4_<T>& m)        { return h.Transformed(m); }

        friend Hit     operator*(const Hit& h, const Matrix4GL_<T>& m)      { return h.Transformed(m); }
        friend Hit&    operator*=(Hit& h, const Matrix4GL_<T>& m)           { return h = h.Transformed(m); }
        friend Hit     Transform(const Hit& h, const Matrix4GL_<T>& m)      { return h.Transformed(m); }

        friend bool    operator==(const Hit& a, const Hit& b)               { return (!a.hit && !b.hit) || (a.hit == b.hit && a.distance == b.distance && a.point == b.point && a.normal == b.normal && a.barycentric == b.barycentric && a.triangle == b.triangle); }
        friend bool    operator!=(const Hit& a, const Hit& b)               { return !(a == b); }
        friend bool    operator<(const Hit& a, const Hit& b)                { return a.hit != b.hit ? a.hit : (a.hit && a.distance < b.distance); }
        friend bool    operator>(const Hit& a, const Hit& b)                { return b < a; }
        friend bool    operator<=(const Hit& a, const Hit& b)               { return !(b < a); }
        friend bool    operator>=(const Hit& a, const Hit& b)               { return !(a < b); }

        friend Hit     Nvl(const Hit& a, const Hit& b)                      { return IsNull(a) ? b : a; }

        friend bool    IsEpsqual(const Hit& h1, const Hit& h2, T epsilon = std::numeric_limits<T>::epsilon())
        {
            if(h1.hit != h2.hit)
                return false;
            if(!h1.hit)
                return true;
            return abs(h1.distance - h2.distance) <= epsilon * max(T(1), max(abs(h1.distance), abs(h2.distance)))
                && IsEpsqual(h1.point, h2.point, epsilon)
                && IsEpsqual(h1.normal, h2.normal, epsilon)
                && IsEpsqual(h1.barycentric, h2.barycentric, epsilon)
                && h1.triangle == h2.triangle;
        }

        hash_t         GetHashValue() const                                 { return CombineHash(hit, distance, point, normal).Do(barycentric).Do(triangle); }
        String         ToString() const                                     { return hit ? Format("[hit: true, dist: %f, point: %s, normal: %s, tri: %d]", distance, point, normal, triangle) : String("[hit: false]"); }

        operator       Value() const                                        { return FitsSvoValue<Hit>() ? SvoToValue(*this) : RichToValue(*this); }
        Hit(const Value& src)                                               { *this = src.Get<Hit>(); }

        operator       Ref()                                                { return AsRef(*this); }

        void           Serialize(Stream& s)                                 { s % hit % distance % point % normal % barycentric % triangle; }
        void           Jsonize(JsonIO& jio)                                 { jio("hit", hit)("distance", distance)("point", point)("normal", normal)("barycentric", barycentric)("triangle", triangle); }
        void           Xmlize(XmlIO& xio)                                   { xio.Attr("hit", hit).Attr("distance", distance).Attr("triangle", triangle)("point", point)("normal", normal)("barycentric", barycentric); }

        int            Compare(const Hit&) const                            { NEVER(); return 0; }
        int            PolyCompare(const Value&) const                      { NEVER(); return 0; }
    };

    Point3_<T> origin;
    Point3_<T> direction;

    static_assert(std::is_floating_point<T>::value, "Upp::Ray3_<T>: T must be a floating point type");

    Ray3_()                                                                             {}
    Ray3_(const Point3_<T>& origin, const Point3_<T>& direction) : origin(origin), direction(direction) {}
    Ray3_(T ox, T oy, T oz, T dx, T dy, T dz) : origin(ox, oy, oz), direction(dx, dy, dz) {}
    Ray3_(const Nuller&)                                                                { SetNull(); }

    static Ray3_   FromPoints(const Point3_<T>& from, const Point3_<T>& to)             { return Ray3_(from, (to - from).Normalized()); }

    static Ray3_<T> UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4_<T>& mvp);
    static Ray3_<T> UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4GL_<T>& mvp);
    static Ray3_<T> UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4_<T>& projection, const Matrix4_<T>& modelview);
    static Ray3_<T> UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4GL_<T>& projection, const Matrix4GL_<T>& modelview);

    void           Clear()                                                              { origin.Clear(); direction.Clear(); }
    bool           IsZero() const                                                       { return origin.IsZero() && direction.IsZero(); }

    void           SetNull()                                                            { origin.SetNull(); direction.SetNull(); }
    bool           IsNullInstance() const                                               { return origin.IsNullInstance() || direction.IsNullInstance(); }

    Point3_<T>     At(T t) const                                                        { return origin + direction * t; }
    Point3_<T>     operator()(T t) const                                                { return At(t); }

    bool           IsUnit() const                                                       { return direction.IsUnit(); }
    Ray3_&         Normalize()                                                          { direction.Normalize(); return *this; }
    Ray3_          Normalized() const                                                   { return Ray3_(origin, direction.Normalized()); }

    void           Offset(T dx, T dy, T dz)                                             { origin.Offset(dx, dy, dz); }
    void           Offset(const Point3_<T>& p)                                          { origin += p; }
    Ray3_          Offseted(T dx, T dy, T dz) const                                     { return Ray3_(origin.Offseted(dx, dy, dz), direction); }
    Ray3_          Offseted(const Point3_<T>& p) const                                  { return Ray3_(origin + p, direction); }

    Point3_<T>     ClosestPointTo(const Point3_<T>& p) const;
    T              DistanceTo(const Point3_<T>& p) const                                { return ClosestPointTo(p).Distance(p); }

    Hit            IntersectPlane(const Point3_<T>& p, const Point3_<T>& normal, bool backface = false) const;
    Hit            IntersectSphere(const Point3_<T>& center, T radius) const;
    bool           IntersectsSphere(const Point3_<T>& center, T radius, T maxdist = std::numeric_limits<T>::max()) const;
    bool           Intersects(const Box3_<T>& box, T& tmin, T& tmax) const;
    bool           Intersects(const Box3_<T>& box, T maxdist = std::numeric_limits<T>::max()) const;
    Hit            Intersect(const Box3_<T>& box, T maxdist = std::numeric_limits<T>::max()) const;
    Hit            IntersectTriangle(const Point3_<T>& v0, const Point3_<T>& v1, const Point3_<T>& v2, bool backface = false, T maxdist = std::numeric_limits<T>::max()) const;
    bool           IntersectsTriangle(const Point3_<T>& v0, const Point3_<T>& v1, const Point3_<T>& v2, bool backface = false, T maxdist = std::numeric_limits<T>::max()) const;

    Ray3_&         operator+=(const Point3_<T>& p)                                      { origin += p; return *this; }
    Ray3_&         operator-=(const Point3_<T>& p)                                      { origin -= p; return *this; }

    friend Ray3_   operator+(const Ray3_& r)                                            { return r; }
    friend Ray3_   operator-(const Ray3_& r)                                            { return Ray3_(r.origin, -r.direction); }
    friend Ray3_   operator+(const Ray3_& r, const Point3_<T>& p)                       { return Ray3_(r.origin + p, r.direction); }
    friend Ray3_   operator-(const Ray3_& r, const Point3_<T>& p)                       { return Ray3_(r.origin - p, r.direction); }

    friend bool    operator==(const Ray3_& a, const Ray3_& b)                           { return a.origin == b.origin && a.direction == b.direction; }
    friend bool    operator!=(const Ray3_& a, const Ray3_& b)                           { return !(a == b); }

    friend Ray3_   Nvl(const Ray3_& a, const Ray3_& b)                                  { return IsNull(a) ? b : a; }

    hash_t         GetHashValue() const                                                 { return CombineHash(origin, direction); }
    String         ToString() const                                                     { return Format("[origin: %s, direction: %s]", origin, direction); }

    operator       Value() const                                                        { return FitsSvoValue<Ray3_>() ? SvoToValue(*this) : RichToValue(*this); }
    Ray3_(const Value& src)                                                             { *this = src.Get<Ray3_>(); }

    operator       Ref()                                                                { return AsRef(*this); }

    void           Serialize(Stream& s)                                                 { s % origin % direction; }
    void           Jsonize(JsonIO& jio)                                                 { jio("origin", origin)("direction", direction); }
    void           Xmlize(XmlIO& xio)                                                   { xio("origin", origin)("direction", direction); }

    int            Compare(const Ray3_&) const                                          { NEVER(); return 0; }
    int            PolyCompare(const Value&) const                                      { NEVER(); return 0; }
};

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::Hit::Transformed(const Matrix4_<T>& m) const
{
    if(!hit || IsNull(m))
        return Null;

    Matrix4_<T> inv = m.Inverse();
    if(IsNull(inv))
        return Null;

    Hit res = *this;
    res.point = point * m;
    if(IsNull(res.point))
        return Null;
    // Approximate under non-uniform scale; prefer the rayorigin overload when exact distance is required.
    res.distance = distance * (Point4_<T>(normal, 0) * m).ToPoint3D().Length();

    Point3_<T> n(
        normal ^ inv.x.ToPoint3D(),
        normal ^ inv.y.ToPoint3D(),
        normal ^ inv.z.ToPoint3D()
    );
    Point3_<T> nn = n.Normalized();
    if(nn.IsNullInstance())
        return Null;
    res.normal = nn;

    return res;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::Hit::Transformed(const Matrix4_<T>& m, const Point3_<T>& rayorigin) const
{
    Hit res = Transformed(m);
    if(res)
        res.distance = res.point.Distance(rayorigin);
    return res;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::Hit::Transformed(const Matrix4GL_<T>& m) const
{
    if(!hit || IsNull(m))
        return Null;

    Matrix4GL_<T> inv = m.Inverse();
    if(IsNull(inv))
        return Null;

    Hit res = *this;
    res.point = point * m;
    if(IsNull(res.point))
        return Null;
    // Approximate under non-uniform scale; prefer the rayorigin overload when exact distance is required.
    res.distance = distance * (Point4_<T>(normal, 0) * m).ToPoint3D().Length();

    Point3_<T> n(
        normal ^ inv.x.ToPoint3D(),
        normal ^ inv.y.ToPoint3D(),
        normal ^ inv.z.ToPoint3D()
    );
    Point3_<T> nn = n.Normalized();
    if(nn.IsNullInstance())
        return Null;
    res.normal = nn;

    return res;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::Hit::Transformed(const Matrix4GL_<T>& m, const Point3_<T>& rayorigin) const
{
    Hit res = Transformed(m);
    if(res)
        res.distance = res.point.Distance(rayorigin);
    return res;
}

template <typename T, typename M>
Ray3_<T> UnProject3_(const Point_<T>& p, const Rect_<T>& viewport, const M& mvp)
{
    if(IsNull(p) || IsNull(viewport) || viewport.IsEmpty() || IsNull(mvp))
        return Null;

    M inv = mvp.Inverse();
    if(IsNull(inv))
        return Null;

    T nx = (T(2) * (p.x - viewport.left) / viewport.GetWidth()) - T(1);
    T ny = T(1) - (T(2) * (p.y - viewport.top) / viewport.GetHeight());

    Point4_<T> p0 = Point4_<T>(nx, ny, T(-1), T(1)) * inv;
    Point4_<T> p1 = Point4_<T>(nx, ny, T(1), T(1)) * inv;

    constexpr T eps = std::numeric_limits<T>::epsilon();
    if(!IsFin(p0.w) || !IsFin(p1.w) || abs(p0.w) <= eps || abs(p1.w) <= eps)
        return Null;

    return Ray3_<T>::FromPoints(
        Point3_<T>(p0.x / p0.w, p0.y / p0.w, p0.z / p0.w),
        Point3_<T>(p1.x / p1.w, p1.y / p1.w, p1.z / p1.w)
    );
}

template <typename T>
Ray3_<T> Ray3_<T>::UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4_<T>& mvp)
{
    return UnProject3_(p, viewport, mvp);
}

template <typename T>
Ray3_<T> Ray3_<T>::UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4GL_<T>& mvp)
{
    return UnProject3_(p, viewport, mvp);
}

template <typename T>
Ray3_<T> Ray3_<T>::UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4_<T>& projection, const Matrix4_<T>& modelview)
{
    return UnProject(p, viewport, modelview * projection);
}

template <typename T>
Ray3_<T> Ray3_<T>::UnProject(const Point_<T>& p, const Rect_<T>& viewport, const Matrix4GL_<T>& projection, const Matrix4GL_<T>& modelview)
{
    return UnProject(p, viewport, projection * modelview);
}

template<typename T>
Point3_<T> Ray3_<T>::ClosestPointTo(const Point3_<T>& p) const
{
    Point3_<T> dir = direction.IsUnit() ? direction : direction.Normalized();
    if(dir.IsNullInstance())
        return origin;
    T t = max(T(0), (p - origin) ^ dir);
    return origin + dir * t;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::IntersectPlane(const Point3_<T>& p, const Point3_<T>& normal, bool backface) const
{
    if(IsNullInstance() || normal.IsNullInstance())
        return Null;

    Point3_<T> n = normal.IsUnit() ? normal : normal.Normalized();
    if(n.IsNullInstance())
        return Null;

    T denom = direction ^ n;
    T eps = std::numeric_limits<T>::epsilon();
    if(backface ? abs(denom) <= eps : denom >= -eps)
        return Null;

    T t = ((p - origin) ^ n) / denom;
    if(t < T(0))
        return Null;

    Hit res;
    res.hit = true;
    res.distance = t;
    res.point = At(t);
    res.normal = denom < T(0) ? n : -n;
    return res;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::IntersectSphere(const Point3_<T>& center, T radius) const
{
    if(IsNullInstance() || radius <= T(0))
        return Null;

    Point3_<T> dir = direction.IsUnit() ? direction : direction.Normalized();
    if(dir.IsNullInstance())
        return Null;

    Point3_<T> oc = origin - center;
    T b = oc ^ dir;
    T c = oc.Squared() - radius * radius;
    T disc = b * b - c;
    if(disc < T(0))
        return Null;

    T sq = sqrt(disc);
    T t = -b - sq;
    if(t < T(0))
        t = -b + sq;
    if(t < T(0))
        return Null;

    Hit res;
    res.hit = true;
    res.distance = t;
    res.point = origin + dir * t;
    res.normal = (res.point - center).Normalized();
    return res;
}

template<typename T>
bool Ray3_<T>::IntersectsSphere(const Point3_<T>& center, T radius, T maxdist) const
{
    Hit h = IntersectSphere(center, radius);
    return h && h.distance <= maxdist;
}

template<typename T>
bool Ray3_<T>::Intersects(const Box3_<T>& box, T& tmin, T& tmax) const
{
    constexpr T eps = std::numeric_limits<T>::epsilon();
    if(IsNull(box) || IsNullInstance() || direction.AbsMax() <= eps)
        return false;

    T lo = T(0);
    T hi = std::numeric_limits<T>::max();

    auto slab = [&](T o, T d, T blo, T bhi) -> bool {
        if(abs(d) <= eps)
            return o >= blo && o <= bhi;
        T inv = T(1) / d;
        T t1 = (blo - o) * inv;
        T t2 = (bhi - o) * inv;
        if(t1 > t2)
            Swap(t1, t2);
        lo = max(lo, t1);
        hi = min(hi, t2);
        return lo <= hi;
    };

    if(!slab(origin.x, direction.x, box.lo.x, box.hi.x)
    || !slab(origin.y, direction.y, box.lo.y, box.hi.y)
    || !slab(origin.z, direction.z, box.lo.z, box.hi.z))
        return false;

    tmin = lo;
    tmax = hi;
    return true;
}

template<typename T>
bool Ray3_<T>::Intersects(const Box3_<T>& box, T maxdist) const
{
    T tmin, tmax;
    return Intersects(box, tmin, tmax) && tmin <= maxdist;
}

template <typename T>
typename Ray3_<T>::Hit Ray3_<T>::Intersect(const Box3_<T>& box, T maxdist) const
{
    constexpr T eps = std::numeric_limits<T>::epsilon();
    if(IsNullInstance() || IsNull(box) || maxdist < T(0) || direction.AbsMax() <= eps)
        return Null;

    T tmin = std::numeric_limits<T>::lowest();
    T tmax = std::numeric_limits<T>::max();
    Point3_<T> nmin(0, 0, 0);
    Point3_<T> nmax(0, 0, 0);

    auto slab = [&](T o, T d, T lo, T hi, const Point3_<T>& axis) -> bool {
        if(abs(d) <= eps)
            return o >= lo && o <= hi;

        T invd = T(1) / d;
        T t1 = (lo - o) * invd;
        T t2 = (hi - o) * invd;
        Point3_<T> n1 = -axis;
        Point3_<T> n2 = axis;

        if(t1 > t2) {
            Swap(t1, t2);
            Swap(n1, n2);
        }
        if(t1 > tmin) {
            tmin = t1;
            nmin = n1;
        }
        if(t2 < tmax) {
            tmax = t2;
            nmax = n2;
        }
        return tmin <= tmax;
    };

    if(!slab(origin.x, direction.x, box.lo.x, box.hi.x, Point3_<T>(1, 0, 0))
    || !slab(origin.y, direction.y, box.lo.y, box.hi.y, Point3_<T>(0, 1, 0))
    || !slab(origin.z, direction.z, box.lo.z, box.hi.z, Point3_<T>(0, 0, 1)))
        return Null;

    if(tmax < T(0))
        return Null;

    T t = tmin >= T(0) ? tmin : tmax;
    if(t > maxdist)
        return Null;

    Hit h;
    h.hit = true;
    h.distance = t;
    h.point = At(t);
    h.normal = tmin >= T(0) ? nmin : nmax;
    return h;
}

template<typename T>
typename Ray3_<T>::Hit Ray3_<T>::IntersectTriangle(const Point3_<T>& v0, const Point3_<T>& v1, const Point3_<T>& v2, bool backface, T maxdist) const
{
    if(IsNullInstance() || IsNull(v0) || IsNull(v1) || IsNull(v2) || maxdist < T(0))
        return Null;
    Point3_<T> e1 = v1 - v0;
    Point3_<T> e2 = v2 - v0;
    Point3_<T> pv = direction % e2;
    T det = e1 ^ pv;
    T eps = std::numeric_limits<T>::epsilon();
    T sc = e1.Length() * e2.Length() * direction.Length();
    if(sc == T(0))
        return Null;
    T de = eps * sc;

    if(backface) {
        if(abs(det) <= de)
            return Null;
    }
    else {
        if(det <= de)
            return Null;
    }

    T inv = T(1) / det;
    Point3_<T> tv = origin - v0;
    T u = (tv ^ pv) * inv;
    if(u < T(0) || u > T(1))
        return Null;

    Point3_<T> qv = tv % e1;
    T v = (direction ^ qv) * inv;
    if(v < T(0) || u + v > T(1))
        return Null;

    T dist = (e2 ^ qv) * inv;
    if(dist <= eps || dist > maxdist)
        return Null;

    Hit res;
    res.hit = true;
    res.distance = dist;
    res.point = At(dist);
    res.barycentric = Point3_<T>(T(1) - u - v, u, v);
    res.normal = det > T(0) ? Normal(v0, v1, v2) : Normal(v0, v2, v1);
    return res;
}

template<typename T>
bool Ray3_<T>::IntersectsTriangle(const Point3_<T>& v0, const Point3_<T>& v1, const Point3_<T>& v2, bool backface, T maxdist) const
{
    return IntersectTriangle(v0, v1, v2, backface, maxdist).hit;
}

template<typename T>
Ray3_<T> operator*(const Ray3_<T>& ray, const Matrix4_<T>& m)
{
    if(IsNull(ray) || IsNull(m))
        return Null;
    Point3_<T> orig = ray.origin * m;
    if(IsNull(orig))
        return Null;
    Point3_<T> dir = m.IsAffine()
        ? (Point4_<T>(ray.direction, 0) * m).ToPoint3D()
        : ((ray.origin + ray.direction) * m - orig);
    Point3_<T> ndir = dir.Normalized();
    if(ndir.IsNullInstance())
        return Null;
    return Ray3_<T>(orig, ndir);
}

template<typename T>
Ray3_<T>& operator*=(Ray3_<T>& ray, const Matrix4_<T>& m)
{
    return ray = ray * m;
}

template<typename T>
Ray3_<T> Transform(const Ray3_<T>& ray, const Matrix4_<T>& m)
{
    return ray * m;
}

template<typename T>
Ray3_<T> operator*(const Ray3_<T>& ray, const Matrix4GL_<T>& m)
{
    if(IsNull(ray) || IsNull(m))
        return Null;
    Point3_<T> orig = ray.origin * m;
    if(IsNull(orig))
        return Null;
    Point3_<T> dir = m.IsAffine()
        ? (Point4_<T>(ray.direction, 0) * m).ToPoint3D()
        : ((ray.origin + ray.direction) * m - orig);
    Point3_<T> ndir = dir.Normalized();
    if(ndir.IsNullInstance())
        return Null;
    return Ray3_<T>(orig, ndir);
}

template<typename T>
Ray3_<T>& operator*=(Ray3_<T>& ray, const Matrix4GL_<T>& m)
{
    return ray = ray * m;
}

template<typename T>
Ray3_<T> Transform(const Ray3_<T>& ray, const Matrix4GL_<T>& m)
{
    return ray * m;
}

template<typename T>
bool IsEpsqual(const Ray3_<T>& r1, const Ray3_<T>& r2, T epsilon = std::numeric_limits<T>::epsilon())
{
    return IsEpsqual(r1.origin, r2.origin, epsilon) && IsEpsqual(r1.direction, r2.direction, epsilon);
}

using Ray3D = Ray3_<float>;

template<typename T>
struct Quaternion_ : Moveable<Quaternion_<T>> {
    T x, y, z, w;

    static_assert(std::is_floating_point<T>::value, "Upp::Quaternion_<T>: T must be a floating point type");

    Quaternion_() : x(0), y(0), z(0), w(1)                                     {}
    Quaternion_(T x, T y, T z, T w) : x(x), y(y), z(z), w(w)                   {}
    Quaternion_(const Nuller&)                                                 { SetNull(); }

    void               Clear()                                                 { x = y = z = 0; w = 1; }
    bool               IsZero() const                                          { return x == 0 && y == 0 && z == 0 && w == 0; }

    void               SetNull()                                               { x = y = z = w = Null; }
    bool               IsNullInstance() const                                  { return UPP::IsNull(w); }

    void               SetFromAxisAngle(const Point3_<T>& axis, T angle);
    T                  Length() const                                          { return sqrt((x * x) + (y * y) + (z * z) + (w * w)); }
    Quaternion_<T>&    Normalize();
    Quaternion_<T>     Normalized() const;
    Quaternion_<T>     Conjugate() const                                       { return Quaternion_<T>(-x, -y, -z, w); }
    Quaternion_<T>     operator*(const Quaternion_<T>& q) const;
    Point3_<T>         Rotate(const Point3_<T>& p) const;
    Ray3_<T>           Rotate(const Ray3_<T>& r) const                         { return IsNull(r) ? Ray3_<T>(Null) : Ray3_<T>(Rotate(r.origin), Rotate(r.direction)); }

    Matrix4_<T>        GetMatrix() const;
    Matrix4GL_<T>      GetMatrixGL() const;

    static Quaternion_<T> Slerp(const Quaternion_<T>& qa, const Quaternion_<T>& qb, T t);

    friend bool        operator==(const Quaternion_& a, const Quaternion_& b)  { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
    friend bool        operator!=(const Quaternion_& a, const Quaternion_& b)  { return !(a == b); }

    hash_t             GetHashValue() const                                    { return CombineHash(x, y, z, w); }

    String             ToString() const                                        { return Format("[x: %f, y: %f, z: %f, w: %f]", x, y, z, w); }

    operator           Value() const                                           { return FitsSvoValue<Quaternion_>() ? SvoToValue(*this) : RichToValue(*this); }
    Quaternion_(const Value& src)                                              { *this = src.Get<Quaternion_>(); }

    operator           Ref()                                                   { return AsRef(*this); }

    void               Serialize(Stream& s)                                    { s % x % y % z % w; }
    void               Jsonize(JsonIO& jio)                                    { jio("x", x)("y", y)("z", z)("w", w); }
    void               Xmlize(XmlIO& xio)                                      { xio.Attr("x", x).Attr("y", y).Attr("z", z).Attr("w", w); }

    int                Compare(const Quaternion_&) const                       { NEVER(); return 0; }
    int                PolyCompare(const Value&) const                         { NEVER(); return 0; }
};

template<typename T>
void Quaternion_<T>::SetFromAxisAngle(const Point3_<T>& axis, T angle)
{
    Point3_<T> ax = axis.IsUnit() ? axis : axis.Normalized();
    if(ax.IsNullInstance()) {
        Clear();
        return;
    }
    T halfa = angle * T(0.5);
    T sa = sin(halfa);

    x = ax.x * sa;
    y = ax.y * sa;
    z = ax.z * sa;
    w = cos(halfa);
}

template<typename T>
Quaternion_<T>& Quaternion_<T>::Normalize()
{
    if(IsNullInstance())
        return *this;
    T m = max(max(max(abs(x), abs(y)), abs(z)), abs(w));
    if(m > T(0) && IsFin(m)) {
        T sx = x / m, sy = y / m, sz = z / m, sw = w / m;
        T len = sqrt(sx * sx + sy * sy + sz * sz + sw * sw);
        if(len > T(0) && IsFin(len)) {
            x = sx / len;
            y = sy / len;
            z = sz / len;
            w = sw / len;
        }
    }
    return *this;
}

template<typename T>
Quaternion_<T> Quaternion_<T>::Normalized() const
{
    if(IsNullInstance())
        return Null;
    T m = max(max(max(abs(x), abs(y)), abs(z)), abs(w));
    if(m == T(0) || !IsFin(m))
        return Null;
    T sx = x / m, sy = y / m, sz = z / m, sw = w / m;
    T len = sqrt(sx * sx + sy * sy + sz * sz + sw * sw);
    return (len > T(0) && IsFin(len)) ? Quaternion_<T>(sx / len, sy / len, sz / len, sw / len) : Null;
}

template<typename T>
Quaternion_<T> Quaternion_<T>::operator*(const Quaternion_<T>& q) const
{
    Quaternion_<T> res;
    res.w = (w * q.w) - (x * q.x) - (y * q.y) - (z * q.z);
    res.x = (w * q.x) + (x * q.w) + (y * q.z) - (z * q.y);
    res.y = (w * q.y) - (x * q.z) + (y * q.w) + (z * q.x);
    res.z = (w * q.z) + (x * q.y) - (y * q.x) + (z * q.w);
    return res;
}

template<typename T>
Point3_<T> Quaternion_<T>::Rotate(const Point3_<T>& p) const
{
    if(IsNullInstance() || p.IsNullInstance())
        return Null;
    T px = p.x;
    T py = p.y;
    T pz = p.z;

    T ix =  (w * px) + (y * pz) - (z * py);
    T iy =  (w * py) + (z * px) - (x * pz);
    T iz =  (w * pz) + (x * py) - (y * px);
    T iw = -(x * px) - (y * py) - (z * pz);

    Point3_<T> res;
    res.x = (ix * w) + (iw * -x) + (iy * -z) - (iz * -y);
    res.y = (iy * w) + (iw * -y) + (iz * -x) - (ix * -z);
    res.z = (iz * w) + (iw * -z) + (ix * -y) - (iy * -x);

    return res;
}

template<typename T>
Matrix4_<T> Quaternion_<T>::GetMatrix() const
{
    Matrix4_<T> m;
    T xx = x * x, xy = x * y, xz = x * z, xw = x * w;
    T yy = y * y, yz = y * z, yw = y * w;
    T zz = z * z, zw = z * w;

    m.x.x = (T) 1 - (T) 2 * (yy + zz);
    m.x.y = (T) 2 * (xy + zw);
    m.x.z = (T) 2 * (xz - yw);
    m.x.w = (T) 0;

    m.y.x = (T) 2 * (xy - zw);
    m.y.y = (T) 1 - (T) 2 * (xx + zz);
    m.y.z = (T) 2 * (yz + xw);
    m.y.w = (T) 0;

    m.z.x = (T) 2 * (xz + yw);
    m.z.y = (T) 2 * (yz - xw);
    m.z.z = (T) 1 - (T) 2 * (xx + yy);
    m.z.w = (T) 0;

    m.w.x = (T) 0;
    m.w.y = (T) 0;
    m.w.z = (T) 0;
    m.w.w = (T) 1;

    return m;
}

template<typename T>
Matrix4GL_<T> Quaternion_<T>::GetMatrixGL() const
{
    Matrix4GL_<T> m;
    T xx = x * x, xy = x * y, xz = x * z, xw = x * w;
    T yy = y * y, yz = y * z, yw = y * w;
    T zz = z * z, zw = z * w;

    m.x.x = (T) 1 - (T) 2 * (yy + zz);
    m.x.y = (T) 2 * (xy + zw);
    m.x.z = (T) 2 * (xz - yw);
    m.x.w = (T) 0;

    m.y.x = (T) 2 * (xy - zw);
    m.y.y = (T) 1 - (T) 2 * (xx + zz);
    m.y.z = (T) 2 * (yz + xw);
    m.y.w = (T) 0;

    m.z.x = (T) 2 * (xz + yw);
    m.z.y = (T) 2 * (yz - xw);
    m.z.z = (T) 1 - (T) 2 * (xx + yy);
    m.z.w = (T) 0;

    m.w.x = (T) 0;
    m.w.y = (T) 0;
    m.w.z = (T) 0;
    m.w.w = (T) 1;

    return m;
}

template<typename T>
Quaternion_<T> Quaternion_<T>::Slerp(const Quaternion_<T>& qa, const Quaternion_<T>& qb, T t)
{
    if(qa.IsNullInstance() || qb.IsNullInstance())
        return Null;
    Quaternion_<T> qm;

    T costh = (qa.x * qb.x) + (qa.y * qb.y) + (qa.z * qb.z) + (qa.w * qb.w);

    Quaternion_<T> tgt = qb;
    if(costh < (T) 0) {
        tgt.x = -qb.x;
        tgt.y = -qb.y;
        tgt.z = -qb.z;
        tgt.w = -qb.w;
        costh = -costh;
    }

    if(costh >= (T) 0.999) {
        qm.x = qa.x + t * (tgt.x - qa.x);
        qm.y = qa.y + t * (tgt.y - qa.y);
        qm.z = qa.z + t * (tgt.z - qa.z);
        qm.w = qa.w + t * (tgt.w - qa.w);
        qm.Normalize();
        return qm;
    }

    T halfth = acos(costh);
    T sinth = sqrt((T) 1 - costh * costh);

    T ra = sin(((T) 1 - t) * halfth) / sinth;
    T rb = sin(t * halfth) / sinth;

    qm.x = (qa.x * ra) + (tgt.x * rb);
    qm.y = (qa.y * ra) + (tgt.y * rb);
    qm.z = (qa.z * ra) + (tgt.z * rb);
    qm.w = (qa.w * ra) + (tgt.w * rb);

    return qm;
}

template<typename T> // Fuzzy comparison
bool IsEpsqual(const Quaternion_<T>& q1, const Quaternion_<T>& q2, T epsilon = std::numeric_limits<T>::epsilon())
{
    static_assert(std::is_floating_point<T>::value, "IsEpsqual: T must be a floating-point type");

    const auto Epsqual = [epsilon](T a, T b) {
        return abs(a - b) <= epsilon * max(T(1), max(abs(a), abs(b)));
    };

    return Epsqual(q1.x, q2.x) && Epsqual(q1.y, q2.y) && Epsqual(q1.z, q2.z) && Epsqual(q1.w, q2.w);
}

using Quaternion = Quaternion_<float>;
}
#endif