__kernel void entryPoint(__global uchar4 *frameImage,
                         uint2 frameImageResolution)
{
    // Get the coordinates of the pixel for which this kernel instance is being executed for
	int2 pixelCoords;
	pixelCoords.x = get_global_id(0);
	pixelCoords.y = get_global_id(1);

	// Calculate the index of the pixel data for this pixel
	int pixelIndex = frameImageResolution.x * pixelCoords.y + pixelCoords.x;
    frameImage[pixelIndex].x = 255;
    frameImage[pixelIndex].y = 255;
    frameImage[pixelIndex].z = 255;
    frameImage[pixelIndex].w = 255;
}