//  MIT License
//
//  Copyright (c) 2023-2026 有个小小杜
//
//  Created by 有个小小杜
//

#ifndef _KTM_VECTOR_EXPONENTIAL_SIMD_INL_
#define _KTM_VECTOR_EXPONENTIAL_SIMD_INL_

#include "vector_exponential_fwd.h"
#include "../../simd/skv.h"

#if KTM_SIMD_ENABLE(KTM_SIMD_NEON)

template <>
struct ktm::detail::vector_exponential_implement::sqrt<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _sqrth64_f32(x.st);
        return ret;
    }
};

template <>
struct ktm::detail::vector_exponential_implement::rsqrt<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _rsqrth64_f32(x.st);
        return ret;
    }
};

template <>
struct ktm::detail::vector_exponential_implement::recip<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _reciph64_f32(x.st);
        return ret;
    }
};

template <>
struct ktm::detail::vector_exponential_implement::fast_sqrt<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _sqrtl64_f32(x.st);
        return ret;
    }
};

template <>
struct ktm::detail::vector_exponential_implement::fast_rsqrt<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _rsqrtl64_f32(x.st);
        return ret;
    }
};

template <>
struct ktm::detail::vector_exponential_implement::fast_recip<2, float>
{
    using V = vec<2, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _recipl64_f32(x.st);
        return ret;
    }
};

#endif // KTM_SIMD_ENABLE(KTM_SIMD_NEON)

#if KTM_SIMD_ENABLE(KTM_SIMD_NEON | KTM_SIMD_SSE | KTM_SIMD_WASM)

template <size_t N>
struct ktm::detail::vector_exponential_implement::sqrt<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _sqrth128_f32(x.st);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::rsqrt<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _rsqrth128_f32(x.st);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::recip<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _reciph128_f32(x.st);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::fast_sqrt<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _sqrtl128_f32(x.st);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::fast_rsqrt<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _rsqrtl128_f32(x.st);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::fast_recip<N, float, std::enable_if_t<N == 3 || N == 4>>
{
    using V = vec<N, float>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        ret.st = _recipl128_f32(x.st);
        return ret;
    }
};

#endif // KTM_SIMD_ENABLE(KTM_SIMD_NEON | KTM_SIMD_SSE | KTM_SIMD_WASM)

#if defined(__AVX2__) && defined(__FMA__)

