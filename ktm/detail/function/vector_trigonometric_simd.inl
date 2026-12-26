//  MIT License
//
//  Copyright (c) 2023-2026 有个小小杜
//
//  Created by 有个小小杜
//

#ifndef _KTM_VECTOR_TRIGONOMETRIC_SIMD_INL_
#define _KTM_VECTOR_TRIGONOMETRIC_SIMD_INL_

#include "vector_trigonometric_fwd.h"
#include "../../simd/skv.h"

#if defined(__AVX2__) && defined(__FMA__)

namespace ktm
{
namespace detail
{
namespace vector_trigonometric_avx2_f64
{

static KTM_SIMD_FUNC __m256d splat_bits(uint64_t bits) noexcept
{
    return _mm256_castsi256_pd(_mm256_set1_epi64x(static_cast<long long>(bits)));
}

static KTM_SIMD_FUNC __m256d tanh_core(__m256d x) noexcept
{
    const __m256i xb = _mm256_castpd_si256(x);
    const __m256i abs_mask = _mm256_set1_epi64x(0x7fffffffffffffffLL);
    const __m256i sign_bits = _mm256_andnot_si256(abs_mask, xb);
    const __m256d ax = _mm256_castsi256_pd(_mm256_and_si256(xb, abs_mask));

    // Odd degree-25 Estrin FMA polynomial for |x| < 0.5625
    const __m256d a2 = _mm256_mul_pd(ax, ax);
    const __m256d a4 = _mm256_mul_pd(a2, a2);
    const __m256d a8 = _mm256_mul_pd(a4, a4);
    const __m256d a16 = _mm256_mul_pd(a8, a8);
    const __m256d sp0 = _mm256_fmadd_pd(a2, splat_bits(0x3fc1111111111105ULL), splat_bits(0xbfd5555555555555ULL));
    const __m256d sp1 = _mm256_fmadd_pd(a2, splat_bits(0x3f9664f4881ec346ULL), splat_bits(0xbfaba1ba1ba19d5dULL));
    const __m256d sp2 = _mm256_fmadd_pd(a2, splat_bits(0x3f6d6d3c26abcbe7ULL), splat_bits(0xbf8226e352b6a427ULL));
    const __m256d sp3 = _mm256_fmadd_pd(a2, splat_bits(0x3f4354431e18ea6cULL), splat_bits(0xbf57da216499f72dULL));
    const __m256d sp4 = _mm256_fmadd_pd(a2, splat_bits(0x3f18b6e011d560bfULL), splat_bits(0xbf2f3e303d937561ULL));
    const __m256d sp5 = _mm256_fmadd_pd(a2, splat_bits(0x3ee002b1e55e95d8ULL), splat_bits(0xbf01798f633d339fULL));
    const __m256d sq0 = _mm256_fmadd_pd(a4, sp1, sp0);
    const __m256d sq1 = _mm256_fmadd_pd(a4, sp3, sp2);
    const __m256d sq2 = _mm256_fmadd_pd(a4, sp5, sp4);
    const __m256d slo = _mm256_fmadd_pd(a8, sq1, sq0);
    const __m256d sp = _mm256_fmadd_pd(a16, sq2, slo);
    const __m256d small = _mm256_fmadd_pd(_mm256_mul_pd(ax, a2), sp, ax);

    // Saturated exponential rational form for |x| >= 0.5625
    const __m256d sat = _mm256_set1_pd(20.0);
    const __m256d a = _mm256_min_pd(ax, sat);
    const __m256d x2 = _mm256_add_pd(a, a);
    const __m256d magic = splat_bits(0x4338000000000000ULL);
    const __m256d qm = _mm256_fmadd_pd(x2, splat_bits(0x3ff71547652b82feULL), magic);
    const __m256d qf = _mm256_sub_pd(qm, magic);
    const __m256d r_hi = _mm256_fmadd_pd(qf, splat_bits(0xbfe62e42fefa0000ULL), x2);
    const __m256d r = _mm256_fmadd_pd(qf, splat_bits(0xbd7cf79abc9e3b3aULL), r_hi);

    const __m256d r2 = _mm256_mul_pd(r, r);
    const __m256d r4 = _mm256_mul_pd(r2, r2);
    const __m256d r8 = _mm256_mul_pd(r4, r4);
    const __m256d ep0 = _mm256_fmadd_pd(r, splat_bits(0x3fc5555555555555ULL), splat_bits(0x3fe0000000000000ULL));
    const __m256d ep1 = _mm256_fmadd_pd(r, splat_bits(0x3f81111111111111ULL), splat_bits(0x3fa5555555555555ULL));
    const __m256d ep2 = _mm256_fmadd_pd(r, splat_bits(0x3f2a01a01a01a01aULL), splat_bits(0x3f56c16c16c16c17ULL));
    const __m256d ep3 = _mm256_fmadd_pd(r, splat_bits(0x3ec71de3a556c734ULL), splat_bits(0x3efa01a01a01a01aULL));
    const __m256d ep4 = _mm256_fmadd_pd(r, splat_bits(0x3e5ae64567f544e4ULL), splat_bits(0x3e927e4fb7789f5cULL));
    const __m256d ep5 = _mm256_fmadd_pd(r, splat_bits(0x3de6124613a86d09ULL), splat_bits(0x3e21eed8eff8d898ULL));
    const __m256d eq0 = _mm256_fmadd_pd(r2, ep1, ep0);
    const __m256d eq1 = _mm256_fmadd_pd(r2, ep3, ep2);
    const __m256d eq2 = _mm256_fmadd_pd(r2, ep5, ep4);
    const __m256d elo = _mm256_fmadd_pd(r4, eq1, eq0);
    const __m256d ep = _mm256_fmadd_pd(r8, eq2, elo);
    const __m256d y = _mm256_fmadd_pd(r2, ep, r);

    const __m256i qm_bits = _mm256_castpd_si256(qm);
    const __m256d scale =
        _mm256_castsi256_pd(_mm256_add_epi64(_mm256_slli_epi64(qm_bits, 52), _mm256_set1_epi64x(0x3ff0000000000000LL)));
    const __m256d one = _mm256_set1_pd(1.0);
    const __m256d denom = _mm256_fmadd_pd(y, scale, _mm256_add_pd(scale, one));
    const __m256d big = _mm256_sub_pd(one, _mm256_div_pd(_mm256_set1_pd(2.0), denom));

    const __m256d use_small = _mm256_cmp_pd(ax, _mm256_set1_pd(0.5625), _CMP_LT_OQ);
    const __m256d mag = _mm256_blendv_pd(big, small, use_small);
    const __m256d signed_mag = _mm256_xor_pd(_mm256_castsi256_pd(sign_bits), mag);
    const __m256d is_nan = _mm256_cmp_pd(x, x, _CMP_UNORD_Q);
    return _mm256_blendv_pd(signed_mag, x, is_nan);
}

} // namespace vector_trigonometric_avx2_f64
} // namespace detail
} // namespace ktm

template <size_t N>
struct ktm::detail::vector_trigonometric_implement::tanh<N, double, std::enable_if_t<(N >= 4)>>
{
    using V = vec<N, double>;

    static KTM_CORE_FUNC V call(const V& x) noexcept
    {
        V ret;
        size_t i = 0;
        for (; i + 4 <= N; i += 4)
            _mm256_storeu_pd(&ret[i], vector_trigonometric_avx2_f64::tanh_core(_mm256_loadu_pd(&x[i])));
        for (; i < N; ++i)
            ret[i] = std::tanh(x[i]);
        return ret;
    }
};

#endif // defined(__AVX2__) && defined(__FMA__)

#endif
