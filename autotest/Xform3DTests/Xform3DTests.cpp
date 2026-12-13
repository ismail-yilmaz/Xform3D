#include <Xform3D/Xform3D.h>

using namespace Upp;

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, bool>::type
IsEpsqual(T a, T b, T epsilon = std::numeric_limits<T>::epsilon())
{
	return std::abs(a - b) <= epsilon * max(T(1), max(std::abs(a), std::abs(b)));
}

void TestPoint3D()
{
	const float eps = std::numeric_limits<float>::epsilon();
	const float invsqrt2 = 1.0f / sqrt(2.0f);
	const float halfpi = float(M_PI) * 0.5f;

	Point3D p1(1, 2, 3);
	Point3D p2(2, 4, 6);
	Point3D zero;

	// Component access, zero, null
	ASSERT(p1.x == 1 && p1.y == 2 && p1.z == 3);
	ASSERT(zero.IsZero());
	Point3D n = Null;
	ASSERT(IsNull(n));
	ASSERT(Nvl(n, p1) == p1);
	Point3D c = p1;
	c.Clear();
	ASSERT(c.IsZero());
	c = p1;
	c.SetNull();
	ASSERT(IsNull(c));

	// Check unit vector
	ASSERT(Point3D(1, 0, 0).IsUnit());
	ASSERT(Point3D(invsqrt2, invsqrt2, 0).IsUnit());
	ASSERT(p1.Normalized().IsUnit());
	ASSERT(IsNull(zero.Normalized()));
	ASSERT(IsNull(n.ToPointfAffine()));

	// Constructors and assignment from Point_<float> / Point4D
	ASSERT(Point3D(Point_<float>(1, 2)) == Point3D(1, 2, 0));
	ASSERT(Point3D(Point_<float>(1, 2), 3) == p1);
	Point3D from2d;
	from2d = Point_<float>(4, 5);
	ASSERT(from2d == Point3D(4, 5, 0));
	Point3D from4d;
	from4d = Point4D(1, 2, 3, 9);
	ASSERT(from4d == p1);

	// Basic math and compound operators
	ASSERT(p2 - p1 == p1);
	ASSERT(p1 + p1 == p2);
	ASSERT(+p1 == p1);
	ASSERT(-p1 + p1 == zero);
	ASSERT(p1 * 2.0f == p2);
	ASSERT(p2 / 2.0f == p1);
	ASSERT(p1 * Point3D(2, 2, 2) == p2);
	ASSERT(p2 / Point3D(2, 2, 2) == p1);
	ASSERT(p1 + 1.0f == Point3D(2, 3, 4));
	ASSERT(p2 - 1.0f == Point3D(1, 3, 5));

	Point3D m = p1;
	m += p1;     ASSERT(m == p2);
	m -= p1;     ASSERT(m == p1);
	m += 1.0f;   ASSERT(m == Point3D(2, 3, 4));
	m -= 1.0f;   ASSERT(m == p1);
	m *= 2.0f;   ASSERT(m == p2);
	m /= 2.0f;   ASSERT(m == p1);
	m *= p2;     ASSERT(m == Point3D(2, 8, 18));
	m /= p2;     ASSERT(m == p1);
	++m;         ASSERT(m == Point3D(2, 3, 4));
	--m;         ASSERT(m == p1);
	ASSERT(min(p1, p2) == p1);
	ASSERT(max(p1, p2) == p2);
	ASSERT(p1 != p2);

	// ToPointf / ToPointfAffine
	ASSERT(p1.ToPointf() == Pointf(1, 2));
	ASSERT(Point3D(10, 20, 10).ToPointfAffine() == Pointf(1, 2));
	ASSERT(IsNull(Point3D(10, 20, 0).ToPointfAffine()));

	// Dot, cross, determinant, normal
	ASSERT((p1 ^ p2) == 28);
	ASSERT(DotProduct(p1, p2) == 28);
	ASSERT((p1 % Point3D(4, 5, 6)) == Point3D(-3, 6, -3));
	ASSERT(CrossProduct(p1, Point3D(4, 5, 6)) == Point3D(-3, 6, -3));
	ASSERT(Determinant(Point3D(1, 0, 0), Point3D(0, 1, 0), Point3D(0, 0, 1)) == 1);
	ASSERT(Normal(Point3D(1, 0, 0), Point3D(0, 1, 0)) == Point3D(0, 0, 1));
	ASSERT(Normal(Point3D(0, 0, 0), Point3D(2, 0, 0), Point3D(0, 3, 0)) == Point3D(0, 0, 1));
	ASSERT(IsNull(Normal(Point3D(0, 0, 0), Point3D(1, 0, 0), Point3D(2, 0, 0))));

	// FarthestAxis and FarthestAxisIndex (including ties, zero, null)
	ASSERT(Point3D(1, 2, 10).FarthestAxis() == Point3D(0, 0, 1));
	ASSERT(Point3D(1, 2, 10).FarthestAxisIndex() == 2);
	ASSERT(Point3D(5, -5, 2).FarthestAxisIndex() == 0);
	ASSERT(Point3D(1, -5, 5).FarthestAxisIndex() == 1);
	ASSERT(zero.FarthestAxis() == Point3D(1, 0, 0));
	ASSERT(zero.FarthestAxisIndex() == 0);
	ASSERT(n.FarthestAxisIndex() == 0);

	// Min/Max, swizzles, polar, directions
	ASSERT(Point3D(-1, 2, -3).Min() == -3);
	ASSERT(Point3D(-1, 2, -3).Max() == 2);
	ASSERT(Point3D(-1, 2, -3).AbsMin() == 1);
	ASSERT(Point3D(-1, 2, -3).AbsMax() == 3);
	ASSERT(p1.XY() == Point_<float>(1, 2) && p1.YX() == Point_<float>(2, 1));
	ASSERT(p1.YZ() == Point_<float>(2, 3) && p1.ZY() == Point_<float>(3, 2));
	ASSERT(p1.ZX() == Point_<float>(3, 1) && p1.XZ() == Point_<float>(1, 3));
	ASSERT(IsEpsqual(PolarXY(0.0f), Point3D(1, 0, 0), 4 * eps));
	ASSERT(IsEpsqual(PolarYZ(0.0f), Point3D(0, 1, 0), 4 * eps));
	ASSERT(IsEpsqual(PolarXZ(0.0f), Point3D(0, 0, 1), 4 * eps));
	ASSERT(PolarXY(1.23f).IsUnit() && PolarYZ(1.23f).IsUnit() && PolarXZ(1.23f).IsUnit());
	ASSERT(IsEpsqual(Point3D(0, 1, 0).XYDirection(), halfpi, 4 * eps));
	ASSERT(IsEpsqual(Point3D(0, 0, 1).YZDirection(), halfpi, 4 * eps));
	ASSERT(IsEpsqual(Point3D(1, 0, 0).ZXDirection(), halfpi, 4 * eps));

	// Mid, Length, UnitVector
	ASSERT(Mid(zero, p2) == p1);
	ASSERT(Mid(zero, Point3D(4, 0, 0), 0.25f) == Point3D(1, 0, 0));
	ASSERT(IsEpsqual(Length(p1, 5.0f).Length(), 5.0f, 8 * eps));
	ASSERT(UnitVector(p1).IsUnit());
	ASSERT(IsNull(UnitVector(zero)));
	ASSERT(IsNull(UnitVector(n)));

	// Normalize (in-place and copy)
	ASSERT(IsEpsqual(p1.Normalized().Length(), 1.0f, 4 * eps));
	Point3D pn = p1;
	pn.Normalize();
	ASSERT(pn.IsUnit());

	// Offset
	ASSERT(p1.Offseted(1, 1, 1) == Point3D(2, 3, 4));
	Point3D po_off = p1;
	po_off.Offset(1, 1, 1);
	ASSERT(po_off == Point3D(2, 3, 4));

	// Distance and line-plane Intersect
	ASSERT(Point3D(0, 0, 0).Distance(Point3D(3, 4, 0)) == 5.0f);
	ASSERT(Point3D(2, 0, 0).DistanceToLine(zero, Point3D(0, 1, 0)) == 2.0f);
	ASSERT(Point3D(2, 0, 0).DistanceToLine(zero, Point3D(0, 5, 0)) == 2.0f);
	ASSERT(IsNull(Point3D(2, 0, 0).DistanceToLine(zero, zero)));
	ASSERT(Point3D(0, 0, 5).DistanceToPlane(zero, Point3D(0, 0, 1)) == 5.0f);
	ASSERT(Point3D(0, 0, 5).DistanceToPlane(zero, Point3D(1, 0, 0), Point3D(0, 1, 0)) == 5.0f);
	ASSERT(IsNull(Point3D(0, 0, 5).DistanceToPlane(zero, Point3D(1, 0, 0), Point3D(2, 0, 0))));
	ASSERT(Intersect(zero, Point3D(0, 0, 1), Point3D(1, 2, 5), Point3D(1, 2, -5)) == Point3D(1, 2, 0));
	ASSERT(IsNull(Intersect(zero, Point3D(0, 0, 1), Point3D(0, 0, 5), Point3D(1, 0, 5))));
	ASSERT(IsNull(Intersect(zero, Point3D(0, 0, 1), p1, p1)));

	// Orthogonal / Orthonormal (axis-aligned and general)
	Point3D po(1, 2, 3);
	Point3D against(0, 1, 0);
	ASSERT(IsEpsqual(Orthogonal(po, against) ^ against, 0.0f));
	ASSERT(IsEpsqual(Orthogonal(Point3D(1, 0, 3), against), Point3D(1, 0, 3)));
	ASSERT(IsEpsqual(Orthogonal(Point3D(0, 2, 0), against), zero));
	ASSERT(IsEpsqual(Orthonormal(po, against).Length(), 1.0f, 4 * eps));
	ASSERT(IsEpsqual(Orthonormal(po, against) ^ against, 0.0f, 4 * eps));

	Point3D gen_against(1, 1, 0);
	ASSERT(IsEpsqual(Orthogonal(po, gen_against) ^ gen_against, 0.0f, 8 * eps));
	ASSERT(Orthonormal(po, gen_against).IsUnit());
	ASSERT(IsEpsqual(Orthonormal(po, gen_against) ^ gen_against, 0.0f, 8 * eps));

	// Hash, Value, Ref
	ASSERT(p1.GetHashValue() == CombineHash(p1.x, p1.y, p1.z));
	Value vp = p1;
	Point3D pv = vp;
	ASSERT(pv == p1);
	Ref rp = p1;
	ASSERT(rp.GetValue().To<Point3D>() == p1);

	// Binary, JSON, XML serialization
	String bin = StoreAsString(p1);
	Point3D pb;
	ASSERT(LoadFromString(pb, bin));
	ASSERT(pb == p1);

	String json = StoreAsJson(p1);
	Point3D pj;
	ASSERT(LoadFromJson(pj, json));
	ASSERT(pj == p1);

	String xml = StoreAsXML(p1, "Point3D");
	Point3D px;
	ASSERT(LoadFromXML(px, xml));
	ASSERT(px == p1);

	LOG("Point3D: All tests passed.");
}

