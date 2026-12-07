export module Core.Math.Matrix3x3;

import std;
import Core.Math.FloatMathUtility;
import Core.Math.Vector3;

export namespace forge
{
	// A 3x3 square matrix
	class Matrix3x3
	{
	public:

		static constexpr void getRotateAboutXAxisMatrix(float angleInDegrees, Matrix3x3 &outMatrix)
		{
			const float cosOfAngle = std::cos(convertDegreesToRadians(angleInDegrees));
			const float sinOfAngle = std::sin(convertDegreesToRadians(angleInDegrees));

			// Set the elements for the first row
			outMatrix[0, 0] = 1.0f;
			outMatrix[0, 1] = 0.0f;
			outMatrix[0, 2] = 0.0f;

			// Set the elements for the second row
			outMatrix[1, 0] = 0.0f;
			outMatrix[1, 1] = cosOfAngle;
			outMatrix[1, 2] = sinOfAngle;

			// Set the elements for the third row
			outMatrix[2, 0] = 0.0f;
			outMatrix[2, 1] = -sinOfAngle;
			outMatrix[2, 2] = cosOfAngle;
		}

		static constexpr void getRotateAboutYAxisMatrix(float angleInDegrees, Matrix3x3 &outMatrix)
		{
			const float cosOfAngle = std::cos(convertDegreesToRadians(angleInDegrees));
			const float sinOfAngle = std::sin(convertDegreesToRadians(angleInDegrees));

			// Set the elements for the first row
			outMatrix[0, 0] = cosOfAngle;
			outMatrix[0, 1] = 0.0f;
			outMatrix[0, 2] = -sinOfAngle;

			// Set the elements for the second row
			outMatrix[1, 0] = 0.0f;
			outMatrix[1, 1] = 1.0f;
			outMatrix[1, 2] = 0.0f;

			// Set the elements for the third row
			outMatrix[2, 0] = sinOfAngle;
			outMatrix[2, 1] = 0.0f;
			outMatrix[2, 2] = cosOfAngle;
		}

		constexpr Matrix3x3()
		{
			this->resetToIdentity();
		}

		constexpr float& operator[](std::size_t rowIndex, std::size_t columnIndex)
		{
			return mElements[rowIndex][columnIndex];
		}

		constexpr const float& operator[](std::size_t rowIndex, std::size_t columnIndex) const
		{
			return mElements[rowIndex][columnIndex];
		}

		constexpr Matrix3x3& operator*=(const Matrix3x3 &otherMatrix)
		{
			// Implementing this in terms of the * operator, and not the other way around,
			// because this compound assignment operator needs to make a copy of the object being assigned to before assigning
			(*this) = (*this) * otherMatrix;
			return *this;
		}

		// Gets the first row of the matrix as a 3 component vector
		constexpr Vector3 getFirstRowVector3() const
		{
			return Vector3((*this)[0, 0], (*this)[0, 1], (*this)[0, 2]);
		}

		// Gets the second row of the matrix as a 3 component vector
		constexpr Vector3 getSecondRowVector3() const
		{
			return Vector3((*this)[1, 0], (*this)[1, 1], (*this)[1, 2]);
		}

		// Gets the third row of the matrix as a 3 component vector
		constexpr Vector3 getThirdRowVector3() const
		{
			return Vector3((*this)[2, 0], (*this)[2, 1], (*this)[2, 2]);
		}

		constexpr Matrix3x3 getTransposed() const
		{
			Matrix3x3 transposedMatrix;
			transposedMatrix[0, 0] = (*this)[0, 0];
			transposedMatrix[0, 1] = (*this)[1, 0];
			transposedMatrix[0, 2] = (*this)[2, 0];
			transposedMatrix[1, 0] = (*this)[0, 1];
			transposedMatrix[1, 1] = (*this)[1, 1];
			transposedMatrix[1, 2] = (*this)[2, 1];
			transposedMatrix[2, 0] = (*this)[0, 2];
			transposedMatrix[2, 1] = (*this)[1, 2];
			transposedMatrix[2, 2] = (*this)[2, 2];
			return transposedMatrix;
		}

