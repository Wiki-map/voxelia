/**
 * 
 * 
 *  cgmlib - a lightweight mathematics library for graphics
 * 
 *  to use add 
 *  #define CGM_IMPL
 *  #include "cgm_sg.h"
 * 
 */


#pragma once

#include <ostream>

using cgm_float = float;
using cgm_int  = int32_t;

#ifndef PI
    #define PI 3.14159265358979323846f
#endif

#ifndef EPSILON
    #define EPSILON 0.000001f
#endif

#ifndef DEG2RAD
    #define DEG2RAD (PI/180.0f)
#endif

#ifndef RAD2DEG
    #define RAD2DEG (180.0f/PI)
#endif

struct vec2 {
    cgm_float x,y;

    vec2();
    vec2(cgm_float all);
    vec2(cgm_float x,cgm_float y);

    vec2 operator +(const vec2 &b);
    vec2 operator -(const vec2 &b);
    vec2 operator *(cgm_float r);
    vec2 operator /(cgm_float r);

    vec2& operator +=(vec2 r);
    vec2& operator -=(vec2 r);

    vec2& operator *=(cgm_float r);
    vec2& operator /=(cgm_float r);

    bool operator ==(vec2 r);
    bool operator !=(vec2 r);

    friend std::ostream& operator<<(std::ostream &os,const vec2& val);

    void normalize();
    cgm_float lenght();
};

struct vec3 {
    cgm_float x,y,z;

    vec3();
    vec3(cgm_float all);
    vec3(cgm_float x,cgm_float y,cgm_float z);
    vec3(vec2 a,cgm_float z);

    vec3 operator +(const vec3 &b);
    vec3 operator -(const vec3 &b);
    vec3 operator *(cgm_float r);
    vec3 operator /(cgm_float r);

    vec3& operator +=(vec3 r);
    vec3& operator -=(vec3 r);

    vec3& operator *=(cgm_float r);
    vec3& operator /=(cgm_float r);

    bool operator ==(vec3 r);
    bool operator !=(vec3 r);

    friend std::ostream& operator<<(std::ostream &os,const vec3& val);

    void normalize();
    cgm_float lenght();
};


struct mat4;

struct vec4 {
    cgm_float x,y,z,w;

    vec4();
    vec4(cgm_float all);
    vec4(cgm_float x,cgm_float y,cgm_float z,cgm_float w);
    vec4(vec2 a,cgm_float z,cgm_float w);
    vec4(vec3 a,cgm_float w);

    vec4 operator +(const vec4 &b);
    vec4 operator -(const vec4 &b);
    vec4 operator *(cgm_float r);
    vec4 operator *(mat4 r);
    vec4 operator /(cgm_float r);

    vec4& operator +=(vec4 r);
    vec4& operator -=(vec4 r);

    vec4& operator *=(cgm_float r);
    vec4& operator *=(mat4 r);
    vec4& operator /=(cgm_float r);

    bool operator ==(vec4 r);
    bool operator !=(vec4 r);

    friend std::ostream& operator<<(std::ostream &os,const vec4& val);

    void normalize();
    cgm_float lenght();
};

struct mat4 {
    cgm_float v[16];

    mat4();
    mat4(cgm_float d);
    mat4(
        cgm_float m0,cgm_float m1,cgm_float m2,cgm_float m3,
        cgm_float m4,cgm_float m5,cgm_float m6,cgm_float m7,
        cgm_float m8,cgm_float m9,cgm_float m10,cgm_float m11,
        cgm_float m12,cgm_float m13,cgm_float m14,cgm_float m15
    );

    vec4 operator *(vec4 r);
    mat4 operator *(mat4 r);
    mat4& operator *=(mat4 r);

    bool operator ==(mat4 r);
    bool operator !=(mat4 r);

    friend std::ostream& operator<<(std::ostream &os,const mat4& val);
};