void TestPoint4D()
{
	const float eps = std::numeric_limits<float>::epsilon();
	const float invsqrt2 = 1.0f / sqrt(2.0f);
	const float halfpi = float(M_PI) * 0.5f;

	Point4D p1(1, 2, 3, 1);
	Point4D p2(2, 4, 6, 2);
	Point4D zero;

	// Component access, zero, null
	ASSERT(p1.x == 1 && p1.y == 2 && p1.z == 3 && p1.w == 1);
	ASSERT(zero.IsZero());
	Point4D n = Null;
	ASSERT(IsNull(n));
	ASSERT(Nvl(n, p1) == p1);
	Point4D c = p1;
	c.Clear();
	ASSERT(c.IsZero());
	c = p1;
	c.SetNull();
	ASSERT(IsNull(c));

	// Check unit vector
	ASSERT(Point4D(1, 0, 0, 0).IsUnit());
	ASSERT(Point4D(invsqrt2, 0.0f, invsqrt2, 0.0f).IsUnit());
	ASSERT(UnitVector(p1).IsUnit());
	ASSERT(IsNull(UnitVector(zero)));
	ASSERT(IsNull(UnitVector(n)));
	ASSERT(IsNull(n.ToPoint3DAffine()));
	ASSERT(IsNull(n.ToPointfAffine()));

	// Constructors and assignment
	ASSERT(Point4D(Point3D(1, 2, 3)) == Point4D(1, 2, 3, 0));
	ASSERT(Point4D(Point3D(1, 2, 3), 1) == p1);
	Point4D from2d;
	from2d = Point_<float>(1, 2);
	ASSERT(from2d == Point4D(1, 2, 0, 0));
	Point4D from3d;
	from3d = Point3D(1, 2, 3);
	ASSERT(from3d == Point4D(1, 2, 3, 0));

	// Basic math and compound operators
	ASSERT(p2 - p1 == p1);
	ASSERT(p1 + p1 == p2);
	ASSERT(+p1 == p1);
	ASSERT(-p1 + p1 == zero);
	ASSERT(p1 * 2.0f == p2);
	ASSERT(p2 / 2.0f == p1);
	ASSERT(p1 * Point4D(2, 2, 2, 2) == p2);
	ASSERT(p2 / Point4D(2, 2, 2, 2) == p1);

	Point4D m = p1;
	m += p1;     ASSERT(m == p2);
	m -= p1;     ASSERT(m == p1);
	m += 1.0f;   ASSERT(m == Point4D(2, 3, 4, 2));
	m -= 1.0f;   ASSERT(m == p1);
	m *= 2.0f;   ASSERT(m == p2);
	m /= 2.0f;   ASSERT(m == p1);
	m *= p2;     ASSERT(m == Point4D(2, 8, 18, 2));
	m /= p2;     ASSERT(m == p1);
	++m;         ASSERT(m == Point4D(2, 3, 4, 2));
	--m;         ASSERT(m == p1);
	ASSERT(min(p1, p2) == p1);
	ASSERT(max(p1, p2) == p2);
	ASSERT(p1 != p2);

	// Conversions
	ASSERT(Point4D(10, 20, 30, 10).ToPoint3DAffine() == Point3D(1, 2, 3));
	ASSERT(IsNull(Point4D(10, 20, 30, 0).ToPoint3DAffine()));
	ASSERT(p1.ToPoint3D() == Point3D(1, 2, 3));
	ASSERT(Point4D(10, 20, 10, 0).ToPointfAffine() == Pointf(1, 2));
	ASSERT(IsNull(Point4D(10, 20, 0, 1).ToPointfAffine()));
	ASSERT(p1.ToPointf() == Pointf(1, 2));

	// Dot product
	ASSERT((p1 ^ p2) == 30);
	ASSERT(DotProduct(p1, p2) == 30);

	// FarthestAxis and FarthestAxisIndex (including ties, zero, null)
	ASSERT(Point4D(1, 2, 10, 12).FarthestAxis() == Point4D(0, 0, 0, 1));
	ASSERT(Point4D(1, 2, 10, 12).FarthestAxisIndex() == 3);
	ASSERT(Point4D(5, 5, -5, 1).FarthestAxisIndex() == 0);
	ASSERT(Point4D(1, 5, 5, 5).FarthestAxisIndex() == 1);
	ASSERT(Point4D(1, 2, -5, 5).FarthestAxisIndex() == 2);
	ASSERT(zero.FarthestAxis() == Point4D(1, 0, 0, 0));
	ASSERT(zero.FarthestAxisIndex() == 0);
	ASSERT(n.FarthestAxisIndex() == 0);

	// Min/Max, swizzles, directions
	ASSERT(Point4D(-1, 2, -3, 2).Min() == -3);
	ASSERT(Point4D(-1, 2, -3, 2).Max() == 2);
	ASSERT(Point4D(-1, 2, -3, 2).AbsMin() == 1);
	ASSERT(Point4D(-1, 2, -3, 2).AbsMax() == 3);
	ASSERT(p1.XY() == Point_<float>(1, 2) && p1.YX() == Point_<float>(2, 1));
	ASSERT(p1.YZ() == Point_<float>(2, 3) && p1.ZY() == Point_<float>(3, 2));
	ASSERT(p1.ZW() == Point_<float>(3, 1) && p1.WZ() == Point_<float>(1, 3));
	ASSERT(p1.WX() == Point_<float>(1, 1) && p1.XW() == Point_<float>(1, 1));
	ASSERT(IsEpsqual(Point4D(0, 1, 0, 0).XYDirection(), halfpi, 4 * eps));
	ASSERT(IsEpsqual(Point4D(0, 0, 1, 0).YZDirection(), halfpi, 4 * eps));
	ASSERT(IsEpsqual(Point4D(0, 0, 0, 1).ZWDirection(), halfpi, 4 * eps));
	ASSERT(IsEpsqual(Point4D(1, 0, 0, 0).WXDirection(), halfpi, 4 * eps));

	// Mid, Length, UnitVector, Normalize, Offset
	ASSERT(Mid(zero, p2) == p1);
	ASSERT(Mid(zero, Point4D(4, 0, 0, 0), 0.25f) == Point4D(1, 0, 0, 0));
	ASSERT(IsEpsqual(Length(p1, 5.0f).Length(), 5.0f, 8 * eps));
	ASSERT(UnitVector(p1).IsUnit());
	ASSERT(IsNull(UnitVector(zero)));
	ASSERT(IsNull(UnitVector(n)));
	ASSERT(IsEpsqual(p1.Normalized().Length(), 1.0f, 4 * eps));
	Point4D pn = p1;
	pn.Normalize();
	ASSERT(pn.IsUnit());
	ASSERT(p1.Offseted(1, 1, 1, 1) == Point4D(2, 3, 4, 2));
	Point4D po_off = p1;
	po_off.Offset(1, 1, 1, 1);
	ASSERT(po_off == Point4D(2, 3, 4, 2));

	// Orthogonal / Orthonormal
	Point4D po(1, 2, 3, 4);
	Point4D against(0, 1, 0, 0);
	ASSERT(IsEpsqual(Orthogonal(po, against) ^ against, 0.0f));
	ASSERT(IsEpsqual(Orthogonal(Point4D(1, 0, 3, 4), against), Point4D(1, 0, 3, 4)));
	ASSERT(IsEpsqual(Orthogonal(Point4D(0, 2, 0, 0), against), zero));
	ASSERT(IsEpsqual(Orthonormal(po, against).Length(), 1.0f, 4 * eps));
	ASSERT(IsEpsqual(Orthonormal(po, against) ^ against, 0.0f, 4 * eps));

	Point4D gen_against(1, 0, 1, 0);
	ASSERT(IsEpsqual(Orthogonal(po, gen_against) ^ gen_against, 0.0f, 8 * eps));
	ASSERT(Orthonormal(po, gen_against).IsUnit());
	ASSERT(IsEpsqual(Orthonormal(po, gen_against) ^ gen_against, 0.0f, 8 * eps));

	// Hash, Value, Ref
	ASSERT(p1.GetHashValue() == CombineHash(p1.x, p1.y, p1.z, p1.w));
	Value vp = p1;
	Point4D pv = vp;
	ASSERT(pv == p1);
	Ref rp = p1;
	ASSERT(rp.GetValue().To<Point4D>() == p1);

	// Binary, JSON, XML serialization
	String bin = StoreAsString(p1);
	Point4D pb;
	ASSERT(LoadFromString(pb, bin));
	ASSERT(pb == p1);

	String json = StoreAsJson(p1);
	Point4D pj;
	ASSERT(LoadFromJson(pj, json));
	ASSERT(pj == p1);

	String xml = StoreAsXML(p1, "Point4D");
	Point4D px;
	ASSERT(LoadFromXML(px, xml));
	ASSERT(px == p1);

	LOG("Point4D: All tests passed.");
}

