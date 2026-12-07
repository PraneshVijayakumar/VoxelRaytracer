export module Engine.States.ExecutingEngineState.RunningEngineState.CameraController;

import Core.Math.Vector2;
import Core.Math.Vector3;
import Core.Math.Vector2Int;
import Core.Math.Orientation;
import Core.Math.CoordinateSpace;
import Core.Math.CommonMathUtility;
import Platform.PlatformWindow;
import Platform.PlatformInput;
import Engine.Camera.Camera;

namespace forge
{
	export class CameraController
	{
	public:

		CameraController(Camera &camera, PlatformInput *platformInput) :
		mCamera(camera),
        mPlatformInput(platformInput),
		mIsCameraRotationEnabled(false),
        mSpeed(10.0f),
        mPitchAngle(0.0f),
        mYawAngle(0.0f)
		{
		}

		const Camera& getCamera() const
		{
			return mCamera;
		}

		bool getIsRotationEnabled() const
		{
			return mIsCameraRotationEnabled;
		}

		void setIsRotationEnabled(bool isCameraRotationEnabled)
		{
			mIsCameraRotationEnabled = isCameraRotationEnabled;
		}

		void update(float deltaTime)
		{
			this->updateSpeed();
			if (mIsCameraRotationEnabled) {
				this->updateOrientation();
			}
			this->updatePosition(deltaTime);
		}

	private:

		void updateSpeed()
		{
			if (mPlatformInput->isKeyDown(PlatformInput::KeyCode::LeftShift)) {
				mSpeed = 250.0f;
			} else {
				mSpeed = 10.0f;
			}
		}

		void updatePosition(float deltaTime)
		{
			Vector3 movementDirection(0.0f, 0.0f, 0.0f);
			if (mPlatformInput->isKeyDown(PlatformInput::KeyCode::W)) {
				movementDirection += mCamera.getOrientation().getZAxis();
			}
			if (mPlatformInput->isKeyDown(PlatformInput::KeyCode::S)) {
				movementDirection -= mCamera.getOrientation().getZAxis();
			}
			if (mPlatformInput->isKeyDown(PlatformInput::KeyCode::D)) {
				movementDirection += mCamera.getOrientation().getXAxis();
			}
			if (mPlatformInput->isKeyDown(PlatformInput::KeyCode::A)) {
				movementDirection -= mCamera.getOrientation().getXAxis();
			}

			const float movementDirectionMagnitude = movementDirection.getMagnitude();
			if (movementDirectionMagnitude > 0.0f) {
				movementDirection /= movementDirectionMagnitude;
			}

			mCamera.setPosition(mCamera.getPosition() + movementDirection * mSpeed * deltaTime);
		}

		void updateOrientation()
		{
			this->updateAngles();
			Orientation newOrientation;
			newOrientation.resetToIdentity();
			newOrientation.rotateAboutWorldSpaceYAxis(mYawAngle);
			newOrientation.rotateAboutObjectSpaceXAxis(mPitchAngle);
			mCamera.setOrientation(newOrientation);
		}

		void updateAngles()
		{
			for (std::size_t eventIndex = 0; eventIndex < mPlatformInput->getEventCount(); ++eventIndex) {
				const PlatformInput::Event &event = mPlatformInput->getEvent(eventIndex);
				if (event.type != PlatformInput::EventType::MouseMotion) {
					continue;
				}

				mYawAngle += event.data.mouseMovementData.mMovement.mX * 0.15f;
				mPitchAngle -= event.data.mouseMovementData.mMovement.mY * 0.15f;
				mPitchAngle = clamp(mPitchAngle, -89.0f, 89.0f);
			}
		}

		PlatformInput *const mPlatformInput;
		Camera &mCamera;
		bool mIsCameraRotationEnabled;
		float mSpeed;
		float mPitchAngle;
		float mYawAngle;
	};
}