struct Rectangle {
    float x,y,w,h;
    Rectangle(float x,float y,float w,float h);
    Rectangle(vec2 p,float w,float h);
    Rectangle(vec2 p,vec2 s);
};

struct IRectangle {
    int32_t x,y,w,h;
    IRectangle(int32_t x,int32_t y,int32_t w,int32_t h);
};

namespace cgm {

    cgm_float radians(cgm_float deg);
    cgm_float degrees(cgm_float rad);

    cgm_float dot(vec2 a,vec2 b);
    cgm_float dot(vec3 a,vec3 b);
    cgm_float dot(vec4 a,vec4 b);

    vec2 normalize(vec2 a);
    vec3 normalize(vec3 a);
    vec4 normalize(vec4 a);

    vec3 cross(vec3 a,vec3 b);

    mat4 translate(cgm_float x,cgm_float y,cgm_float z);
    mat4 scale(cgm_float x,cgm_float y,cgm_float z);

    mat4 ortho(cgm_float left,cgm_float right,cgm_float top,cgm_float bot,cgm_float near,cgm_float far);
    mat4 perspective(cgm_float fov,cgm_float aspect,cgm_float near,cgm_float far);

    mat4 lookat(vec3 eye, vec3 target,vec3 up);

    cgm_float* valueptr(vec2 *a);
    cgm_float* valueptr(vec3 *a);
    cgm_float* valueptr(vec4 *a);
    cgm_float* valueptr(mat4 *a);

}

#ifdef CGM_IMPL

cgm_float cgm::radians(cgm_float deg) {
    return deg * DEG2RAD;
}

cgm_float cgm::degrees(cgm_float rad) {
    return rad * RAD2DEG;
}

vec2::vec2() {
    x = 0;
    y = 0;
}

vec2::vec2(cgm_float all) {
    x = all;
    y = all;
}

vec2::vec2(cgm_float x,cgm_float y) {
    this->x = x;
    this->y = y;
}

vec2 vec2::operator+(const vec2 &b) {
    return {x+b.x,y+b.y};
}
vec2 vec2::operator-(const vec2 &b) {
    return {x-b.x,y-b.y};
}
vec2 vec2::operator *(cgm_float r) {
    return {x*r,y*r};
}
vec2 vec2::operator /(cgm_float r) {
    return {x/r,y/r};
}


vec2& vec2::operator +=(vec2 r) {
    x += r.x;
    y += r.y;
    return *this;
}
vec2& vec2::operator -=(vec2 r) {
    x -= r.x;
    y -= r.y;
    return *this;
}
vec2& vec2::operator *=(cgm_float r) {
    x *= r;
    y *= r;
    return *this;
}
vec2& vec2::operator /=(cgm_float r) {
    x /= r;
    y /= r;
    return *this;
}

bool vec2::operator==(vec2 r) {
    return x == r.x && y == r.y;
}

bool vec2::operator!=(vec2 r) {
    return x != r.x || y != r.y;
}

std::ostream& operator<<(std::ostream &os,const vec2& val) {
    os << '[' << val.x << ','<< val.y << ']';
    return os;
}

cgm_float vec2::lenght() {
    return std::sqrt(x*x + y*y);
}

void vec2::normalize() {
    cgm_float len = lenght();
    x /= len;
    y /= len;
}

cgm_float cgm::dot(vec2 a,vec2 b) {
    return a.x * b.x + a.y*b.y;
}

vec2 cgm::normalize(vec2 a) {
    cgm_float len = a.lenght();
    return {a.x/len,a.y/len};
}

cgm_float* cgm::valueptr(vec2 *a) {
    void* p = a;
    cgm_float* r = (cgm_float*)a;
    return r;
}

vec3::vec3() {
    x = 0;
    y = 0;
    z = 0;
}

vec3::vec3(cgm_float all) {
    x = all;
    y = all;
    z = all;
}