void TestBox3D()
{
	// Construction, zero, null, clear
	{
		Box3D box(1, 2, 3, 4, 5, 6), zero, nullbox = Null;
		ASSERT(box.lo == Point3D(1, 2, 3) && box.hi == Point3D(4, 5, 6));
		ASSERT(zero.IsZero());
		ASSERT(IsNull(nullbox));
		Box3D c = box;
		c.Clear();
		ASSERT(c.IsZero());
		c = box;
		c.SetNull();
		ASSERT(IsNull(c));
	}

	// Basic properties
	{
		Box3D box(1, 2, 3, 6, 8, 10);
		ASSERT(box.Width() == 5);
		ASSERT(box.Height() == 6);
		ASSERT(box.Depth() == 7);
		ASSERT(box.Size() == Point3D(5, 6, 7));
		ASSERT(box.Volume() == 210);
		ASSERT(IsEpsqual(box.Center(), Point3D(3.5f, 5.0f, 6.5f), 0.0001f));
		ASSERT(IsEpsqual(box.Diagonal(), sqrt(110.0f), 0.0001f));

		Tuple<Point3D, float> sphere = box.EnclosingCircle();
		ASSERT(IsEpsqual(sphere.a, Point3D(3.5f, 5.0f, 6.5f), 0.0001f));
		ASSERT(IsEpsqual(sphere.b, sqrt(110.0f) * 0.5f, 0.0001f));
	}

	// Offset / Offseted
	{
		Box3D box(1, 2, 3, 4, 5, 6);
		Box3D b = box; b.OffsetX(2); ASSERT(b.lo.x == 3 && b.hi.x == 6);
		b = box; b.OffsetY(3); ASSERT(b.lo.y == 5 && b.hi.y == 8);
		b = box; b.OffsetZ(4); ASSERT(b.lo.z == 7 && b.hi.z == 10);
		b = box; b.Offset(2); ASSERT(b == Box3D(3, 4, 5, 6, 7, 8));
		b = box; b.Offset(2, 3, 4); ASSERT(b == Box3D(3, 5, 7, 6, 8, 10));
		b = box; b.Offset(Point3D(2, 3, 4)); ASSERT(b == Box3D(3, 5, 7, 6, 8, 10));

		ASSERT(box.OffsetedX(2) == Box3D(3, 2, 3, 6, 5, 6));
		ASSERT(box.OffsetedY(3) == Box3D(1, 5, 3, 4, 8, 6));
		ASSERT(box.OffsetedZ(4) == Box3D(1, 2, 7, 4, 5, 10));
		ASSERT(box.Offseted(2) == Box3D(3, 4, 5, 6, 7, 8));
		ASSERT(box.Offseted(2, 3, 4) == Box3D(3, 5, 7, 6, 8, 10));
		ASSERT(box.Offseted(Point3D(2, 3, 4)) == Box3D(3, 5, 7, 6, 8, 10));
	}

	// Inflate / Inflated
	{
		Box3D box(10, 20, 30, 40, 50, 60);
		Box3D b = box; b.InflateX(5); ASSERT(b.lo.x == 5 && b.hi.x == 45);
		b = box; b.InflateY(10); ASSERT(b.lo.y == 10 && b.hi.y == 60);
		b = box; b.InflateZ(15); ASSERT(b.lo.z == 15 && b.hi.z == 75);
		b = box; b.Inflate(5); ASSERT(b == Box3D(5, 15, 25, 45, 55, 65));
		b = box; b.Inflate(5, 10, 15); ASSERT(b == Box3D(5, 10, 15, 45, 60, 75));
		b = box; b.Inflate(Point3D(5, 10, 15)); ASSERT(b == Box3D(5, 10, 15, 45, 60, 75));

		ASSERT(box.InflatedX(5) == Box3D(5, 20, 30, 45, 50, 60));
		ASSERT(box.InflatedY(10) == Box3D(10, 10, 30, 40, 60, 60));
		ASSERT(box.InflatedZ(15) == Box3D(10, 20, 15, 40, 50, 75));
		ASSERT(box.Inflated(5) == Box3D(5, 15, 25, 45, 55, 65));
		ASSERT(box.Inflated(5, 10, 15) == Box3D(5, 10, 15, 45, 60, 75));
		ASSERT(box.Inflated(Point3D(5, 10, 15)) == Box3D(5, 10, 15, 45, 60, 75));
	}

	// Deflate / Deflated
	{
		Box3D box(10, 20, 30, 60, 70, 80);
		Box3D b = box; b.DeflateX(5); ASSERT(b.lo.x == 15 && b.hi.x == 55);
		b = box; b.DeflateY(10); ASSERT(b.lo.y == 30 && b.hi.y == 60);
		b = box; b.DeflateZ(15); ASSERT(b.lo.z == 45 && b.hi.z == 65);
		b = box; b.Deflate(5); ASSERT(b == Box3D(15, 25, 35, 55, 65, 75));
		b = box; b.Deflate(5, 10, 15); ASSERT(b == Box3D(15, 30, 45, 55, 60, 65));
		b = box; b.Deflate(Point3D(5, 10, 15)); ASSERT(b == Box3D(15, 30, 45, 55, 60, 65));

		ASSERT(box.DeflatedX(5) == Box3D(15, 20, 30, 55, 70, 80));
		ASSERT(box.DeflatedY(10) == Box3D(10, 30, 30, 60, 60, 80));
		ASSERT(box.DeflatedZ(15) == Box3D(10, 20, 45, 60, 70, 65));
		ASSERT(box.Deflated(5) == Box3D(15, 25, 35, 55, 65, 75));
		ASSERT(box.Deflated(5, 10, 15) == Box3D(15, 30, 45, 55, 60, 65));
		ASSERT(box.Deflated(Point3D(5, 10, 15)) == Box3D(15, 30, 45, 55, 60, 65));
	}

	// Expand / Expanded (including Null)
	{
		Box3D box(10, 20, 30, 40, 50, 60);
		ASSERT(box.Expanded(Point3D(5, 15, 25)) == Box3D(5, 15, 25, 40, 50, 60));
		ASSERT(box.Expanded(Box3D(0, 10, 20, 50, 60, 70)) == Box3D(0, 10, 20, 50, 60, 70));

		box.Expand(Point3D(Null));
		ASSERT(box == Box3D(10, 20, 30, 40, 50, 60));
		box.Expand(Box3D(Null));
		ASSERT(box == Box3D(10, 20, 30, 40, 50, 60));

		Box3D nb = Null;
		nb.Expand(Point3D(1, 2, 3));
		ASSERT(nb == Box3D(1, 2, 3, 1, 2, 3));
		box.Expand(Point3D(5, 15, 25));
		ASSERT(box == Box3D(5, 15, 25, 40, 50, 60));
		box.Expand(Box3D(0, 10, 20, 50, 60, 70));
		ASSERT(box == Box3D(0, 10, 20, 50, 60, 70));
	}

	// Contains, Intersects, Intersection, Clamped
	{
		Box3D box(10, 20, 30, 40, 50, 60);
		ASSERT(box.Contains(Point3D(15, 25, 35)));
		ASSERT(box.Contains(Point3D(10, 20, 30)));
		ASSERT(box.Contains(Point3D(40, 50, 60)));
		ASSERT(!box.Contains(Point3D(5, 25, 35)));
		ASSERT(!box.Contains(Point3D(15, 15, 35)));
		ASSERT(!box.Contains(Point3D(15, 25, 25)));

		ASSERT(box.Contains(Box3D(15, 25, 35, 35, 45, 55)));
		ASSERT(box.Contains(box));
		ASSERT(!box.Contains(Box3D(5, 25, 35, 35, 45, 55)));
		ASSERT(!box.Contains(Box3D(15, 15, 35, 35, 45, 55)));
		ASSERT(!box.Contains(Box3D(15, 25, 25, 35, 45, 55)));
		ASSERT(!box.Contains(Box3D(5, 15, 25, 45, 55, 65)));

		ASSERT(box.Intersects(Box3D(15, 25, 35, 35, 45, 55)));
		ASSERT(box.Intersects(box));
		ASSERT(box.Intersects(Box3D(5, 25, 35, 15, 45, 55)));
		ASSERT(box.Intersects(Box3D(15, 15, 35, 35, 25, 55)));
		ASSERT(box.Intersects(Box3D(15, 25, 25, 35, 45, 35)));
		ASSERT(!box.Intersects(Box3D(0, 0, 0, 5, 5, 5)));
		ASSERT(!box.Intersects(Box3D(0, 0, 0, 50, 5, 5)));
		ASSERT(!box.Intersects(Box3D(0, 0, 0, 50, 60, 5)));

		ASSERT(box.Intersection(Box3D(15, 25, 35, 45, 55, 65)) == Box3D(15, 25, 35, 40, 50, 60));
		ASSERT(IsNull(box.Intersection(Box3D(0, 0, 0, 5, 5, 5))));
		ASSERT(box.Clamped(Box3D(15, 25, 35, 45, 55, 65)) == Box3D(15, 25, 35, 40, 50, 60));

		// Ray forwarding on Box3D
		Ray3D ray(Point3D(25, 35, 100), Point3D(0, 0, -1));
		ASSERT(box.Intersects(ray));
		Ray3D::Hit bh = box.Intersect(ray);
		ASSERT(bh && IsEpsqual(bh.distance, 40.0f, 1e-4f));
		ASSERT(IsEpsqual(bh.point, Point3D(25, 35, 60), 1e-4f));
		ASSERT(IsEpsqual(bh.normal, Point3D(0, 0, 1), 1e-4f));
	}

	// ClosestPointTo
	{
		Box3D box(10, 20, 30, 40, 50, 60);
		ASSERT(box.ClosestPointTo(Point3D(25, 35, 45)) == Point3D(25, 35, 45)); // Inside
		ASSERT(box.ClosestPointTo(Point3D(5, 35, 45)) == Point3D(10, 35, 45));  // Outside x (lo)
		ASSERT(box.ClosestPointTo(Point3D(45, 35, 45)) == Point3D(40, 35, 45)); // Outside x (hi)
		ASSERT(box.ClosestPointTo(Point3D(25, 15, 45)) == Point3D(25, 20, 45)); // Outside y (lo)
		ASSERT(box.ClosestPointTo(Point3D(25, 55, 45)) == Point3D(25, 50, 45)); // Outside y (hi)
		ASSERT(box.ClosestPointTo(Point3D(25, 35, 25)) == Point3D(25, 35, 30)); // Outside z (lo)
		ASSERT(box.ClosestPointTo(Point3D(25, 35, 65)) == Point3D(25, 35, 60)); // Outside z (hi)
	}

	// GetCorners
	{
		Box3D box(10, 20, 30, 40, 50, 60);
		Vector<Point3D> corners = box.GetCorners();
		ASSERT(corners.GetCount() == 8);
		int mask = 0;
		for(const Point3D& p : corners) {
			int bit = (p.x == 40 ? 1 : p.x == 10 ? 0 : -1);
			if(bit >= 0 && (p.y == 20 || p.y == 50) && (p.z == 30 || p.z == 60))
				mask |= 1 << (bit | (p.y == 50 ? 2 : 0) | (p.z == 60 ? 4 : 0));
		}
		ASSERT(mask == 0xFF);
	}

	// Operators
	{
		Box3D box1(10, 20, 30, 40, 50, 60);
		Box3D box2(5, 10, 15, 20, 25, 30);
		Box3D b;
		b = box1; b += box2; ASSERT(b == Box3D(15, 30, 45, 60, 75, 90));
		b = box1; b += 5;    ASSERT(b == Box3D(15, 25, 35, 45, 55, 65));
		b = box1; b -= box2; ASSERT(b == Box3D(5, 10, 15, 20, 25, 30));
		b = box1; b -= 5;    ASSERT(b == Box3D(5, 15, 25, 35, 45, 55));
		b = box1; b *= box2; ASSERT(b == Box3D(50, 200, 450, 800, 1250, 1800));
		b = box1; b *= 2;    ASSERT(b == Box3D(20, 40, 60, 80, 100, 120));
		b = box1; b /= box2; ASSERT(b == Box3D(2, 2, 2, 2, 2, 2));
		b = box1; b /= 2;    ASSERT(b == Box3D(5, 10, 15, 20, 25, 30));
		b = box1; ++b;       ASSERT(b == Box3D(11, 21, 31, 41, 51, 61));
		b = box1; --b;       ASSERT(b == Box3D(9, 19, 29, 39, 49, 59));

		ASSERT(box1 == Box3D(10, 20, 30, 40, 50, 60));
		ASSERT(box1 != box2);
		ASSERT(min(box1, box2) == box2);
		ASSERT(max(box1, box2) == box1);
		ASSERT(Nvl(Box3D(Null), box1) == box1);
	}

	// Friend operators
	{
		Box3D b1(1, 2, 3, 4, 5, 6);
		Box3D b2(2, 3, 4, 5, 6, 7);
		Box3D b3(3, 4, 5, 6, 7, 8);
		float s1 = 2.0f, s2 = 3.0f;

		ASSERT(+b1 == b1);
		ASSERT(-b1 == Box3D(-1, -2, -3, -4, -5, -6));
		ASSERT(b1 + b2 == Box3D(3, 5, 7, 9, 11, 13));
		ASSERT(b1 + s1 == Box3D(3, 4, 5, 6, 7, 8));
		ASSERT(b1 - b2 == Box3D(-1, -1, -1, -1, -1, -1));
		ASSERT(b1 - s1 == Box3D(-1, 0, 1, 2, 3, 4));
		ASSERT(b1 * b2 == Box3D(2, 6, 12, 20, 30, 42));
		ASSERT(b1 * s1 == Box3D(2, 4, 6, 8, 10, 12));
		ASSERT(IsEpsqual(b1 / b2, Box3D(0.5f, 2.0f / 3.0f, 0.75f, 0.8f, 5.0f / 6.0f, 6.0f / 7.0f), 1e-5f));
		ASSERT(b1 / s1 == Box3D(0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f));
		ASSERT((b1 + b2 - b3) == ((b1 + b2) - b3));
		ASSERT(IsEpsqual(b1 * s1 + b2 / s2, (b1 * s1) + (b2 / s2), 1e-5f));
		ASSERT((-b1 + b2) == ((-b1) + b2));
		ASSERT((b1 + b2 * s1) == (b1 + (b2 * s1)));
		ASSERT((-b1 * s1) == ((-b1) * s1));
	}

	// Hash, Value, Serialization (enable Ref test after removing const from Box3_::operator Ref())
	{
		Box3D box(1, 2, 3, 4, 5, 6), out;
		ASSERT(box.GetHashValue() == CombineHash(Point3D(1, 2, 3), Point3D(4, 5, 6)));

		Value vb = box;
		ASSERT(vb.To<Box3D>() == box);
		// Ref rb = box; ASSERT(rb.GetValue().To<Box3D>() == box);

		ASSERT(LoadFromString(out, StoreAsString(box)));
		ASSERT(out == box);

		out = Null;
		ASSERT(LoadFromJson(out, StoreAsJson(box)));
		ASSERT(out == box);

		out = Null;
		ASSERT(LoadFromXML(out, StoreAsXML(box, "Box3D")));
		ASSERT(out == box);
	}

	LOG("Box3D: All tests passed.");
}