namespace ktm
{
namespace detail
{
namespace vector_exponential_avx2_f64
{

static KTM_SIMD_FUNC __m256d splat_bits(uint64_t bits) noexcept
{
    return _mm256_castsi256_pd(_mm256_set1_epi64x(static_cast<long long>(bits)));
}

static KTM_SIMD_FUNC __m256d expm1_estrin12(__m256d r) noexcept
{
    const __m256d r2 = _mm256_mul_pd(r, r);
    const __m256d r4 = _mm256_mul_pd(r2, r2);
    const __m256d r8 = _mm256_mul_pd(r4, r4);
    const __m256d p0 = _mm256_fmadd_pd(r, splat_bits(0x3fc5555555555555ULL), splat_bits(0x3fe0000000000000ULL));
    const __m256d p1 = _mm256_fmadd_pd(r, splat_bits(0x3f81111111111111ULL), splat_bits(0x3fa5555555555555ULL));
    const __m256d p2 = _mm256_fmadd_pd(r, splat_bits(0x3f2a01a01a01a01aULL), splat_bits(0x3f56c16c16c16c17ULL));
    const __m256d p3 = _mm256_fmadd_pd(r, splat_bits(0x3ec71de3a556c734ULL), splat_bits(0x3efa01a01a01a01aULL));
    const __m256d p4 = _mm256_fmadd_pd(r, splat_bits(0x3e5ae64567f544e4ULL), splat_bits(0x3e927e4fb7789f5cULL));
    const __m256d p5 = _mm256_fmadd_pd(r, splat_bits(0x3de6124613a86d09ULL), splat_bits(0x3e21eed8eff8d898ULL));
    const __m256d q0 = _mm256_fmadd_pd(r2, p1, p0);
    const __m256d q1 = _mm256_fmadd_pd(r2, p3, p2);
    const __m256d q2 = _mm256_fmadd_pd(r2, p5, p4);
    const __m256d lo = _mm256_fmadd_pd(r4, q1, q0);
    const __m256d p = _mm256_fmadd_pd(r8, q2, lo);
    return _mm256_fmadd_pd(r2, p, r);
}

static KTM_SIMD_FUNC __m256d exp_core_fast(__m256d x) noexcept
{
    const __m256d magic = splat_bits(0x4338000000000000ULL);
    const __m256d qm = _mm256_fmadd_pd(x, splat_bits(0x3ff71547652b82feULL), magic);
    const __m256d qf = _mm256_sub_pd(qm, magic);
    const __m256d r_hi = _mm256_fmadd_pd(qf, splat_bits(0xbfe62e42fefa0000ULL), x);
    const __m256d r = _mm256_fmadd_pd(qf, splat_bits(0xbd7cf79abc9e3b3aULL), r_hi);
    const __m256d ep = _mm256_add_pd(_mm256_set1_pd(1.0), expm1_estrin12(r));
    const __m256i qm_bits = _mm256_castpd_si256(qm);
    const __m256i scale_bits =
        _mm256_add_epi64(_mm256_slli_epi64(qm_bits, 52), _mm256_set1_epi64x(0x3ff0000000000000LL));
    return _mm256_mul_pd(ep, _mm256_castsi256_pd(scale_bits));
}

static KTM_SIMD_FUNC __m256d log_core_fast(__m256d x) noexcept
{
    const __m256i u = _mm256_castpd_si256(x);
    const __m256i u_adj = _mm256_add_epi64(u, _mm256_set1_epi64x(0x00095f619980c433LL));
    const __m256i e_u = _mm256_srli_epi64(u_adj, 52);
    const __m256i e_bits = _mm256_add_epi64(e_u, _mm256_set1_epi64x(0x4337fffffffffc01LL));
    const __m256d e = _mm256_sub_pd(_mm256_castsi256_pd(e_bits), splat_bits(0x4338000000000000ULL));
    const __m256i m_bits = _mm256_add_epi64(_mm256_and_si256(u_adj, _mm256_set1_epi64x(0x000fffffffffffffLL)),
                                            _mm256_set1_epi64x(0x3fe6a09e667f3bcdLL));
    const __m256d m = _mm256_castsi256_pd(m_bits);

    const __m256d one = _mm256_set1_pd(1.0);
    const __m256d two = _mm256_set1_pd(2.0);
    const __m256d f = _mm256_sub_pd(m, one);
    const __m256d d = _mm256_add_pd(two, f);
    const __m256d d_lo = _mm256_sub_pd(f, _mm256_sub_pd(d, two));
    const __m256d inv_d = _mm256_div_pd(one, d);
    const __m256d u_f = _mm256_mul_pd(f, inv_d);
    const __m256d nu = _mm256_xor_pd(u_f, splat_bits(0x8000000000000000ULL));
    const __m256d u_lo = _mm256_mul_pd(_mm256_fmadd_pd(nu, d_lo, _mm256_fmadd_pd(nu, d, f)), inv_d);

    const __m256d u2 = _mm256_mul_pd(u_f, u_f);
    const __m256d u4 = _mm256_mul_pd(u2, u2);
    const __m256d u8 = _mm256_mul_pd(u4, u4);
    const __m256d u16 = _mm256_mul_pd(u8, u8);
    const __m256d p0 = _mm256_fmadd_pd(u2, splat_bits(0x3fd999999999999aULL), splat_bits(0x3fe5555555555555ULL));
    const __m256d p1 = _mm256_fmadd_pd(u2, splat_bits(0x3fcc71c71c71c71cULL), splat_bits(0x3fd2492492492492ULL));
    const __m256d p2 = _mm256_fmadd_pd(u2, splat_bits(0x3fc3b13b13b13b14ULL), splat_bits(0x3fc745d1745d1746ULL));
    const __m256d p3 = _mm256_fmadd_pd(u2, splat_bits(0x3fbe1e1e1e1e1e1eULL), splat_bits(0x3fc1111111111111ULL));
    const __m256d p4 = _mm256_fmadd_pd(u2, splat_bits(0x3fb8618618618618ULL), splat_bits(0x3fbaf286bca1af28ULL));
    const __m256d q0 = _mm256_fmadd_pd(u4, p1, p0);
    const __m256d q1 = _mm256_fmadd_pd(u4, p3, p2);
    const __m256d p = _mm256_fmadd_pd(u16, p4, _mm256_fmadd_pd(u8, q1, q0));

    const __m256d two_u = _mm256_add_pd(u_f, u_f);
    const __m256d poly_lo = _mm256_fmadd_pd(_mm256_mul_pd(u_f, u2), p, _mm256_add_pd(u_lo, u_lo));

    const __m256d e_hi = _mm256_mul_pd(e, splat_bits(0x3fe62e42fefa0000ULL));
    const __m256d s = _mm256_add_pd(e_hi, two_u);
    const __m256d v = _mm256_sub_pd(s, e_hi);
    const __m256d s_err = _mm256_add_pd(_mm256_sub_pd(e_hi, _mm256_sub_pd(s, v)), _mm256_sub_pd(two_u, v));
    return _mm256_add_pd(s, _mm256_fmadd_pd(e, splat_bits(0x3d7cf79abc9e3b3aULL), _mm256_add_pd(poly_lo, s_err)));
}

} // namespace vector_exponential_avx2_f64
} // namespace detail
} // namespace ktm

