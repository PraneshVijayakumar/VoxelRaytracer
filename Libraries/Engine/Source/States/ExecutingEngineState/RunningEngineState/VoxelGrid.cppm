export module Engine.States.ExecutingEngineState.RunningEngineState.VoxelGrid;

import std;
import Core.Math.AABB;
import Core.Math.Vector3Int;
import Core.Math.IntegerMathUtility;
import Core.Event.Event;
import Core.Containers.Array;
import Core.Logging;
import Core.Utility.Utility;

namespace forge
{
	// A 3D grid of voxels
	export class VoxelGrid
	{
	public:

		using VoxelCoordType = std::int32_t;

		// Represents a single voxel of any kind, including an empty voxel
		class VoxelData
		{
		public:

			bool getIsEmpty() const
			{
				return mVoxelID == 0;
			}

			std::uint8_t mVoxelID = 0;
		};

		VoxelGrid(VoxelCoordType octreeDepth) :
		mOctreeDepth(octreeDepth)
		{
			mSideLength = power<VoxelCoordType, unsigned int>(2, octreeDepth - 1);

			const VoxelCoordType halfSideLength = mSideLength / 2;
			mMinVoxelCoords = Vector3Int<VoxelCoordType>(-halfSideLength, -halfSideLength, -halfSideLength);
			mMaxVoxelCoords = Vector3Int<VoxelCoordType>(halfSideLength - 1, halfSideLength - 1, halfSideLength - 1);

			mAABB.setMinPoint(Vector3(static_cast<float>(-halfSideLength) - 0.5f, static_cast<float>(-halfSideLength) - 0.5f, static_cast<float>(-halfSideLength) - 0.5f));
			mAABB.setMaxPoint(Vector3(static_cast<float>(halfSideLength) - 0.5f, static_cast<float>(halfSideLength) - 0.5f, static_cast<float>(halfSideLength) - 0.5f));

			// Allocate the voxel data array
			const std::size_t sideLengthSizeType = static_cast<std::size_t>(mSideLength);
			mVoxelDataArray = Array<VoxelData>(sideLengthSizeType * sideLengthSizeType * sideLengthSizeType * 2);
			for (std::size_t i = 0; i < mVoxelDataArray.getElementCount(); ++i) {
				mVoxelDataArray[i].mVoxelID = 0;
			}
		}

		std::uint32_t getOctreeDepth() const
		{
			return mOctreeDepth;
		}

		/// @brief Get the coordinates of the bottom left voxel
		/// @return The coordinates of the bottom left voxel
		Vector3Int<VoxelCoordType> getMinVoxelCoords() const
		{
			return mMinVoxelCoords;
		}

		/// @brief Get the coordinates of the top right voxel
		/// @return The coordinates of the top right voxel
		Vector3Int<VoxelCoordType> getMaxVoxelCoords() const
		{
			return mMaxVoxelCoords;
		}

		VoxelCoordType getSideLength() const
		{
			return mSideLength;
		}

		/// @brief Get the voxel data for the voxel at the given coordinates
		/// @param voxelCoords The coordinates of the voxel
		/// @return The voxel data
		VoxelData getVoxelData(const Vector3Int<VoxelCoordType> &voxelCoords) const
		{
			return mVoxelDataArray[convertVoxelCoordsToArrayIndex(voxelCoords)];
		}