void TestMatrix4D()
{
	const float eps = std::numeric_limits<float>::epsilon();
	const float halfpi = float(M_PI) * 0.5f;
	const float quarterpi = float(M_PI) * 0.25f;

	// Basics
	Matrix4D id = Matrix4D::Identity();
	Matrix4D zero = Matrix4D::Zero();
	Matrix4D nm = Null;
	ASSERT(id.IsIdentity() && id.IsAffine() && !id.IsZero());
	ASSERT(zero.IsZero() && !zero.IsAffine());
	ASSERT(IsNull(nm));
	ASSERT(id == id && id != zero);

	// Mirror
	ASSERT(Point3D(1, 2, 3) * Matrix4D::MirrorX() == Point3D(-1, 2, 3));
	ASSERT(Point3D(1, 2, 3) * Matrix4D::MirrorY() == Point3D(1, -2, 3));
	ASSERT(Point3D(1, 2, 3) * Matrix4D::MirrorZ() == Point3D(1, 2, -3));

	// Translation and Scale
	Matrix4D tr = Matrix4D::Translation(3, -1, 2);
	Matrix4D sc = Matrix4D::Scale(2, 3, 4);
	ASSERT(Point3D(1, 2, 3) * tr == Point3D(4, 1, 5));
	ASSERT(Point3D(1, 2, 3) * sc == Point3D(2, 6, 12));
	ASSERT(Point3D(1, 1, 1) * Matrix4D::Scale(5) == Point3D(5, 5, 5));
	ASSERT(Point_<float>(1, 2) * tr == Point_<float>(4, 1));

	// Rotations (right-handed CCW, Euler X->Y->Z, axis-angle)
	Matrix4D rx45 = Matrix4D::RotationX(quarterpi);
	Matrix4D ry45 = Matrix4D::RotationY(quarterpi);
	Matrix4D rz45 = Matrix4D::RotationZ(quarterpi);
	ASSERT(IsEpsqual(rx45 * rx45, Matrix4D::RotationX(halfpi), 8 * eps));
	ASSERT(IsEpsqual(ry45 * ry45, Matrix4D::RotationY(halfpi), 8 * eps));
	ASSERT(IsEpsqual(rz45 * rz45, Matrix4D::RotationZ(halfpi), 8 * eps));
	ASSERT(IsEpsqual(Point3D(0, 1, 0) * Matrix4D::RotationX(halfpi), Point3D(0, 0, 1), 8 * eps));
	ASSERT(IsEpsqual(Point3D(1, 0, 0) * Matrix4D::RotationY(halfpi), Point3D(0, 0, -1), 8 * eps));
	ASSERT(IsEpsqual(Point3D(1, 0, 0) * Matrix4D::RotationZ(halfpi), Point3D(0, 1, 0), 8 * eps));
	ASSERT(IsEpsqual(Matrix4D::Rotation(0.3f, 0.5f, 0.7f),
	                 Matrix4D::RotationX(0.3f) * Matrix4D::RotationY(0.5f) * Matrix4D::RotationZ(0.7f), 8 * eps));
	ASSERT(IsEpsqual(Matrix4D::Rotation(Point3D(0, 3, 0), halfpi), Matrix4D::RotationY(halfpi), 8 * eps));
	ASSERT(Matrix4D::Rotation(Point3D(0, 0, 0), halfpi).IsIdentity());
	ASSERT(Matrix4D::Rotation(Point3D(Null), halfpi).IsIdentity());

	// Determinant, Inverse, FastInverse, division
	ASSERT(IsEpsqual(id.Determinant(), 1.0f));
	ASSERT(IsEpsqual(sc.Determinant(), 24.0f));
	ASSERT(IsEpsqual(zero.Determinant(), 0.0f));
	ASSERT(IsNull(zero.Inverse()));
	ASSERT(IsNull(nm.Inverse()));
	ASSERT(!IsNull(Matrix4D::Scale(1e15f).Inverse()));
	ASSERT(!IsNull(Matrix4D::Scale(1e-16f).Inverse()));

	Matrix4D xform = sc * Matrix4D::RotationY(0.7f) * tr;
	Matrix4D xinv = xform.Inverse();
	ASSERT(!IsNull(xinv));
	ASSERT(IsEpsqual(xform * xinv, id, 1e-5f));
	ASSERT(IsEpsqual(xform / xform, id, 1e-5f));
	Matrix4D div = xform;
	div /= xform;
	ASSERT(IsEpsqual(div, id, 1e-5f));

	// LookAt and FastInverse
	Matrix4D view = Matrix4D::LookAt(Point3D(3, 4, 5), Point3D(0, 0, 0), Point3D(0, 1, 0));
	ASSERT(!IsNull(view));
	ASSERT(IsEpsqual(Point3D(3, 4, 5) * view, Point3D(0, 0, 0), 1e-5f));
	ASSERT(IsEpsqual(Point3D(0, 0, 0) * view, Point3D(0, 0, -sqrt(50.0f)), 1e-5f));
	ASSERT(IsEpsqual(view * view.FastInverse(), id, 1e-5f));
	ASSERT(IsNull(Matrix4D::LookAt(Point3D(0, 0, 0), Point3D(0, 0, 0), Point3D(0, 1, 0))));
	ASSERT(IsNull(Matrix4D::LookAt(Point3D(0, 0, 0), Point3D(0, 1, 0), Point3D(0, 1, 0))));

	// Perspective, Frustum, Orthographic, Isometric
	Matrix4D persp = Matrix4D::Perspective(halfpi, 1.0f, 1.0f, 10.0f);
	ASSERT(!persp.IsAffine());
	ASSERT(IsEpsqual(persp, Matrix4D::Frustum(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 10.0f), 1e-5f));
	ASSERT(IsEpsqual((Point3D(0, 0, -1.0f) * persp).z, -1.0f, 1e-5f));
	ASSERT(IsEpsqual((Point3D(0, 0, -10.0f) * persp).z, 1.0f, 1e-5f));
	ASSERT(IsEpsqual(persp * persp.Inverse(), id, 1e-5f));
	ASSERT(IsNull(Matrix4D::Frustum(0, 0, -1, 1, 1, 10)));
	ASSERT(IsNull(Matrix4D::Frustum(Rect_<float>(0, 0, 0, 1), 1, 10)));

	Matrix4D ortho = Matrix4D::Orthographic(Rect_<float>(-10, -5, 10, 5), 1.0f, 100.0f);
	ASSERT(ortho.IsAffine());
	ASSERT(IsEpsqual(Point3D(-10, -5, -1) * ortho, Point3D(-1, -1, -1), 1e-5f));
	ASSERT(IsEpsqual(Point3D(10, 5, -100) * ortho, Point3D(1, 1, 1), 1e-5f));
	ASSERT(IsNull(Matrix4D::Orthographic(0, 10, 0, 10, 5, 5)));

	Matrix4D iso1 = Matrix4D::Isometric(10.0f, 2.0f, -100.0f, 100.0f);
	Matrix4D iso2 = Matrix4D::Isometric(Rect_<float>(-10, -5, 10, 5), -100.0f, 100.0f);
	ASSERT(IsEpsqual(iso1, iso2, 1e-5f));
	Matrix4D iso_unit = Matrix4D::Isometric(1.0f, 1.0f, -10.0f, 10.0f);
	const float expected_len = sqrt(2.0f / 3.0f);
	ASSERT(IsEpsqual(Point3D((Point3D(1, 0, 0) * iso_unit).XY()).Length(), expected_len, 1e-5f));
	ASSERT(IsEpsqual(Point3D((Point3D(0, 1, 0) * iso_unit).XY()).Length(), expected_len, 1e-5f));
	ASSERT(IsEpsqual(Point3D((Point3D(0, 0, 1) * iso_unit).XY()).Length(), expected_len, 1e-5f));

	// Box3D transforms (independent expected values)
	Box3D box(1, 2, 3, 4, 5, 6);
	ASSERT(IsEpsqual(box * sc, Box3D(2, 6, 12, 8, 15, 24), 1e-5f));
	ASSERT(IsEpsqual(box ^ sc, Box3D(2, 6, 12, 8, 15, 24), 1e-5f));
	ASSERT(IsEpsqual(box % sc, Box3D(2, 6, 12, 8, 15, 24), 1e-5f));
	Matrix4D ry90 = Matrix4D::RotationY(halfpi);
	ASSERT(IsEpsqual(box * ry90, Box3D(3, 2, -4, 6, 5, -1), 1e-5f));
	ASSERT(IsEpsqual(box ^ ry90, Box3D(3, 2, -4, 6, 5, -1), 1e-5f));
	ASSERT(IsEpsqual(OptimizedTransform(box, ry90), box * ry90, 1e-5f));
	ASSERT(IsEpsqual(box % persp, box * persp, 1e-5f));
	ASSERT(IsNull(Box3D(Null) * sc));
	ASSERT(IsNull(box * nm));

	// Serialization
	Matrix4D out;
	ASSERT(LoadFromString(out, StoreAsString(xform)));
	ASSERT(out == xform);
	out = Null;
	ASSERT(LoadFromJson(out, StoreAsJson(xform)));
	ASSERT(IsEpsqual(out, xform, 1e-5f));
	out = Null;
	ASSERT(LoadFromXML(out, StoreAsXML(xform, "Matrix4D")));
	ASSERT(IsEpsqual(out, xform, 1e-5f));

	LOG("Matrix4D: All tests passed.");
}

