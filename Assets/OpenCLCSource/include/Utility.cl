#ifndef FORGE_CL_UTILITY_CLH
#define FORGE_CL_UTILITY_CLH

#include "Assets/OpenCLCSource/Include/Ray.cl"

// Get the camera ray for a pixel
struct Ray getCameraRayForPixel(float3 cameraPosition, // The position of the camera in world space
								float3 cameraOrientationXAxis, // The x axis basis vector of the camera orientation
								float3 cameraOrientationYAxis, // The y axis basis vector of the camera orientation
								float3 cameraOrientationZAxis, // The z axis basis vector of the camera orientation
								float cameraVerticalFieldOfViewInDegrees, // The vertical field of view of the camera, specified in degrees
								int2 pixelCoords, // The coordinates of the pixel for which to get the camera ray
								int2 imageResolution) // The resolution of the image		
{
	struct Ray cameraRay;

	// The origin of the ray is the position of the camera
	cameraRay.mOrigin = cameraPosition;

	const float verticalViewExtent = tan(radians(cameraVerticalFieldOfViewInDegrees / 2.0f));
	const float heightToWidthMultiplier = (float)(imageResolution.x) / (float)(imageResolution.y);
	const float horizontalViewExtent = verticalViewExtent * heightToWidthMultiplier;

	// Calculate the direction of the ray in camera space
	cameraRay.mDirection.x = mix(-horizontalViewExtent, horizontalViewExtent, (float)(pixelCoords.x) / (float)(imageResolution.x - 1));
	cameraRay.mDirection.y = mix(-verticalViewExtent, verticalViewExtent, (float)(pixelCoords.y) / (float)(imageResolution.y - 1));
	cameraRay.mDirection.z = 1.0f;

	// Convert the direction to world space
	cameraRay.mDirection = cameraOrientationXAxis * cameraRay.mDirection.x +
						  cameraOrientationYAxis * cameraRay.mDirection.y +
						  cameraOrientationZAxis * cameraRay.mDirection.z;

	// Normalize the direction
	cameraRay.mDirection = normalize(cameraRay.mDirection);

	return cameraRay;
}

#endif