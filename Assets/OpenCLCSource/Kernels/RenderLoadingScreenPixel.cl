float3 calculatePixelColor(int2 pixelCoords,
						   int2 outputImageResolution,
                           float timePassed)
{
    const float radius = 0.5f;
    const float heightToWidthMultipler = (float)outputImageResolution.x / (float)outputImageResolution.y;
    float2 normalizedPixelCoords;
    normalizedPixelCoords.x = (float)pixelCoords.x / (float)outputImageResolution.x;
    normalizedPixelCoords.y = (float)pixelCoords.y / (float)outputImageResolution.y;
    normalizedPixelCoords -= (float2)(0.5f, 0.5f);
    normalizedPixelCoords.x *= heightToWidthMultipler;

    float2 circlePosition;
    circlePosition.x = cos(timePassed * 3.0f);
    circlePosition.y = sin(timePassed * 3.0f);
    circlePosition *= 0.25f;

    if (distance(circlePosition, normalizedPixelCoords) < 0.03f) {
        return (float3)(1.0f, 1.0f, 1.0f);
    }

    if (fabs(length(normalizedPixelCoords) - 0.25f) < 0.005f) {
        return smoothstep((float3)(1.0f, 1.0f, 1.0f), (float3)(0.0f, 0.0f, 0.0f), fabs(length(normalizedPixelCoords) - 0.25f) / 0.005f);
    }

    return (float3)(0.0f, 0.0f, 0.0f);
}

__kernel void entryPoint(float timePassed,
						 __global uchar4 *outputImage) // An array in which each element represents the output data for a pixel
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
                                            timePassed);

	
	{ // Apply gamma correction
		float gammaCorrectionExponent = 1.0f / 2.2f;
		pixelColor = pow(pixelColor, (float3)(gammaCorrectionExponent, gammaCorrectionExponent, gammaCorrectionExponent));
	}

	{ // Convert the RGB pixel color to uchar and set the pixel color in the uchar4 image buffer
		outputImage[pixelIndex].x = (uchar)(255.0f * pixelColor.x);
		outputImage[pixelIndex].y = (uchar)(255.0f * pixelColor.y);
		outputImage[pixelIndex].z = (uchar)(255.0f * pixelColor.z);
		outputImage[pixelIndex].w = 255;
	}
}