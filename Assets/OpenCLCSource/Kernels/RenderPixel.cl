#include "Assets/OpenCLCSource/Include/Ray.cl"
#include "Assets/SharedSource/SharedAABB.h"
#include "Assets/SharedSource/SharedDebugAABB.h"
#include "Assets/SharedSource/SharedTexture.h"
#include "Assets/OpenCLCSource/Include/Random.cl"
#include "Assets/OpenCLCSource/Include/Utility.cl"
#include "Assets/OpenCLCSource/include/Voxel.cl"
#include "Assets/OpenCLCSource/include/IntersectionTests.cl"

struct RayHitData
{
	float3 mColor;
	float3 mPoint;
	float3 mNormal;
};

bool traceRay(struct Ray ray,
			  __global struct VoxelData *voxelOctreeNodesArray,
			  uint voxelOctreeDepth,
			  long3 voxelGridMinCoords,
			  long3 voxelGridMaxCoords,
			  float maxDistance,
			  int isOctreeVisualizationEnabled,
			  __global struct SharedTexture *texturesBuffer,
			  struct RayHitData *rayHitData)
{
	struct RayAndVoxelOctreeIntersectionData rayAndVoxelOctreeIntersectionData;
	if (rayAndVoxelOctreeIntersectionTest(ray, voxelOctreeNodesArray, voxelOctreeDepth, voxelGridMinCoords, voxelGridMaxCoords, maxDistance, isOctreeVisualizationEnabled, &rayAndVoxelOctreeIntersectionData)) {
		// The number of coordinates in the intersection point that have values that make them potentially part of a voxel's border
		float3 rayHitPointFractionalPart = rayAndVoxelOctreeIntersectionData.mPoint - floor(rayAndVoxelOctreeIntersectionData.mPoint);
		int numberOfCoordinatesInBorderRange = 0;
		for (int i = 0; i < 3; ++i) {
			if (rayHitPointFractionalPart[i] > 0.4f && rayHitPointFractionalPart[i] < 0.6f) {
				++numberOfCoordinatesInBorderRange;
			}
		}

		// The fractional part of one of the coordinates of the intersection point will be 0.5f, because of the the way the voxels are placed in the world.
		// So at least one of the other coordinates must be in the border range for the intersection point to be a part of a voxel's border
		{
			if (numberOfCoordinatesInBorderRange > 1) {
				rayHitData->mColor.x = 0;
				rayHitData->mColor.y = 0;
				rayHitData->mColor.z = 0;
			} else {
				// Calculate the texel coordinates from the uv coordinates
				uint2 texelCoordinates;
				texelCoordinates = convert_uint2(floor(rayAndVoxelOctreeIntersectionData.mUVCoords * 15.0f));
				texelCoordinates = clamp(texelCoordinates, (uint2)(0, 0), (uint2)(15, 15));
					
				rayHitData->mColor.x = texturesBuffer[0].mTexels[texelCoordinates.x][texelCoordinates.y].x;
				rayHitData->mColor.y = texturesBuffer[0].mTexels[texelCoordinates.x][texelCoordinates.y].y;
				rayHitData->mColor.z = texturesBuffer[0].mTexels[texelCoordinates.x][texelCoordinates.y].z;
			}
		}
		
		rayHitData->mPoint = rayAndVoxelOctreeIntersectionData.mPoint;
		rayHitData->mNormal = rayAndVoxelOctreeIntersectionData.mNormal;
		return true;
	} else {
		return false;
	}
}

float3 getBackgroundColorForRay(struct Ray ray)
{
	float3 horizonColor = (float3)(170.0f / 255.0f, 209.0f / 255.0f, 254.0f / 255.0f);
	float3 skyColor = (float3)(120.0f / 255.0f, 167.0f / 255.0f, 255.0f / 255.0f);
	float mixParam = 1.0f - (1.0f - fabs(ray.mDirection.y)) * (1.0f - fabs(ray.mDirection.y));
	return mix(horizonColor, skyColor, mixParam);
}

