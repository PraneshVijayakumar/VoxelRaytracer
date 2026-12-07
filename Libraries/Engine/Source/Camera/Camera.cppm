export module Engine.Camera.Camera;

import Core.Math.Vector2;
import Core.Math.Vector3;
import Core.Math.Vector2Int;
import Core.Math.Orientation;
import Core.Math.CoordinateSpace;

namespace forge
{
    export class Camera
    {
    public:

        constexpr Camera()
        {
            mCameraCoordinateSpace.mPosition = Vector3(0.0f, 0.0f, 0.0f);
            mCameraCoordinateSpace.mOrientation.resetToIdentity();
            mVerticalFieldOfView = 60.0f;
        }

        constexpr const Vector3& getPosition() const
		{
			return mCameraCoordinateSpace.mPosition;
		}

		constexpr void setPosition(const Vector3 &cameraPosition)
		{
			mCameraCoordinateSpace.mPosition = cameraPosition;
		}

		constexpr const Orientation& getOrientation() const
		{
			return mCameraCoordinateSpace.mOrientation;
		}

		constexpr void setOrientation(const Orientation &cameraOrientation)
		{
			mCameraCoordinateSpace.mOrientation = cameraOrientation;
		}

        constexpr float getVerticalFieldOfView() const
        {
            return mVerticalFieldOfView;
        }

        constexpr void setVerticalFieldOfView(float verticalFieldOfView)
        {
            mVerticalFieldOfView = verticalFieldOfView;
        }

    private:

        CoordinateSpace mCameraCoordinateSpace;
        float mVerticalFieldOfView;
    };
}