template <size_t N>
struct ktm::detail::vector_exponential_implement::sqrt<N, double, std::enable_if_t<(N >= 4)>>
{
    using V = vec<N, double>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        size_t i = 0;
        for (; i + 4 <= N; i += 4)
            _mm256_storeu_pd(&ret[i], _mm256_sqrt_pd(_mm256_loadu_pd(&x[i])));
        for (; i < N; ++i)
            ret[i] = std::sqrt(x[i]);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::exp<N, double, std::enable_if_t<(N >= 4)>>
{
    using V = vec<N, double>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        const __m256i abs_mask = _mm256_set1_epi64x(0x7fffffffffffffffLL);
        const __m256i fast_lim = _mm256_set1_epi64x(0x4085e00000000000LL);
        size_t i = 0;
        for (; i + 4 <= N; i += 4)
        {
            const __m256d vx = _mm256_loadu_pd(&x[i]);
            const __m256i abs_x = _mm256_and_si256(_mm256_castpd_si256(vx), abs_mask);
            const __m256i over = _mm256_cmpgt_epi64(abs_x, fast_lim);
            if (_mm256_testz_si256(over, over))
            {
                _mm256_storeu_pd(&ret[i], vector_exponential_avx2_f64::exp_core_fast(vx));
            }
            else
            {
                for (size_t j = 0; j < 4; ++j)
                    ret[i + j] = std::exp(x[i + j]);
            }
        }
        for (; i < N; ++i)
            ret[i] = std::exp(x[i]);
        return ret;
    }
};

template <size_t N>
struct ktm::detail::vector_exponential_implement::log<N, double, std::enable_if_t<(N >= 4)>>
{
    using V = vec<N, double>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        const __m256i vshift = _mm256_set1_epi64x(0x7ff0000000000000LL);
        const __m256i vlim = _mm256_set1_epi64x(-0x0020000000000000LL);
        size_t i = 0;
        for (; i + 4 <= N; i += 4)
        {
            const __m256d vx = _mm256_loadu_pd(&x[i]);
            const __m256i shifted = _mm256_add_epi64(_mm256_castpd_si256(vx), vshift);
            const __m256i ok = _mm256_cmpgt_epi64(vlim, shifted);
            if (_mm256_movemask_pd(_mm256_castsi256_pd(ok)) == 0xf)
            {
                _mm256_storeu_pd(&ret[i], vector_exponential_avx2_f64::log_core_fast(vx));
            }
            else
            {
                for (size_t j = 0; j < 4; ++j)
                    ret[i + j] = std::log(x[i + j]);
            }
        }
        for (; i < N; ++i)
            ret[i] = std::log(x[i]);
        return ret;
    }
};

#endif // defined(__AVX2__) && defined(__FMA__)

#endif