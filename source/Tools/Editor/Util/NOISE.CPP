#include <cmath>
#include <cstdlib>

#include "noise.h"
#include "mtl9937.h"

Noise::HashTable::HashTable (int32_t seed)
{
    int32_t i, j, temp;
    srand (seed);
    for (i=0; i<256; ++i) 
        value[i] = i;
    for (i=255; i>=0; --i) {
        j = rand() % 256;
        temp = value[i];
        value[i] = value[j];
        value[j] = temp;
    }
}

const Noise::HashTable Noise::hTable (14);

Noise::VecTable::VecTable (int32_t seed)
{
    float l;
    srand (seed);
    for (int32_t m=0; m<256; ++m) {
        do {
            x[m] = Dblrand (-1, 1);
            y[m] = Dblrand (-1, 1);
            z[m] = Dblrand (-1, 1);
            o[m] = Dblrand (-0.5, 0.5);
        } while ((l = x[m]*x[m] + y[m]*y[m] + z[m]*z[m]) > 1.0);
    l = 1.0f/(float)sqrt (l);
    x[m] *= l; y[m] *= l; z[m] *= l;
    }
}

const Noise::VecTable  Noise::vTable(14);

const jeVec3d Noise::bigvect = {1000.2f, 1000.5f, 1000.7f};

float Noise::NoiseAt (const jeVec3d &vec) const
{
    float x=vec.X+1e6f, y=vec.Y+1e6f, z=vec.Z+1e6f;
    int ix=int(x), iy=int(y), iz=int(z);

    float fx0=x-ix, fx1=fx0-1, fy0=y-iy, fy1=fy0-1, fz0=z-iz, fz1=fz0-1;
    float wx = Scurve(fx0), wy = Scurve(fy0), wz = Scurve(fz0);

    float vx0, vx1, vy0, vy1, vz0, vz1;
    int i;

    i = hTable (ix, iy, iz);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy0 + vTable.z[i]*fz0 + vTable.o[i];
    i = hTable (ix+1, iy, iz);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy0 + vTable.z[i]*fz0 + vTable.o[i];
    vy0 = vx0 + wx*(vx1-vx0);

    i = hTable (ix, iy+1, iz);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy1 + vTable.z[i]*fz0 + vTable.o[i];
    i = hTable (ix+1, iy+1, iz);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy1 + vTable.z[i]*fz0 + vTable.o[i];
    vy1 = vx0 + wx*(vx1-vx0);
    vz0 = vy0 + wy*(vy1-vy0);

    i = hTable (ix, iy, iz+1);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy0 + vTable.z[i]*fz1 + vTable.o[i];
    i = hTable (ix+1, iy, iz+1);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy0 + vTable.z[i]*fz1 + vTable.o[i];
    vy0 = vx0 + wx*(vx1-vx0);

    i = hTable (ix, iy+1, iz+1);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy1 + vTable.z[i]*fz1 + vTable.o[i];
    i = hTable (ix+1, iy+1, iz+1);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy1 + vTable.z[i]*fz1 + vTable.o[i];
    vy1 = vx0 + wx*(vx1-vx0);
    vz1 = vy0 + wy*(vy1-vy0);

    return (vz0 + wz*(vz1-vz0));
}

jeVec3d Noise::DNoiseAt (const jeVec3d &vec) const
{
    jeVec3d diff;
    jeVec3d_Subtract(&vec,&bigvect,&diff);
    jeVec3d sum;
    jeVec3d_Add(&vec,&bigvect,&sum);
    jeVec3d result;
    jeVec3d_Set(&result,NoiseAt (diff),NoiseAt (vec),NoiseAt (sum));
    return result;
}

float Noise::fBm (jeVec3d loc, float lambda, float omega, uint32_t octaves) const
{
    float factor=1;
    float val = NoiseAt (loc); 
    for (uint32_t i=0; i<(octaves-1); ++i) {
        jeVec3d_Scale(&loc,lambda,&loc);
        factor *= omega;
        val += NoiseAt(loc)*factor;
    }
    return val;
}