		constexpr void resetToIdentity()
		{
			// Set the elements for the first row
			(*this)[0, 0] = 1.0f;
			(*this)[0, 1] = 0.0f;
			(*this)[0, 2] = 0.0f;

			// Set the elements for the second row
			(*this)[1, 0] = 0.0f;
			(*this)[1, 1] = 1.0f;
			(*this)[1, 2] = 0.0f;

			// Set the elements for the third row
			(*this)[2, 0] = 0.0f;
			(*this)[2, 1] = 0.0f;
			(*this)[2, 2] = 1.0f;
		}

		friend constexpr Matrix3x3 operator*(const Matrix3x3 &matrix1, const Matrix3x3 &matrix2)
		{
			Matrix3x3 newMatrix3x3;

			// Calculate the elements for the first row
			newMatrix3x3[0, 0] = matrix1[0, 0] * matrix2[0, 0] + matrix1[0, 1] * matrix2[1, 0] + matrix1[0, 2] * matrix2[2, 0];
			newMatrix3x3[0, 1] = matrix1[0, 0] * matrix2[0, 1] + matrix1[0, 1] * matrix2[1, 1] + matrix1[0, 2] * matrix2[2, 1];
			newMatrix3x3[0, 2] = matrix1[0, 0] * matrix2[0, 2] + matrix1[0, 1] * matrix2[1, 2] + matrix1[0, 2] * matrix2[2, 2];

			// Calculate the elements for the second row
			newMatrix3x3[1, 0] = matrix1[1, 0] * matrix2[0, 0] + matrix1[1, 1] * matrix2[1, 0] + matrix1[1, 2] * matrix2[2, 0];
			newMatrix3x3[1, 1] = matrix1[1, 0] * matrix2[0, 1] + matrix1[1, 1] * matrix2[1, 1] + matrix1[1, 2] * matrix2[2, 1];
			newMatrix3x3[1, 2] = matrix1[1, 0] * matrix2[0, 2] + matrix1[1, 1] * matrix2[1, 2] + matrix1[1, 2] * matrix2[2, 2];

			// Calculate the elements for the third row	
			newMatrix3x3[2, 0] = matrix1[2, 0] * matrix2[0, 0] + matrix1[2, 1] * matrix2[1, 0] + matrix1[2, 2] * matrix2[2, 0];
			newMatrix3x3[2, 1] = matrix1[2, 0] * matrix2[0, 1] + matrix1[2, 1] * matrix2[1, 1] + matrix1[2, 2] * matrix2[2, 1];
			newMatrix3x3[2, 2] = matrix1[2, 0] * matrix2[0, 2] + matrix1[2, 1] * matrix2[1, 2] + matrix1[2, 2] * matrix2[2, 2];

			return newMatrix3x3;
		}

	private:

		float mElements[3][3];
	};

	constexpr Vector3 operator*(const Vector3 &vector3, const Matrix3x3 &matrix3x3)
	{
		Vector3 newVector3;
		newVector3.mX = vector3.mX * matrix3x3[0, 0] + vector3.mY * matrix3x3[1, 0] + vector3.mZ * matrix3x3[2, 0];
		newVector3.mY = vector3.mX * matrix3x3[0, 1] + vector3.mY * matrix3x3[1, 1] + vector3.mZ * matrix3x3[2, 1];
		newVector3.mZ = vector3.mX * matrix3x3[0, 2] + vector3.mY * matrix3x3[1, 2] + vector3.mZ * matrix3x3[2, 2];
		return newVector3;
	}

	constexpr Vector3& operator*=(Vector3 &vector3, const Matrix3x3 &matrix3x3)
	{
		// Implementing this in terms of the * operator, and not the other way around, because this compound assignment operator needs to make a copy of itself.
		// It needs to make a copy because the x, y and z components are all used to calculate the new values for the x, y and z components.
		// If the components are assigned to as the values are calculated, then the new values will be used to calculate the values for the subsequent components.
		// That would yeild an incorrect result
		vector3 = vector3 * matrix3x3;
		return vector3;
	}
}