		/// @brief Set the voxel data for the voxel at the given coordinates
		/// @param voxelCoords The coordinates of the voxel
		/// @param voxelData The new voxel datum for the voxel
		void setVoxelData(const Vector3Int<VoxelCoordType> &voxelCoords, const VoxelData &voxelData)
		{
			if (voxelData.getIsEmpty()) { // If the voxel being placed is empty
				// Get the Morton code for the voxel coords
				std::uint32_t voxelCoordsMortonCode = getMortonCodeForVoxelCoords(voxelCoords);

				// If the voxel is already the empty voxel, nothing needs to be done
				if (mVoxelDataArray[voxelCoordsMortonCode].mVoxelID == 0) {
					return;
				}

				// Set the voxel's data in the voxel data array.
				// Set the leaf node bit of the Morton key and use that number as the index for the voxel
				mVoxelDataArray[voxelCoordsMortonCode] = voxelData;

				// Update the bit in the parent node's bitfield that indicates whether this child node exists or not
				std::uint32_t mortonCodeOfParentNodeOfVoxel = bitwiseRightShiftInteger<std::uint32_t>(voxelCoordsMortonCode, 3);
				std::uint8_t childNodeIndex = static_cast<std::uint8_t>(voxelCoordsMortonCode & 0x00000007);
				mVoxelDataArray[mortonCodeOfParentNodeOfVoxel].mVoxelID &= ~bitwiseLeftShiftInteger<std::uint8_t>(1, childNodeIndex);
				onVoxelOctreeNodeUpdated.invoke(mortonCodeOfParentNodeOfVoxel, mVoxelDataArray[mortonCodeOfParentNodeOfVoxel].mVoxelID);

				{ // Update all the necessary child node bitfields of the octree node hierarchy to reflect the voxel that was updated
					// This is the morton code for the current octree node
					std::uint32_t currentOctreeNodeMortonCode = mortonCodeOfParentNodeOfVoxel;
					// Each iteration of this loop processes one node.
					// The iteration happens from the bottom of the hierarchy to the top, starting from level 7 of the octree
					for (std::uint32_t i = 0; i < mOctreeDepth - 2; ++i) {
						// This is the Morton key of the parent node of the current node
						std::uint32_t parentNodeMortonCode = bitwiseRightShiftInteger<std::uint32_t>(currentOctreeNodeMortonCode, 3);

						if (mVoxelDataArray[currentOctreeNodeMortonCode].mVoxelID == 0) {
							std::uint8_t childNodeIndex = static_cast<std::uint8_t>(currentOctreeNodeMortonCode & 0x00000007);
							mVoxelDataArray[parentNodeMortonCode].mVoxelID &= ~bitwiseLeftShiftInteger<std::uint8_t>(1, childNodeIndex);
							onVoxelOctreeNodeUpdated.invoke(parentNodeMortonCode, mVoxelDataArray[parentNodeMortonCode].mVoxelID);
						} else {
							break;
						}

						// The current node for the next iteration is the parent node of this iteration
						currentOctreeNodeMortonCode = parentNodeMortonCode;
					}
				}
			} else { // If the voxel being placed is non-empty
				// Get the Morton key for the voxel coords
				std::uint32_t voxelCoordsMortonCode = getMortonCodeForVoxelCoords(voxelCoords);

				// Set the voxel's data in the voxel data array.
				// Set the leaf node bit of the Morton key and use that number as the index for the voxel
				mVoxelDataArray[voxelCoordsMortonCode] = voxelData;

				{ // Update all the necessary child node bitfields of the octree node hierarchy to reflect the voxel that was updated
					// This is the morton code for the current octree node
					std::uint32_t currentOctreeNodeMortonCode = voxelCoordsMortonCode;
					// Each iteration of this loop processes one parent node. The iteration happens from the bottom of the hierarchy to the top
					for (std::uint32_t i = 0; i < mOctreeDepth - 1; ++i) {
						// This is the Morton key of the parent node of the current node
						std::uint32_t parentNodeMortonKey = bitwiseRightShiftInteger<std::uint32_t>(currentOctreeNodeMortonCode, 3);
						// This indicates the position of the bit in the parent node's bitfield that indicates whether this child node exists or not
						std::uint8_t childNodeIndex = static_cast<std::uint8_t>(currentOctreeNodeMortonCode & 0x00000007);
						// This is a bitfield with the bit that indicates this child node set to true
						std::uint8_t childNodeBitfieldPositionValue = bitwiseLeftShiftInteger<std::uint8_t>(1, childNodeIndex);

						// If the parent node already exists
						if (mVoxelDataArray[parentNodeMortonKey].mVoxelID & childNodeBitfieldPositionValue) {
							// If the parent node already exists, then a path from the top of the hierarchy to the current node must exist.
							// So there is no need to update the bitfields of any more nodes
							break;
						} else {
							// Update the bit in the parent node's bitfield that indicates whether this child node exists or not
							mVoxelDataArray[parentNodeMortonKey].mVoxelID |= childNodeBitfieldPositionValue;
							onVoxelOctreeNodeUpdated.invoke(parentNodeMortonKey, mVoxelDataArray[parentNodeMortonKey].mVoxelID);
						}

						// The current node for the next iteration is the parent node of this iteration
						currentOctreeNodeMortonCode = parentNodeMortonKey;
					}
				}
			}
		}