vec3::vec3(cgm_float x,cgm_float y,cgm_float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

vec3::vec3(vec2 a,cgm_float z) {
    this->x = a.x;
    this->y = a.y;
    this->z = z;
}

vec3 vec3::operator +(const vec3 &b) {
    return {x + b.x,y + b.y,z + b.z};
}
vec3 vec3::operator -(const vec3 &b) {
    return {x - b.x, y - b.y, z - b.z};
}
vec3 vec3::operator *(cgm_float r) {
    return {x * r,y * r,z * r};
}
vec3 vec3::operator /(cgm_float r) {
    return {x/r,y/r,z/r};
}

vec3& vec3::operator +=(vec3 r) {
    x += r.x;
    y += r.y;
    z += r.z;
    return *this;
}
vec3& vec3::operator -=(vec3 r) {
    x -= r.x;
    y -= r.y;
    z -= r.z;
    return *this;
}

vec3& vec3::operator *=(cgm_float r) {
    x *= r;
    y *= r;
    z *= r;
    return *this;
}
vec3& vec3::operator /=(cgm_float r) {
    x /= r;
    y /= r;
    z /= r;
    return *this;
}


bool vec3::operator==(vec3 r) {
    return x == r.x && y == r.y && z == r.z;
}

bool vec3::operator!=(vec3 r) {
    return x != r.x || y != r.y || z != r.z;
}

std::ostream& operator<<(std::ostream &os,const vec3& val) {
    os << '[' << val.x << ','<< val.y << ',' << val.z << ']';
    return os;
}

cgm_float vec3::lenght() {
    return std::sqrt(x*x + y*y + z*z);
}

void vec3::normalize() {
    cgm_float len = lenght();
    x /= len;
    y /= len;
    z /= len;
}

cgm_float cgm::dot(vec3 a,vec3 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

vec3 cgm::cross(vec3 a,vec3 b) {
    return {a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x};
}

vec3 cgm::normalize(vec3 a) {
    cgm_float len = a.lenght();
    return {a.x/len,a.y/len,a.z/len};
}

cgm_float* cgm::valueptr(vec3 *a) {
    void* p = a;
    cgm_float* r = (cgm_float*)a;
    return r;
}

vec4::vec4() {
    x = 0;
    y = 0;
    z = 0;
    w = 0;
}

vec4::vec4(cgm_float all) {
    x = all;
    y = all;
    z = all;
    w = all;
}

vec4::vec4(cgm_float x,cgm_float y,cgm_float z,cgm_float w) {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

vec4::vec4(vec2 a,cgm_float z,cgm_float w) {
    this->x = a.x;
    this->y = a.y;
    this->z = z;
    this->w = w;
}

vec4::vec4(vec3 a,cgm_float w) {
    this->x = a.x;
    this->y = a.y;
    this->z = a.z;
    this->w = w;
}

vec4 vec4::operator+(const vec4 &b) {
    return {x + b.x,y + b.y,z + b.z,w + b.w};
}

vec4 vec4::operator-(const vec4 &b) {
    return {x - b.x,y - b.y,z - b.z,w - b.w};
}


vec4& vec4::operator +=(vec4 r) {
    x += r.x;
    y += r.y;
    z += r.z;
    w += r.w;
    return *this;
}

vec4& vec4::operator -=(vec4 r) {
    x -= r.x;
    y -= r.y;
    z -= r.z;
    w -= r.w;
    return *this;
}


vec4 vec4::operator *(cgm_float r) {
    return {x*r,y*r,z*r,w*r};
}
vec4 vec4::operator /(cgm_float r) {
    return {x/r,y/r,z/r,w/r};
}

vec4& vec4::operator *=(cgm_float r) {
    x *= r;
    y *= r;
    z *= r;
    w *= r;
    return *this;
}

vec4& vec4::operator /=(cgm_float r) {
    x /= r;
    y /= r;
    z /= r;
    w /= r;
    return *this;
}


bool vec4::operator ==(vec4 r) {
    return x == r.x && y == r.y && z == r.z && w == r.w;
}
bool vec4::operator !=(vec4 r) {
    return x != r.x || y != r.y || z != r.z || w != r.w;
}

std::ostream& operator<<(std::ostream &os,const vec4& val) {
    os << '[' << val.x << ','<< val.y << ',' << val.z << ',' << val.w << ']';
    return os;
}

cgm_float vec4::lenght() {
    return std::sqrt(x*x + y*y + z*z + w*w);
}

void vec4::normalize() {
    cgm_float len = lenght();
    x /= len;
    y /= len;
    z /= len;
    w /= len;
}

cgm_float cgm::dot(vec4 a,vec4 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;
}

vec4 vec4::operator *(mat4 r) {
    return {
        r.v[0] * x + r.v[1] * y + r.v[2] * z + r.v[3] * w,
        r.v[4] * x + r.v[5] * y + r.v[6] * z + r.v[7] * w,
        r.v[8] * x + r.v[9] * y + r.v[10] * z + r.v[11] * w,
        r.v[12] * x + r.v[13] * y + r.v[14] * z + r.v[15] * w
    };
}

vec4& vec4::operator *=(mat4 r) {
    x =  r.v[0] * x + r.v[1] * y + r.v[2] * z + r.v[3] * w;
    y = r.v[4] * x + r.v[5] * y + r.v[6] * z + r.v[7] * w;
    z =  r.v[8] * x + r.v[9] * y + r.v[10] * z + r.v[11] * w;
    w = r.v[12] * x + r.v[13] * y + r.v[14] * z + r.v[15] * w;
    return *this;
}

vec4 cgm::normalize(vec4 a) {
    cgm_float len = a.lenght();
    return {a.x/len,a.y/len,a.z/len,a.w/len};
}

cgm_float* cgm::valueptr(vec4 *a) {
    void* p = a;
    cgm_float* r = (cgm_float*)a;
    return r;
}

mat4::mat4() {
    for (int i=0; i<16; i++) {
        v[i] = 0;
    }
}

mat4::mat4(cgm_float d) {
    for (int i=0; i<16; i++) {
        v[i] = 0;
    }
    v[0] = d;
    v[5] = d;
    v[10] = d;
    v[15] = d;
}

mat4::mat4(
    cgm_float m0,cgm_float m1,cgm_float m2,cgm_float m3,
    cgm_float m4,cgm_float m5,cgm_float m6,cgm_float m7,
    cgm_float m8,cgm_float m9,cgm_float m10,cgm_float m11,
    cgm_float m12,cgm_float m13,cgm_float m14,cgm_float m15
) {
    v[0] = m0;
    v[1] = m1;
    v[2] = m2;
    v[3] = m3;
    v[4] = m4;
    v[5] = m5;
    v[6] = m6;
    v[7] = m7;
    v[8] = m8;
    v[9] = m9;
    v[10] = m10;
    v[11] = m11;
    v[12] = m12;
    v[13] = m13;
    v[14] = m14;
    v[15] = m15;
}

vec4 mat4::operator *(vec4 r) {
    return {
        v[0] * r.x + v[1] * r.y + v[2] * r.z + v[3] * r.w,
        v[4] * r.x + v[5] * r.y + v[6] * r.z + v[7] * r.w,
        v[8] * r.x + v[9] * r.y + v[10] * r.z + v[11] * r.w,
        v[12] * r.x + v[13] * r.y + v[14] * r.z + v[15] * r.w
    };
}

mat4 mat4::operator *(mat4 r) {
    mat4 rez = mat4();
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            for (int k=0; k<4; k++) {
                rez.v[i*4+j] += v[i*4+k] * r.v[k*4+j];
            }
        }
    }
    return rez;
}

mat4& mat4::operator *=(mat4 r) {
    mat4 rez = mat4();
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            for (int k=0; k<4; k++) {
                rez.v[i*4+j] += v[i*4+k] * r.v[k*4+j];
            }
        }
    }

    for (int i=0; i<16; i++) {
        v[i] = rez.v[i];
    }

    return *this;
}

