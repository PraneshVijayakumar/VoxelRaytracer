#ifndef FORGE_CL_RANDOM_CLH
#define FORGE_CL_RANDOM_CLH

__constant uint COMMON_SEED = 5;

// Constants used for hashing
__constant uint prime32_2 = 0x85EBCA77U;  // 0b10000101111010111100101001110111
__constant uint prime32_3 = 0xC2B2AE3DU;  // 0b11000010101100101010111000111101
__constant uint prime32_4 = 0x27D4EB2FU;  // 0b00100111110101001110101100101111
__constant uint prime32_5 = 0x165667B1U;  // 0b00010110010101100110011110110001

uint rotateLeft(uint valueToRotate, uint amountToRotateBy)
{
	return (valueToRotate << amountToRotateBy) | (valueToRotate >> (32 - amountToRotateBy));
}

uint hashAvalanche(uint accumulatedValue)
{
	// NOTE: Using a variation of the 32-bit xxHash algorithm for hashing

	uint result = accumulatedValue;
	result ^= result >> 15;
	result *= prime32_2;
	result ^= result >> 13;
	result *= prime32_3;
	result ^= result >> 16;

	return result;
}

uint initializeAccumulator(uint seed)
{
	return seed + prime32_5;
}

void hashAccumulate(uint *accumulator, uint valueToAccumulate)
{
	(*accumulator) = rotateLeft((*accumulator) + valueToAccumulate * prime32_3, 17) * prime32_4;
	(*accumulator) = hashAvalanche(*accumulator);
}

float hash2DGridWithSeed(uint seed, int2 coordinates)
{
	// NOTE: Using a variation of the 32-bit xxHash algorithm for hashing

	// Initialize the accumulator
	uint accumulator = initializeAccumulator(seed);

	// Eat first coordinate
	hashAccumulate(&accumulator, (uint)(coordinates.x + 2147482647));
	// Eat second coordinate
	hashAccumulate(&accumulator, (uint)(coordinates.y + 2147482647));

	return (float)(accumulator & 0x0000ffff) / 65535.0f;
}

float hash2DGrid(int2 coordinates)
{
	return hash2DGridWithSeed(COMMON_SEED, coordinates);
}

float hash3DGrid(const ulong seed, int3 coordinates)
{
	ulong hashState = seed;
	hashAccumulate(&hashState, (uint)(coordinates.x + 2147482647));
	hashAccumulate(&hashState, (uint)(coordinates.y + 2147482647));
	hashAccumulate(&hashState, (uint)(coordinates.z + 2147482647));
	return (float)(hashState & 0x000000000000ffff) / 65535.0f;
}

float valueNoise3D(const ulong seed, float3 coordinates)
{
	float3 fractionalParts;
	float3 integerParts;
	fractionalParts = fract(coordinates, &integerParts);
	int3 bottomLeftIntegerCoords;
	bottomLeftIntegerCoords = convert_int3(integerParts);

	float3 lerpParams = fractionalParts * fractionalParts * (3.0f - 2.0f * fractionalParts);

	float bottomBackLerpedParam = mix(hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(0, 0, 0)),
									  hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(1, 0, 0)),
									  lerpParams.x);
	float topBackLerpedParam = mix(hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(0, 1, 0)),
								   hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(1, 1, 0)),
								   lerpParams.x);
	float bottomFrontLerpedParam = mix(hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(0, 0, 1)),
									   hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(1, 0, 1)),
									   lerpParams.x);
	float topFrontLerpedParam = mix(hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(0, 1, 1)),
								    hash3DGrid(seed, bottomLeftIntegerCoords + (int3)(1, 1, 1)),
								    lerpParams.x);
	float backLerpedParam = mix(bottomBackLerpedParam, topBackLerpedParam, lerpParams.y);
	float frontLerpedParam = mix(bottomFrontLerpedParam, topFrontLerpedParam, lerpParams.y);

	return mix(backLerpedParam, frontLerpedParam, lerpParams.z);
}

#endif