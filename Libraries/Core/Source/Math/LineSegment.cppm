export module Core.Math.LineSegment;

import Core.Math.Vector3;

namespace forge
{
	class LineSegment
	{
	public:

		LineSegment() = default;
		
		constexpr LineSegment(const Vector3 &point1, const Vector3 &point2) :
		mPoint1(point1),
		mPoint2(point2)
		{
		}

		Vector3 mPoint1;
		Vector3 mPoint2;
	};
}