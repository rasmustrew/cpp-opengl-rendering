#pragma once
#include <array>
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

template <size_t N, size_t M, size_t O>
inline std::array<std::array<std::array<float, O>, M>, N> CreateRandom2dPerlinNoiseInput(float min, float max) {
	std::array<std::array<std::array<float, O>, M>, N> values{};
	for (size_t i = 0; i < N; ++i) {
		std::array<std::array<float, O>, M> middle{};
		for (size_t j = 0; j < M; j++) {
			std::array<float, O> innerMost = CreateRandomFloatArray<O>(min, max);
			middle[j] = innerMost;
		}
		values[i] = middle;
	}
	return values;
}

template <size_t N, size_t M, size_t O, size_t P>
inline std::array<std::array<std::array<std::array<float, P>, O>, M>, N> CreateRandom3dPerlinNoiseInput(float min, float max) {
	std::array<std::array<std::array<std::array<float, P>, O>, M>, N> values{};
	for (size_t i = 0; i < N; ++i) {
		std::array<std::array<std::array<float, P>, O>, M> middle{};
		for (size_t j = 0; j < M; j++) {
			std::array<std::array<float, P>, O> inner{};
			for (size_t k = 0; k < O; k++) {
				std::array<float, P> innerMost = CreateRandomFloatArray<P>(min, max);
				inner[k] = innerMost;
			}
			middle[j] = inner;
		}
		values[i] = middle;
	}
	return values;
}
