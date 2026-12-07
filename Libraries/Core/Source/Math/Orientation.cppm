export module Core.Math.Orientation;

import Core.Math.Vector3;
import Core.Math.Matrix3x3;

namespace forge
{
	// Represents an orientation in 3D
	// TODO: Must add Matrix3x3 orthogonalization
	export class Orientation
	{
	public:

		// Get the normalized x axis basis vector of the orientation
		constexpr Vector3 getXAxis() const
		{
			return mOrientationMatrix.getFirstRowVector3();
		}

		// Get the normalized y axis basis vector of the orientation
		constexpr Vector3 getYAxis() const
		{
			return mOrientationMatrix.getSecondRowVector3();
		}

		// Get the normalized z axis basis vector of the orientation
		constexpr Vector3 getZAxis() const
		{
			return mOrientationMatrix.getThirdRowVector3();
		}

		// Get a rotation matrix that represents this orientation
		constexpr const Matrix3x3& getMatrix3x3() const
		{
			return mOrientationMatrix;
		}

		constexpr void setMatrix3x3(const Matrix3x3 &matrix3x3)
		{
			mOrientationMatrix = matrix3x3;
		}

		constexpr void resetToIdentity()
		{
			mOrientationMatrix.resetToIdentity();
		}

		/// @brief Rotate the orientation about the object space x axis
		/// @param angleInDegrees The angle that specifies the amount of rotation in degrees
		constexpr void rotateAboutObjectSpaceXAxis(float angleInDegrees)
		{
			Matrix3x3 rotateAboutXAxisMatrix;
			Matrix3x3::getRotateAboutXAxisMatrix(angleInDegrees, rotateAboutXAxisMatrix);

			// Apply the object space rotation first
			mOrientationMatrix = rotateAboutXAxisMatrix * mOrientationMatrix;
		}

		/// @brief Rotate the orientation about the world space y axis
		/// @param angleInDegrees The angle that specifies the amount of rotation in degrees
		constexpr void rotateAboutWorldSpaceYAxis(float angleInDegrees)
		{
			Matrix3x3 rotateAboutYAxisMatrix;
			Matrix3x3::getRotateAboutYAxisMatrix(angleInDegrees, rotateAboutYAxisMatrix);

			mOrientationMatrix *= rotateAboutYAxisMatrix;
		}

	private:

		// A rotation matrix that represents this orientation
		Matrix3x3 mOrientationMatrix;
	};
}