void TestMatrix4GL()
{
	const float eps = std::numeric_limits<float>::epsilon();
	const float halfpi = float(M_PI) * 0.5f;

	MatrixGL id = MatrixGL::Identity();
	MatrixGL zero = MatrixGL::Zero();
	MatrixGL nm = Null;
	ASSERT(id.IsIdentity() && id.IsAffine() && !id.IsZero());
	ASSERT(zero.IsZero() && !zero.IsAffine());
	ASSERT(IsNull(nm));

	MatrixGL tr = MatrixGL::Translation(3, -1, 2);
	MatrixGL sc = MatrixGL::Scale(2, 3, 4);
	ASSERT(Point3D(1, 2, 3) * tr == Point3D(4, 1, 5));
	ASSERT(Point3D(1, 2, 3) * sc == Point3D(2, 6, 12));
	ASSERT(IsEpsqual(Point3D(0, 1, 0) * MatrixGL::RotationX(halfpi), Point3D(0, 0, 1), 8 * eps));
	ASSERT(IsEpsqual(Point3D(1, 0, 0) * MatrixGL::RotationY(halfpi), Point3D(0, 0, -1), 8 * eps));
	ASSERT(IsEpsqual(Point3D(1, 0, 0) * MatrixGL::RotationZ(halfpi), Point3D(0, 1, 0), 8 * eps));

	// Euler order Z * Y * X applies X -> Y -> Z (matches Matrix4D X * Y * Z)
	MatrixGL eu_gl = MatrixGL::Rotation(0.3f, 0.5f, 0.7f);
	ASSERT(IsEpsqual(eu_gl, MatrixGL::RotationZ(0.7f) * MatrixGL::RotationY(0.5f) * MatrixGL::RotationX(0.3f), 8 * eps));
	Point3D p(1.2f, -0.7f, 2.3f);
	ASSERT(IsEpsqual(p * eu_gl, p * Matrix4D::Rotation(0.3f, 0.5f, 0.7f), 1e-5f));
	ASSERT(IsEpsqual(MatrixGL::Rotation(Point3D(0, 2, 0), halfpi), MatrixGL::RotationY(halfpi), 8 * eps));
	ASSERT(MatrixGL::Rotation(Point3D(0, 0, 0), halfpi).IsIdentity());

	// Determinant, Inverse, FastInverse, LookAt
	MatrixGL xf = tr * MatrixGL::RotationY(0.7f) * sc;
	ASSERT(IsEpsqual(xf.Determinant(), 24.0f, 1e-5f));
	ASSERT(IsEpsqual(xf * xf.Inverse(), id, 1e-5f));
	ASSERT(IsEpsqual(xf / xf, id, 1e-5f));
	ASSERT(IsNull(zero.Inverse()));

	MatrixGL view = MatrixGL::LookAt(Point3D(3, 4, 5), Point3D(0, 0, 0), Point3D(0, 1, 0));
	ASSERT(IsEpsqual(Point3D(3, 4, 5) * view, Point3D(0, 0, 0), 1e-5f));
	ASSERT(IsEpsqual(Point3D(0, 0, 0) * view, Point3D(0, 0, -sqrt(50.0f)), 1e-5f));
	ASSERT(IsEpsqual(view * view.FastInverse(), id, 1e-5f));

	// Perspective, Frustum, Orthographic, Isometric
	MatrixGL persp = MatrixGL::Perspective(halfpi, 1.0f, 1.0f, 10.0f);
	ASSERT(IsEpsqual(persp, MatrixGL::Frustum(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 10.0f), 1e-5f));
	ASSERT(IsEpsqual(persp * persp.Inverse(), id, 1e-5f));
	ASSERT(IsEpsqual(MatrixGL::Orthographic(Rect_<float>(-10, -5, 10, 5), 1, 100),
	                 MatrixGL::Orthographic(-10, 10, -5, 5, 1, 100), 1e-5f));
	ASSERT(IsEpsqual(MatrixGL::Isometric(10.0f, 2.0f, -100, 100),
	                 MatrixGL::Isometric(Rect_<float>(-10, -5, 10, 5), -100, 100), 1e-5f));

	// Box3D transforms
	Box3D box(1, 2, 3, 4, 5, 6);
	ASSERT(IsEpsqual(box * sc, Box3D(2, 6, 12, 8, 15, 24), 1e-5f));
	ASSERT(IsEpsqual(box ^ sc, Box3D(2, 6, 12, 8, 15, 24), 1e-5f));
	ASSERT(IsEpsqual(box % MatrixGL::RotationY(halfpi), Box3D(3, 2, -4, 6, 5, -1), 1e-5f));

	// Serialization
	MatrixGL out;
	ASSERT(LoadFromString(out, StoreAsString(xf)));
	ASSERT(out == xf);
	out = Null;
	ASSERT(LoadFromJson(out, StoreAsJson(xf)));
	ASSERT(IsEpsqual(out, xf, 1e-5f));
	out = Null;
	ASSERT(LoadFromXML(out, StoreAsXML(xf, "MatrixGL")));
	ASSERT(IsEpsqual(out, xf, 1e-5f));

	LOG("Matrix4GL: All tests passed.");
}