		/// @brief Checks if the given voxel coordinates are within the bounds of the voxel grid
		/// @param pVoxelCoordinates The voxel coordinates to check
		/// @return True if the given voxel coordinates are within the bounds of the voxel grid, false otherwise
		bool areCoordinatesWithinBounds(const Vector3Int<VoxelCoordType> &pVoxelCoordinates) const
		{
			return pVoxelCoordinates.mX >= mMinVoxelCoords.mX && pVoxelCoordinates.mX <= mMaxVoxelCoords.mX &&
				   pVoxelCoordinates.mY >= mMinVoxelCoords.mY && pVoxelCoordinates.mY <= mMaxVoxelCoords.mY &&
				   pVoxelCoordinates.mZ >= mMinVoxelCoords.mZ && pVoxelCoordinates.mZ <= mMaxVoxelCoords.mZ;
		}

		// Get the AABB of the voxel grid. Any point inside this AABB will be intersect a voxel
		AABB getAABB() const
		{
			return mAABB;
		}

		Array<VoxelData>* getVoxelDataArray()
		{
			return &mVoxelDataArray;
		}

		const Array<VoxelData>* getVoxelDataArray() const
		{
			return &mVoxelDataArray;
		}

		/// @brief Converts 3D voxel coordinates into an index that can be used on a contiguous voxel data array
		/// @param voxelCoords The coordinates of the voxel
		/// @return The index of the element in the voxel data array the represents the voxel with the given coordinates
		std::size_t convertVoxelCoordsToArrayIndex(const Vector3Int<VoxelCoordType> &voxelCoords) const
		{
			// Do nothing if the givel voxel coordinates are out of bounds
			if (!areCoordinatesWithinBounds(voxelCoords)) {
				Logging::logError()(u8"The voxel coordinates given to the convertVoxelCoordsToArrayIndex function are out of bounds");
				return 0;
			}

			return getMortonCodeForVoxelCoords(voxelCoords);
		}

		Event<std::uint32_t, std::uint8_t> onVoxelOctreeNodeUpdated;

	private:

		std::uint32_t getMortonCodeForVoxelCoords(const Vector3Int<VoxelCoordType> &voxelCoords) const
		{
			Vector3Int<std::uint32_t> remappedCoords;

			// Remapping the voxel coordinates so that they are positive, essentially converting them to the range of the unsigned integer that is the same size as VoxelCoordType
			remappedCoords.mX = static_cast<std::uint32_t>(voxelCoords.mX - mMinVoxelCoords.mX);
			remappedCoords.mY = static_cast<std::uint32_t>(voxelCoords.mY - mMinVoxelCoords.mY);
			remappedCoords.mZ = static_cast<std::uint32_t>(voxelCoords.mZ - mMinVoxelCoords.mZ);

			return (part1By2For32BitInteger(remappedCoords.mZ) << 2) |
				   (part1By2For32BitInteger(remappedCoords.mY) << 1) |
				   part1By2For32BitInteger(remappedCoords.mX) |
				   bitwiseLeftShiftInteger<std::uint32_t>(1, (mOctreeDepth - 1) * 3);
		}

		std::uint32_t part1By2For32BitInteger(std::uint32_t value) const
		{
			// value used bits are now 00000000000000000000001111111111

			value = (value ^ (value << 16)) & 0b00000011000000000000000011111111;
			// value used bits are now 00000011000000000000000011111111

			value = (value ^ (value << 8)) &  0b00000011000000001111000000001111;
			// value used bits are now 00000011000000001111000000001111

			value = (value ^ (value << 4)) &  0b00000011000011000011000011000011;
			// value used bits are now 00000011000011000011000011000011

			value = (value ^ (value << 2)) &  0b00001001001001001001001001001001;
			// value used bits are now 00001001001001001001001001001001

			return value;
		}

		// The hash table that holds the data for all the voxels
		Array<VoxelData> mVoxelDataArray;
		const std::uint32_t mOctreeDepth;
		// The coordinates of the bottom left voxel
		Vector3Int<VoxelCoordType> mMinVoxelCoords;
		// The coordinates of the top right voxel
		Vector3Int<VoxelCoordType> mMaxVoxelCoords;
		// The lengths of the voxel grid in all the dimension
		VoxelCoordType mSideLength;
		// The AABB of the voxel grid. Any point inside this AABB will be intersect a voxel
		AABB mAABB;
	};
}