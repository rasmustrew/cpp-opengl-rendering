#pragma once

#include <random>


inline std::mt19937& GetRandomGenerator() {
	static std::mt19937 generator(5);
	return generator;
}

inline float RandomFloat(float min, float max) {
	std::uniform_real_distribution<float> dist(min, max);
	return dist(GetRandomGenerator());
}

template <size_t N>
inline std::array<float, N> CreateRandomFloatArray(float min, float max) {
	std::array<float, N> values{};
	for (size_t i = 0; i < N; ++i) {
		values[i] = RandomFloat(min, max);
	}
	return values;
}