void TestQuaternion()
{
	const float halfpi = float(M_PI) * 0.5f;

	// Default, Clear, Zero, Null
	Quaternion q;
	ASSERT(IsEpsqual(q, Quaternion(0, 0, 0, 1)));
	ASSERT(!q.IsZero() && !IsNull(q));
	Quaternion qz(0, 0, 0, 0);
	ASSERT(qz.IsZero());
	Quaternion qn = Null;
	ASSERT(IsNull(qn));
	q.SetFromAxisAngle(Point3D(0, 1, 0), halfpi);
	ASSERT(IsEpsqual(q.Length(), 1.0f, 1e-5f));
	q.Clear();
	ASSERT(IsEpsqual(q, Quaternion(0, 0, 0, 1)));

	// Rotate point & Ray3D
	q.SetFromAxisAngle(Point3D(0, 0, 1), halfpi);
	ASSERT(IsEpsqual(q.Rotate(Point3D(1, 0, 0)), Point3D(0, 1, 0), 1e-5f));
	Ray3D r(Point3D(1, 0, 0), Point3D(0, 1, 0));
	Ray3D rr = q.Rotate(r);
	ASSERT(IsEpsqual(rr.origin, Point3D(0, 1, 0), 1e-5f));
	ASSERT(IsEpsqual(rr.direction, Point3D(-1, 0, 0), 1e-5f));
	ASSERT(IsNull(q.Rotate(Ray3D(Null))));

	Quaternion qu;
	qu.SetFromAxisAngle(Point3D(0, 2, 0), halfpi);
	ASSERT(IsEpsqual(qu.Length(), 1.0f, 1e-5f));

	// Normalize & Conjugate
	Quaternion qbig(2, 0, 0, 2);
	qbig.Normalize();
	ASSERT(IsEpsqual(qbig.Length(), 1.0f, 1e-5f));
	Quaternion qc = q.Conjugate();
	ASSERT(IsEpsqual(q * qc, Quaternion(0, 0, 0, 1), 1e-5f));

	// Composition vs GetMatrix and GetMatrixGL
	Quaternion qx, qy;
	qx.SetFromAxisAngle(Point3D(1, 0, 0), halfpi);
	qy.SetFromAxisAngle(Point3D(0, 1, 0), halfpi);
	Quaternion qxy = qx * qy;
	ASSERT(IsEpsqual(qxy.Rotate(Point3D(1, 0, 0)), qx.Rotate(qy.Rotate(Point3D(1, 0, 0))), 1e-5f));
	ASSERT(IsEpsqual(qxy.GetMatrix(), qy.GetMatrix() * qx.GetMatrix(), 1e-5f));
	ASSERT(IsEpsqual(qxy.GetMatrixGL(), qx.GetMatrixGL() * qy.GetMatrixGL(), 1e-5f));

	Point3D p(1.5f, -2.0f, 0.7f);
	ASSERT(IsEpsqual(p * qxy.GetMatrix(), qxy.Rotate(p), 1e-5f));
	ASSERT(IsEpsqual(p * qxy.GetMatrixGL(), qxy.Rotate(p), 1e-5f));

	// Slerp (midpoint, endpoints, antipodal short-path, near-parallel fallback)
	Quaternion qa(0, 0, 0, 1);
	Quaternion qb;
	qb.SetFromAxisAngle(Point3D(0, 0, 1), halfpi);
	ASSERT(IsEpsqual(Quaternion::Slerp(qa, qb, 0.0f), qa, 1e-5f));
	ASSERT(IsEpsqual(Quaternion::Slerp(qa, qb, 1.0f), qb, 1e-5f));
	const float invsqrt2 = 1.0f / sqrt(2.0f);
	ASSERT(IsEpsqual(Quaternion::Slerp(qa, qb, 0.5f).Rotate(Point3D(1, 0, 0)),
	                 Point3D(invsqrt2, invsqrt2, 0), 1e-5f));

	Quaternion neg_qb(-qb.x, -qb.y, -qb.z, -qb.w);
	ASSERT(IsEpsqual(Quaternion::Slerp(qa, neg_qb, 0.5f).Rotate(Point3D(1, 0, 0)),
	                 Point3D(invsqrt2, invsqrt2, 0), 1e-5f));

	Quaternion qnear;
	qnear.SetFromAxisAngle(Point3D(0, 0, 1), 0.01f);
	Quaternion qmid = Quaternion::Slerp(qa, qnear, 0.5f);
	ASSERT(IsEpsqual(qmid.Length(), 1.0f, 1e-5f));
	ASSERT(IsEpsqual(qmid.Rotate(Point3D(1, 0, 0)), Point3D(cos(0.005f), sin(0.005f), 0), 1e-5f));

	// Hash, Value, Ref, Serialization
	ASSERT(qb.GetHashValue() == CombineHash(qb.x, qb.y, qb.z, qb.w));
	Value vq = qb;
	ASSERT(IsEpsqual(vq.To<Quaternion>(), qb));
	Ref rq = qb;
	ASSERT(IsEpsqual(rq.GetValue().To<Quaternion>(), qb));

	Quaternion out;
	ASSERT(LoadFromString(out, StoreAsString(qb)));
	ASSERT(IsEpsqual(out, qb));
	out = Null;
	ASSERT(LoadFromJson(out, StoreAsJson(qb)));
	ASSERT(IsEpsqual(out, qb, 1e-5f));
	out = Null;
	ASSERT(LoadFromXML(out, StoreAsXML(qb, "Quaternion")));
	ASSERT(IsEpsqual(out, qb, 1e-5f));

	LOG("Quaternion: All tests passed.");
}

