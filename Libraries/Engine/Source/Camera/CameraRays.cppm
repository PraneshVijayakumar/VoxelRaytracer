export module Engine.Camera.CameraRays;

import std;
import Core.Containers.Array;
import Core.Math.FloatMathUtility;
import Core.Math.Vector2;
import Core.Math.Vector3;
import Core.Math.Vector2Int;
import Core.Math.Orientation;
import Core.Math.CoordinateSpace;
import Core.Math.Ray;

namespace forge
{
	export class CameraRays
	{
	public:

		constexpr CameraRays(const Vector2Int<int> &resolution, float verticalFieldOfView)
		{
			this->recalculate(resolution, verticalFieldOfView);
		}

		constexpr float getHorizontalViewExtent() const
		{
			return mViewExtents.mX;
		}

		constexpr float getVerticalViewExtent() const
		{
			return mViewExtents.mY;
		}

		constexpr void recalculate(const Vector2Int<int> &resolution, float verticalFieldOfView)
		{
			if (resolution == mResolution && mVerticalFieldOfView == verticalFieldOfView) {
				return;
			}

			mResolution = resolution;
			mVerticalFieldOfView = verticalFieldOfView;
			mViewExtents = this->calculateViewExtents(resolution, verticalFieldOfView);

			mRayDirections.setElementCount(resolution.mX * resolution.mY);
			for (int x = 0; x < resolution.mX; ++x) {
				for (int y = 0; y < resolution.mY; ++y) {
					Vector3 cameraSpaceDirection;
					cameraSpaceDirection.mX = lerp(-mViewExtents.mX, mViewExtents.mX, static_cast<float>(x) / static_cast<float>(resolution.mX - 1));
					cameraSpaceDirection.mY = lerp(-mViewExtents.mY, mViewExtents.mY, static_cast<float>(y) / static_cast<float>(resolution.mY - 1));
					cameraSpaceDirection.mZ = 1.0f;
					cameraSpaceDirection.normalize();

					mRayDirections[resolution.mX * y + x] = cameraSpaceDirection;
				}
			}
		}

		constexpr Ray getRayForPixel(const Vector3 &cameraPosition, const Orientation &cameraOrientation, const Vector2Int<int> &pixelCoord) const
		{
			const Vector3 cameraSpaceRayDirection = mRayDirections[mResolution.mX * pixelCoord.mY + pixelCoord.mX];
			const Vector3 worldSpaceRayDirection = cameraSpaceRayDirection * cameraOrientation.getMatrix3x3();
			// TODO: Does the worldSpaceRayDirection need to be normalized here?
			return Ray(cameraPosition, worldSpaceRayDirection.getNormalized(), std::numeric_limits<float>::max());
		}

	private:

		static constexpr Vector2 calculateViewExtents(const Vector2Int<int> &resolution, float verticalFieldOfView)
		{
			Vector2 viewExtents;
			viewExtents.mY = std::tan(convertDegreesToRadians(verticalFieldOfView / 2.0f));
			const float heightToWidthMultiplier = static_cast<float>(resolution.mX) / static_cast<float>(resolution.mY);
			viewExtents.mX = viewExtents.mY * heightToWidthMultiplier;
			return viewExtents;
		}

		Vector2Int<int> mResolution;
		float mVerticalFieldOfView;
		Vector2 mViewExtents;
		Array<Vector3> mRayDirections;
	};
}