bool mat4::operator ==(mat4 r) {
    for (int i=0; i<16; i++) {
        if (v[i] != r.v[i]) return false;
    }
    return true;
}

bool mat4::operator !=(mat4 r) {
    for (int i=0; i<16; i++) {
        if (v[i] != r.v[i]) return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream &os,const mat4& val) {
    os<<"[\n";
    for (int i=0; i<4; i++) {
        os<<"[";
        for (int j=0; j<4; j++) {
            os<<val.v[i*4+j];
            if (j != 3) os<<',';
        }
        os<<"]\n";
    }
    os<<"]";
    return os;
}

mat4 cgm::translate(cgm_float x,cgm_float y,cgm_float z) {
    return mat4(
        1,0,0,x,
        0,1,0,y,
        0,0,1,z,
        0,0,0,1
    );
}

mat4 cgm::scale(cgm_float x,cgm_float y,cgm_float z) {
    return mat4(
        x,0,0,0,
        0,y,0,0,
        0,0,z,0,
        0,0,0,1
    );
}

mat4 cgm::ortho(cgm_float left,cgm_float right,cgm_float top,cgm_float bot,cgm_float near,cgm_float far) {
    mat4 rez = mat4();

    cgm_float rl = right - left;
    cgm_float tb = top - bot;
    cgm_float fn = far - near;

    rez.v[0] = 2.0f/rl;
    rez.v[5] = 2.0f/tb;
    rez.v[10] = -2.0f/fn;
    rez.v[3] = -(left + right)/rl;
    rez.v[7] = -(top + bot)/tb;
    rez.v[11] = -(far + near)/fn;
    rez.v[15] = 1.0f;

    return rez;
}

mat4 cgm::perspective(cgm_float fov,cgm_float aspect,cgm_float near,cgm_float far) {
    mat4 rez = mat4();

    cgm_float top = near*((float)std::tan(fov*0.5));
    cgm_float bot = -top;
    cgm_float right = top*aspect;
    cgm_float left = -right;

    cgm_float rl = right - left;
    cgm_float tb = top - bot;
    cgm_float fn = far - near;

    rez.v[0] = (near*2.0f)/rl;
    rez.v[5] = (near*2.0f)/tb;
    rez.v[3] = (right + left)/rl;
    rez.v[6] = (top + bot)/tb;
    rez.v[10] = -(far + near)/fn;
    rez.v[14] = -1.0f;
    rez.v[11] = -(far*near*2.0f)/fn;

    return rez;
}

mat4 cgm::lookat(vec3 eye, vec3 target,vec3 up) {
    vec3 dir = eye - target;
    dir.normalize();
    vec3 right = cross(up,dir);
    right.normalize();
    vec3 upp = cross(dir,right);

    return mat4(
        right.x,right.y,right.z,-dot(right,eye),
        upp.x,upp.y,upp.z,-dot(upp,eye),
        dir.x,dir.y,dir.z,-dot(dir,eye),
        0,0,0,1
    );
}

cgm_float* cgm::valueptr(mat4 *a) {
    return a->v;
}

Rectangle::Rectangle(float x,float y,float w,float h) {
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
}

Rectangle::Rectangle(vec2 p,float w,float h) {
    this->x = p.x;
    this->y = p.y;
    this->w = w;
    this->h = h;
}

Rectangle::Rectangle(vec2 p,vec2 s) {
    this->x = p.x;
    this->y = p.y;
    this->w = s.x;
    this->h = s.y;
}

IRectangle::IRectangle(int32_t x,int32_t y,int32_t w,int32_t h) {
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
}

#endif