void TestRay3D()
{
	const float eps = std::numeric_limits<float>::epsilon();
	const float quarterpi = float(M_PI) * 0.25f;

	// Construction, FromPoints, Zero, Null, At, Normalize, Offset, ClosestPointTo
	{
		Ray3D zero;
		ASSERT(zero.IsZero());
		ASSERT(IsNull(Ray3D(Null)));
		ASSERT(IsNull(Ray3D::FromPoints(Point3D(1, 1, 1), Point3D(1, 1, 1))));

		Ray3D r = Ray3D::FromPoints(Point3D(0, 0, 0), Point3D(0, 0, 10));
		ASSERT(r.IsUnit());
		ASSERT(r.At(5.0f) == Point3D(0, 0, 5));
		ASSERT(r(5.0f) == Point3D(0, 0, 5));
		ASSERT((-r).direction == Point3D(0, 0, -1));
		ASSERT((r + Point3D(1, 2, 3)).origin == Point3D(1, 2, 3));
		ASSERT((r - Point3D(1, 2, 3)).origin == Point3D(-1, -2, -3));
		ASSERT(r.Offseted(1, 2, 3).origin == Point3D(1, 2, 3));
		r.Offset(1, 2, 3);
		ASSERT(r.origin == Point3D(1, 2, 3));

		Ray3D unnorm(0, 0, 0, 3, 4, 0);
		ASSERT(!unnorm.IsUnit());
		ASSERT(unnorm.Normalized().IsUnit());
		unnorm.Normalize();
		ASSERT(unnorm.IsUnit());

		Ray3D rx(Point3D(0, 0, 0), Point3D(1, 0, 0));
		ASSERT(rx.ClosestPointTo(Point3D(5, 3, 4)) == Point3D(5, 0, 0));
		ASSERT(rx.ClosestPointTo(Point3D(-5, 3, 4)) == Point3D(0, 0, 0));
		ASSERT(rx.DistanceTo(Point3D(5, 3, 4)) == 5.0f);
		ASSERT(Nvl(Ray3D(Null), rx) == rx);
	}

	// IntersectPlane
	{
		Ray3D r(Point3D(0, 0, 5), Point3D(0, 0, -1));
		Ray3D::Hit h = r.IntersectPlane(Point3D(0, 0, 0), Point3D(0, 0, 2));
		ASSERT(h && IsEpsqual(h.distance, 5.0f, 1e-5f));
		ASSERT(IsEpsqual(h.point, Point3D(0, 0, 0), 1e-5f));
		ASSERT(IsEpsqual(h.normal, Point3D(0, 0, 1), 1e-5f));

		Ray3D back(Point3D(0, 0, -5), Point3D(0, 0, 1));
		ASSERT(!back.IntersectPlane(Point3D(0, 0, 0), Point3D(0, 0, 1), false));
		Ray3D::Hit bh = back.IntersectPlane(Point3D(0, 0, 0), Point3D(0, 0, 1), true);
		ASSERT(bh && IsEpsqual(bh.normal, Point3D(0, 0, -1), 1e-5f));

		ASSERT(!Ray3D(0, 0, 5, 1, 0, 0).IntersectPlane(Point3D(0, 0, 0), Point3D(0, 0, 1), true));
		ASSERT(!Ray3D(0, 0, 5, 0, 0, 1).IntersectPlane(Point3D(0, 0, 0), Point3D(0, 0, 1), true));
	}

	// IntersectSphere / IntersectsSphere
	{
		Ray3D r(Point3D(0, 0, 5), Point3D(0, 0, -1));
		Ray3D::Hit h = r.IntersectSphere(Point3D(0, 0, 0), 1.0f);
		ASSERT(h && IsEpsqual(h.distance, 4.0f, 1e-5f));
		ASSERT(IsEpsqual(h.point, Point3D(0, 0, 1), 1e-5f));
		ASSERT(IsEpsqual(h.normal, Point3D(0, 0, 1), 1e-5f));
		ASSERT(r.IntersectsSphere(Point3D(0, 0, 0), 1.0f, 4.0f));
		ASSERT(!r.IntersectsSphere(Point3D(0, 0, 0), 1.0f, 3.9f));

		// Tangent, inside, miss, invalid radius
		ASSERT(Ray3D(1, 0, 5, 0, 0, -1).IntersectsSphere(Point3D(0, 0, 0), 1.0f));
		Ray3D::Hit inside = Ray3D(0, 0, 0, 0, 0, 1).IntersectSphere(Point3D(0, 0, 0), 2.0f);
		ASSERT(inside && IsEpsqual(inside.distance, 2.0f, 1e-5f));
		ASSERT(!Ray3D(5, 0, 5, 0, 0, -1).IntersectsSphere(Point3D(0, 0, 0), 1.0f));
		ASSERT(!r.IntersectsSphere(Point3D(0, 0, 0), 0.0f));
		ASSERT(!r.IntersectsSphere(Point3D(0, 0, 0), -1.0f));
	}

	// Intersects / Intersect Box3D
	{
		Box3D box(-1, -1, -1, 1, 1, 1);
		Ray3D r(Point3D(0, 0, 5), Point3D(0, 0, -1));
		float tmin = 0, tmax = 0;
		ASSERT(r.Intersects(box, tmin, tmax));
		ASSERT(IsEpsqual(tmin, 4.0f, 1e-5f) && IsEpsqual(tmax, 6.0f, 1e-5f));
		ASSERT(r.Intersects(box, 4.0f));
		ASSERT(!r.Intersects(box, 3.9f));

		Ray3D::Hit h = r.Intersect(box);
		ASSERT(h && IsEpsqual(h.distance, 4.0f, 1e-5f));
		ASSERT(IsEpsqual(h.point, Point3D(0, 0, 1), 1e-5f));
		ASSERT(IsEpsqual(h.normal, Point3D(0, 0, 1), 1e-5f));

		Ray3D inside(Point3D(0, 0, 0), Point3D(0, 0, -1));
		ASSERT(inside.Intersects(box, tmin, tmax));
		ASSERT(tmin == 0.0f && IsEpsqual(tmax, 1.0f, 1e-5f));
		Ray3D::Hit ih = inside.Intersect(box);
		ASSERT(ih && IsEpsqual(ih.distance, 1.0f, 1e-5f));
		ASSERT(IsEpsqual(ih.normal, Point3D(0, 0, -1), 1e-5f));

		ASSERT(!Ray3D(0, 0, 5, 0, 0, 1).Intersect(box));
		ASSERT(!r.Intersect(box, -1.0f));
		ASSERT(!r.Intersect(Box3D(Null)));
		ASSERT(!Ray3D(0, 0, 0, 0, 0, 0).Intersect(box));
		ASSERT(!Ray3D(0, 0, 0, 0, 0, 0).Intersects(box));
	}

	// IntersectTriangle (center, vertex barycentrics, back-face culling, edge cases)
	{
		Point3D v0(-1, -1, 0), v1(1, -1, 0), v2(0, 1, 0);
		Ray3D r(Point3D(0, 0, 5), Point3D(0, 0, -1));
		Ray3D::Hit h = r.IntersectTriangle(v0, v1, v2);
		ASSERT(h && IsEpsqual(h.distance, 5.0f, 1e-5f));
		ASSERT(IsEpsqual(h.point, Point3D(0, 0, 0), 1e-5f));
		ASSERT(IsEpsqual(h.normal, Point3D(0, 0, 1), 1e-5f));
		ASSERT(IsEpsqual(h.barycentric, Point3D(0.25f, 0.25f, 0.5f), 1e-5f));
		ASSERT(r.IntersectsTriangle(v0, v1, v2, false, 6.0f));
		ASSERT(r.IntersectsTriangle(v0, v1, v2, false, 5.0f)); // inclusive maxdist
		ASSERT(!r.IntersectsTriangle(v0, v1, v2, false, 4.9f));

		// Vertex hit barycentric check
		Ray3D rv(Point3D(1, -1, 5), Point3D(0, 0, -1));
		Ray3D::Hit vh = rv.IntersectTriangle(v0, v1, v2);
		ASSERT(vh && IsEpsqual(vh.barycentric, Point3D(0, 1, 0), 1e-5f));

		// Back-face culling
		Ray3D back(Point3D(0, 0, -5), Point3D(0, 0, 1));
		ASSERT(!back.IntersectTriangle(v0, v1, v2, false));
		Ray3D::Hit bh = back.IntersectTriangle(v0, v1, v2, true);
		ASSERT(bh && IsEpsqual(bh.distance, 5.0f, 1e-5f));
		ASSERT(IsEpsqual(bh.normal, Point3D(0, 0, -1), 1e-5f));

		// Miss, parallel, degenerate collinear triangle
		ASSERT(!Ray3D(5, 5, 5, 0, 0, -1).IntersectTriangle(v0, v1, v2));
		ASSERT(!Ray3D(0, 0, 5, 1, 0, 0).IntersectTriangle(v0, v1, v2, true));
		ASSERT(!r.IntersectTriangle(Point3D(0, 0, 0), Point3D(1, 0, 0), Point3D(2, 0, 0), true));
	}

	// Ray3D & Hit transformation (Matrix4D and MatrixGL, non-uniform scale + rotation + translation)
	{
		Point3D v0(-1, -1, 0), v1(1, -1, 0), v2(0, 1, 0);
		Ray3D localray(Point3D(0.1f, 0.2f, 5.0f), Point3D(0, 0, -1));
		Ray3D::Hit localhit = localray.IntersectTriangle(v0, v1, v2);
		ASSERT(localhit);

		Matrix4D xf = Matrix4D::Scale(2.0f, 3.0f, 0.5f) * Matrix4D::RotationY(quarterpi) * Matrix4D::Translation(3, -1, -2);
		Ray3D worldray = localray * xf;
		ASSERT(worldray.IsUnit());
		Ray3D::Hit worldhit = worldray.IntersectTriangle(v0 * xf, v1 * xf, v2 * xf);
		Ray3D::Hit thit = localhit.Transformed(xf, worldray.origin);
		ASSERT(worldhit && thit);
		ASSERT(IsEpsqual(thit.distance, worldhit.distance, 1e-4f));
		ASSERT(IsEpsqual(thit.point, worldhit.point, 1e-4f));
		ASSERT(IsEpsqual(thit.normal, worldhit.normal, 1e-4f));
		ASSERT(IsNull(localhit.Transformed(Matrix4D::Zero())));
		ASSERT(IsNull(Ray3D::Hit(Null).Transformed(xf)));

		MatrixGL xfgl = MatrixGL::Translation(3, -1, -2) * MatrixGL::RotationY(quarterpi) * MatrixGL::Scale(2.0f, 3.0f, 0.5f);
		Ray3D worldray_gl = Transform(localray, xfgl);
		Ray3D::Hit worldhit_gl = worldray_gl.IntersectTriangle(v0 * xfgl, v1 * xfgl, v2 * xfgl);
		Ray3D::Hit thit_gl = localhit.Transformed(xfgl, worldray_gl.origin);
		ASSERT(worldhit_gl && thit_gl);
		ASSERT(IsEpsqual(thit_gl.distance, worldhit_gl.distance, 1e-4f));
		ASSERT(IsEpsqual(thit_gl.point, worldhit_gl.point, 1e-4f));
		ASSERT(IsEpsqual(thit_gl.normal, worldhit_gl.normal, 1e-4f));

		ASSERT(!IsNull(localray * Matrix4D::Scale(0.0003f)));
		Ray3D::Hit bighit = localhit.Transformed(Matrix4D::RotationX(quarterpi) * Matrix4D::Scale(10000.0f));
		ASSERT(IsEpsqual(bighit.normal, Point3D(0, 0, 1) * Matrix4D::RotationX(quarterpi), 1e-4f));
	}

	// UnProject (Matrix4D and MatrixGL, center and off-center screen point)
	{
		Rect_<float> vp(0, 0, 800, 600);
		Point_<float> center(400, 300);
		float fov = float(M_PI) / 3.0f;
		float aspect = 800.0f / 600.0f;

		Matrix4D proj = Matrix4D::Perspective(fov, aspect, 0.1f, 100.0f);
		Matrix4D view = Matrix4D::LookAt(Point3D(0, 0, 5), Point3D(0, 0, 0), Point3D(0, 1, 0));
		Ray3D r1 = Ray3D::UnProject(center, vp, proj, view);
		Ray3D r2 = Ray3D::UnProject(center, vp, view * proj);
		ASSERT(r1.IsUnit() && IsEpsqual(r1, r2, 1e-5f));
		ASSERT(IsEpsqual(r1.direction, Point3D(0, 0, -1), 1e-5f));

		// Off-center round-trip check
		Point3D target(2.0f, 1.5f, -1.0f);
		Point3D ndc = target * (view * proj);
		Point_<float> screen((ndc.x + 1.0f) * 0.5f * 800.0f, (1.0f - ndc.y) * 0.5f * 600.0f);
		Ray3D r_off = Ray3D::UnProject(screen, vp, proj, view);
		Ray3D::Hit h_off = r_off.IntersectPlane(Point3D(0, 0, -1.0f), Point3D(0, 0, 1));
		ASSERT(h_off && IsEpsqual(h_off.point, target, 1e-3f));

		MatrixGL projgl = MatrixGL::Perspective(fov, aspect, 0.1f, 100.0f);
		MatrixGL viewgl = MatrixGL::LookAt(Point3D(0, 0, 5), Point3D(0, 0, 0), Point3D(0, 1, 0));
		Ray3D rgl1 = Ray3D::UnProject(center, vp, projgl, viewgl);
		Ray3D rgl2 = Ray3D::UnProject(center, vp, projgl * viewgl);
		ASSERT(rgl1.IsUnit() && IsEpsqual(rgl1, rgl2, 1e-5f));
		ASSERT(IsEpsqual(rgl1.direction, Point3D(0, 0, -1), 1e-5f));

		ASSERT(IsNull(Ray3D::UnProject(center, Rect_<float>(0, 0, 0, 0), proj, view)));
		ASSERT(IsNull(Ray3D::UnProject(center, vp, Matrix4D::Zero())));
	}

	// Hit comparisons, Hash, Value, Ref, Serialization
	{
		Ray3D::Hit miss1, miss2 = Null;
		ASSERT(!miss1 && IsNull(miss1) && miss1 == miss2 && IsEpsqual(miss1, miss2));

		Ray3D::Hit h1, h2;
		h1.hit = true; h1.distance = 2.0f; h1.point = Point3D(1, 2, 3); h1.normal = Point3D(0, 0, 1); h1.barycentric = Point3D(0.5f, 0.5f, 0); h1.triangle = 3;
		h2 = h1; h2.distance = 5.0f;
		ASSERT(h1 < h2 && h2 > h1 && h1 <= h2 && h2 >= h1 && h1 < miss1);
		ASSERT(h1 != h2 && IsEpsqual(h1, h1, eps));
		ASSERT(Nvl(miss1, h1) == h1);
		ASSERT(h1.GetHashValue() == CombineHash(h1.hit, h1.distance, h1.point, h1.normal).Do(h1.barycentric).Do(h1.triangle));

		Value vh = h1;
		ASSERT(vh.To<Ray3D::Hit>() == h1);
		Ref rh = h1;
		ASSERT(rh.GetValue().To<Ray3D::Hit>() == h1);

		Ray3D::Hit ho;
		ASSERT(LoadFromString(ho, StoreAsString(h1)));
		ASSERT(ho == h1);
		ho = Null;
		ASSERT(LoadFromJson(ho, StoreAsJson(h1)));
		ASSERT(IsEpsqual(ho, h1, 1e-5f));
		ho = Null;
		ASSERT(LoadFromXML(ho, StoreAsXML(h1, "Hit")));
		ASSERT(IsEpsqual(ho, h1, 1e-5f));

		Ray3D r(Point3D(1, 2, 3), Point3D(0, 1, 0)), ro;
		ASSERT(LoadFromString(ro, StoreAsString(r)));
		ASSERT(ro == r);
		ro = Null;
		ASSERT(LoadFromJson(ro, StoreAsJson(r)));
		ASSERT(ro == r);
		ro = Null;
		ASSERT(LoadFromXML(ro, StoreAsXML(r, "Ray3D")));
		ASSERT(ro == r);
	}

	LOG("Ray3D: All tests passed.");
}

CONSOLE_APP_MAIN
{
	TestPoint3D();
	TestPoint4D();
	TestBox3D();
	TestMatrix4D();
	TestMatrix4GL();
	TestQuaternion();
	TestRay3D();
	LOG("Xform3D: All tests passed.");
}