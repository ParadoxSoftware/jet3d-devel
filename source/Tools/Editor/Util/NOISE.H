#ifndef NOISE_H
#define NOISE_H

#include <vec3d.h>

inline float Dblrand (float min, float max)
{
  return (max-min) * (float(rand())/RAND_MAX) + min;
}

inline float Scurve (float val)
{
    return (val*val*(3.0f - 2.0f*val));  
}

class Noise
{
private:
        class HashTable
        {
        private:
                int32_t               value[256];
        public:
                                    HashTable (int32_t seed);

                int                 operator() (int32_t i1, int32_t i2, int32_t i3) const
                                    {
                                        return value[value[value[i1%256]^(i2%256)]^(i3%256)];
                                    }
        };

        class VecTable
        {
        public:
                float             x[256], y[256], z[256], o[256];

                                    VecTable (int32_t seed);
        };

static  const HashTable             hTable;
static  const VecTable              vTable;
static  const jeVec3d                bigvect;

public:
        float                     NoiseAt (const jeVec3d &) const;
        jeVec3d                     DNoiseAt (const jeVec3d &) const;

        float                     fBm (jeVec3d, float, float, uint32_t) const;
        jeVec3d                     DfBm (jeVec3d, float, float, uint32_t) const;

        float                     Turbulence (jeVec3d, float, float, uint32_t) const;
};

class Noise2
{
private:
        class HashTable
        {
        private:
                uint32_t              value[256];
        public:
                                    HashTable (int32_t seed);

                int                 operator() (int32_t i1, int32_t i2) const
                                    { return value[value[i1%256]^(i2%256)]; }
        };

        class VecTable
        {
        public:
                float             x[256], y[256], o[256];

                                    VecTable (int32_t seed);
        };

static  const HashTable             hTable;
static  const VecTable              vTable;

public:
        float                     NoiseAt (float, float) const;

        float                     fBm (float, float, float, float, uint32_t) const;

        float                     Turbulence (float, float, float, float, uint32_t) const;
};

#endif