float3 calculatePixelColor(int2 pixelCoords,
						   int2 outputImageResolution,
						   float3 cameraPosition, // The position of the camera in world space
						   float3 cameraOrientationXAxis, // The x axis basis vector of the camera orientation
						   float3 cameraOrientationYAxis, // The y axis basis vector of the camera orientation
						   float3 cameraOrientationZAxis, // The z axis basis vector of the camera orientation
						   float cameraVerticalFieldOfViewInDegrees, // The vertical field of view of the camera, specified in degrees
						   __global struct Voxel *voxelOctreeNodesArray,
						   uint voxelOctreeDepth,
						   __global struct SharedTexture *texturesBuffer,
						   __global struct SharedDebugAABB *debugAABBsArray,
						   int debugAABBArrayLength,
						   int isOctreeVisualizationEnabled)
{
	// Get the camera ray for the pixel
	struct Ray cameraRayForPixel = getCameraRayForPixel(cameraPosition,
														cameraOrientationXAxis,
														cameraOrientationYAxis,
														cameraOrientationZAxis,
														cameraVerticalFieldOfViewInDegrees,
														pixelCoords,
														outputImageResolution);

	for (int i = 0; i < debugAABBArrayLength; ++i) {
		// Create an AABB that represents the current single voxel edit coords
		struct SharedAABB singleEditVoxelAABB;
		singleEditVoxelAABB.mMinPoint = debugAABBsArray[i].mAABB.mMinPoint;
		singleEditVoxelAABB.mMaxPoint = debugAABBsArray[i].mAABB.mMaxPoint;
		struct RayAndAABBIntersectionData rayAndSingleEditVoxelAABBIntersectionData;
		if (rayAndAABBIntersectionTest(cameraRayForPixel, singleEditVoxelAABB, &rayAndSingleEditVoxelAABBIntersectionData, MAXFLOAT)) {
			float3 rayHitPoint = cameraRayForPixel.mOrigin + cameraRayForPixel.mDirection * rayAndSingleEditVoxelAABBIntersectionData.mEntryDistance;
			float3 rayHitPointFractionalPart = rayHitPoint - floor(rayHitPoint);

			int numberOfCoordinatesInBorderRange = 0;
			for (int i = 0; i < 3; ++i) {
				if (rayHitPointFractionalPart[i] > 0.4f && rayHitPointFractionalPart[i] < 0.6f) {
					++numberOfCoordinatesInBorderRange;
				}
			}

			// The fractional part of one of the coordinates of the intersection point will be 0.5f, because of the the way the voxels are placed in the world.
			// So at least one of the other coordinates must be in the border range for the intersection point to be a part of a voxel's border
			if (numberOfCoordinatesInBorderRange > 1) {
				// Give the pixel the debug AABB color
				return debugAABBsArray[i].mColor;
			}
		}
	}

	int octreeRootNodeScale = 2;
	for (uint i = 1; i < voxelOctreeDepth - 1; ++i) {
		octreeRootNodeScale *= 2;
	}
	long octreeRootNodeHalfScale = octreeRootNodeScale / 2.0f;
	long3 voxelGridMinCoords;
	voxelGridMinCoords.x = -octreeRootNodeHalfScale;
	voxelGridMinCoords.y = -octreeRootNodeHalfScale;
	voxelGridMinCoords.z = -octreeRootNodeHalfScale;
	long3 voxelGridMaxCoords;
	voxelGridMaxCoords.x = octreeRootNodeHalfScale - 1;
	voxelGridMaxCoords.y = octreeRootNodeHalfScale - 1;
	voxelGridMaxCoords.z = octreeRootNodeHalfScale - 1;
	float octreeRootNodeFloatHalfScale = (float)octreeRootNodeHalfScale;

	struct RayHitData rayHitData;
	if (traceRay(cameraRayForPixel, voxelOctreeNodesArray, voxelOctreeDepth, voxelGridMinCoords, voxelGridMaxCoords, FLT_MAX, isOctreeVisualizationEnabled, texturesBuffer, &rayHitData)) {
		return rayHitData.mColor;
	} else {
		return getBackgroundColorForRay(cameraRayForPixel);
	}
}

// This kernel gets executed for every pixel in the backbuffer. The global ID in the first and second dimensions correspond
// to the integer coordinates of the pixel the current work item is being executed for
__kernel void entryPoint(float3 cameraPosition, // The position of the camera in world space
						 float3 cameraOrientationXAxis, // The x axis basis vector of the camera orientation
						 float3 cameraOrientationYAxis, // The y axis basis vector of the camera orientation
						 float3 cameraOrientationZAxis, // The z axis basis vector of the camera orientation
						 float cameraVerticalFieldOfViewInDegrees, // The vertical field of view of the camera, specified in degrees
						 __global struct Voxel *voxelOctreeNodesArray,
						 uint voxelOctreeDepth,
						 __global struct SharedTexture *texturesBuffer,
						 __global struct DebugAABB *debugAABBsArray,
						 int debugAABBArrayLength,
						 int isOctreeVisualizationEnabled,
						 __global uchar4 *pOutputUchar4Framebuffer) // An array in which each element represents the output data for a pixel
{
	// Get the coordinates of the pixel for which this kernel instance is being executed for
	int2 pixelCoords;
	pixelCoords.x = get_global_id(0);
	pixelCoords.y = get_global_id(1);

	// Get the resolution of the output image
	int2 outputImageResolution;
	outputImageResolution.x = get_global_size(0);
	outputImageResolution.y = get_global_size(1);

	// Calculate the index of the pixel data for this pixel
	int pixelIndex = outputImageResolution.x * pixelCoords.y + pixelCoords.x;

	float3 pixelColor = calculatePixelColor(pixelCoords,
											outputImageResolution,
											cameraPosition,
											cameraOrientationXAxis,
											cameraOrientationYAxis,
											cameraOrientationZAxis,
											cameraVerticalFieldOfViewInDegrees,
											voxelOctreeNodesArray,
											voxelOctreeDepth,
											texturesBuffer,
											debugAABBsArray,
											debugAABBArrayLength,
											isOctreeVisualizationEnabled);

	{ // Apply gamma correction
		float gammaCorrectionExponent = 1.0f / 2.2f; 
		pixelColor = pow(pixelColor, (float3)(gammaCorrectionExponent, gammaCorrectionExponent, gammaCorrectionExponent));
	}

	{ // Convert the RGB pixel color to uchar and set the pixel color in the uchar4 image buffer
		pOutputUchar4Framebuffer[pixelIndex].x = (uchar)(255.0f * pixelColor.x);
		pOutputUchar4Framebuffer[pixelIndex].y = (uchar)(255.0f * pixelColor.y);
		pOutputUchar4Framebuffer[pixelIndex].z = (uchar)(255.0f * pixelColor.z);
		pOutputUchar4Framebuffer[pixelIndex].w = 255;
	}
}