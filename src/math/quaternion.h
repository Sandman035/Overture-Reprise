#ifndef OVERTURE_QUATERNION
#define OVERTURE_QUATERNION

#include "math/types.h"
#include "math/vector.h"

#include <math.h>

static inline quat_t quat_from_axis_angle(vec3_t v, float angle) {
    vec3_t norm = vec3_normalize(v);
    float s = sinf(angle * 0.5);

    return (quat_t) {
        norm.x * s,
        norm.y * s,
        norm.z * s,
        cosf(angle * 0.5)
    };
}

static inline quat_t quat_mul(quat_t a, quat_t b) {
    return (quat_t) {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
    };
}

static inline quat_t quat_inverse(quat_t q) {
    return (quat_t){ -q.x, -q.y, -q.z, q.w };
}

static inline uint32_t quat_comp(quat_t a, quat_t b) {
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}

#endif
