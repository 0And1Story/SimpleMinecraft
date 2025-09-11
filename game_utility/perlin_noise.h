/**
  * @file   perlin_noise.h
  * @author 0And1Story
  * @date   2025-09-11
  * @brief  
  */

#ifndef _PERLIN_NOISE_H_
#define _PERLIN_NOISE_H_

#include <algorithm>
#include <random>
#include <numeric>

namespace Game {

class PerlinNoise {
private:
    int p[512]{}; // grad table

public:
    PerlinNoise() : PerlinNoise(std::random_device{}()) {}

    explicit PerlinNoise(unsigned int seed) {
        std::clog << "Perlin Noise Seed: " << seed << std::endl;

        std::mt19937 rnd(seed);
        int permutation[256];
        std::iota(permutation, permutation + 256, 0);
        std::shuffle(permutation, permutation + 256, rnd);

        for (int i = 0; i < 256; i++) {
            p[i] = permutation[i];
            p[256 + i] = permutation[i];
        }
    }

    // 2D Perlin Noise
    float noise2D(float x, float y) {
        int X = (int)floor(x) & 255;
        int Y = (int)floor(y) & 255;

        x -= floor(x);
        y -= floor(y);

        float u = fade(x);
        float v = fade(y);

        int A = p[X] + Y;
        int B = p[X+1] + Y;

        return lerp(
            lerp(grad(p[A], x, y), grad(p[B], x-1, y), u),
            lerp(grad(p[A+1], x, y-1), grad(p[B+1], x-1, y-1), u),
            v
        );
    }

private:
    static inline float fade(float t) {
        return t * t * t * (t * (t * 6 - 15) + 10);
    }

    static inline float lerp(float a, float b, float t) {
        return a + t * (b - a);
    }

    static inline float grad(int hash, float x, float y) {
        int h = hash & 7;
        float u = h < 4 ? x : y;
        float v = h < 4 ? y : x;
        return ((h & 1) ? -u : u) + ((h & 2) ? -2.0f * v : 2.0f * v);
    }
};

}

#endif //_PERLIN_NOISE_H_