jeVec3d Noise::DfBm (jeVec3d loc, float lambda, float omega, uint32_t octaves) const
{
    float factor=1;
    jeVec3d val = DNoiseAt (loc); 
    for (uint32_t i=0; i<(octaves-1); ++i) {
        jeVec3d_Scale(&loc,lambda,&loc);
        factor *= omega;
        jeVec3d tmp = DNoiseAt(loc);
        jeVec3d_Scale(&tmp,factor,&tmp);
        jeVec3d_Add(&tmp,&val,&val);
    }
    return val;
}

float Noise::Turbulence (jeVec3d loc, float lambda, float omega, uint32_t octaves) const
{
    float factor=1;
    float val = (float)fabs(NoiseAt (loc)); 
    for (uint32_t i=0; i<(octaves-1); ++i) {
        jeVec3d_Scale(&loc,lambda,&loc);
        factor *= omega;
        val += factor*(float)fabs(NoiseAt (loc));
    }
    return val;
}

Noise2::HashTable::HashTable (int32_t seed)
{
    int32_t i, j, temp;
    srand (seed);
    for (i=0; i<256; ++i) 
        value[i] = i;
    for (i=255; i>=0; i--) {
        j = rand() % 256;
        temp = value[i];
        value[i] = value[j];
        value[j] = temp;
    }
}

const Noise2::HashTable Noise2::hTable (14);

Noise2::VecTable::VecTable (int32_t seed)
{
    float l;
    srand (seed);
    for (int32_t m=0; m<256; ++m) {
        do {
            x[m] = Dblrand (-1, 1);
            y[m] = Dblrand (-1, 1);
            o[m] = Dblrand (-0.5, 0.5);
        } while ((l = x[m]*x[m] + y[m]*y[m]) > 1.0);
    l = 1.0f / (float)sqrt (l);
    x[m] *= l; y[m] *= l;
    }
}

const Noise2::VecTable  Noise2::vTable (14);

float Noise2::NoiseAt (float x, float y) const
{
    x+=1e6;
    y+=1e6;
    int ix=int(x), iy=int(y);

    float fx0=x-ix, fx1=fx0-1, fy0=y-iy, fy1=fy0-1;
    float wx = Scurve(fx0), wy = Scurve(fy0);

    float vx0, vx1, vy0, vy1;
    int i;

    i = hTable (ix, iy);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy0 + vTable.o[i];
    i = hTable (ix+1, iy);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy0 + vTable.o[i];
    vy0 = vx0 + wx*(vx1-vx0);

    i = hTable (ix, iy+1);
    vx0 = vTable.x[i]*fx0 + vTable.y[i]*fy1 + vTable.o[i];
    i = hTable (ix+1, iy+1);
    vx1 = vTable.x[i]*fx1 + vTable.y[i]*fy1 + vTable.o[i];
    vy1 = vx0 + wx*(vx1-vx0);

    return (vy0 + wy*(vy1-vy0));
}

float Noise2::fBm (float x, float y, float lambda, float omega, uint32_t octaves) const
{
    float val = NoiseAt (x, y); 
    float factor = 1;
    for (uint32_t i=0; i<(octaves-1); ++i) {
        x *= lambda;
        y *= lambda;
        factor *= omega;
        val += factor*NoiseAt (x, y);
    }
    return val;
}

float Noise2::Turbulence (float x, float y, float lambda, float omega, uint32_t octaves) const
{
    float factor = 1;
    float val = (float)fabs(NoiseAt (x, y)); 
    for (uint32_t i=0; i<(octaves-1); ++i) {
        x *= lambda;
        y *= lambda;
        factor *= omega;
        val += factor*(float)fabs(NoiseAt (x, y));
    }
    return val;
}
