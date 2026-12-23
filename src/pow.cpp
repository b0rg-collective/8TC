// Copyright (c) 2009-2010 Satoshi Nakamoto
// Copyright (c) 2009-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <pow.h>

#include <arith_uint256.h>
#include <chain.h>
#include <primitives/block.h>
#include <uint256.h>
#include <util/check.h>

#include <vector>

namespace {
/** 8TC: Zawy LWMA-1 window. Difficulty is adjusted every block once this many exist. */
static const int64_t EIGHTTC_LWMA_WINDOW = 60;
/** Solvetime clamp, in multiples of the target spacing (Zawy's 6*T). */
static const int64_t EIGHTTC_LWMA_SOLVETIME_CLAMP = 6;
/** Hardest the next target may be, relative to the previous block (16x). */
static const int EIGHTTC_LWMA_MAX_HARDER_BITS = 4;
/** Easiest the next target may be, relative to the previous block (8x). */
static const int EIGHTTC_LWMA_MAX_EASIER_BITS = 3;

/**
 * Zawy LWMA-1 (linear weighted moving average), same code as B0RG.
 * https://github.com/zawy12/difficulty-algorithms/issues/3
 * next_target = (average of the last N targets) * (weighted solvetimes) / k,  k = N*(N+1)*T/2
 * Solvetimes clamped to [1, 6T]; result clamped to [prev/16, prev*8] and powLimit.
 * While the tip height is below N the next target is powLimit, so the first
 * LWMA-derived block is height N+1 = 61.
 */
unsigned int LwmaNextWorkRequired(const CBlockIndex* pindexLast, const Consensus::Params& params)
{
    const int64_t T = params.nPowTargetSpacing;
    const int64_t N = EIGHTTC_LWMA_WINDOW;
    const int64_t k = N * (N + 1) * T / 2;
    const unsigned int nProofOfWorkLimit = UintToArith256(params.powLimit).GetCompact();

    if (pindexLast->nHeight < N || pindexLast->pprev == nullptr) {
        return nProofOfWorkLimit;
    }

    std::vector<int64_t> solvetimes(N);
    arith_uint256 sum_target;
    const CBlockIndex* block = pindexLast;
    for (int i = N - 1; i >= 0; --i) {
        if (block == nullptr || block->pprev == nullptr) {
            return nProofOfWorkLimit;
        }
        solvetimes[i] = block->GetBlockTime() - block->pprev->GetBlockTime();
        arith_uint256 target;
        target.SetCompact(block->nBits);
        sum_target += target / N; // divide per term: no overflow even at a 2^255 powLimit
        block = block->pprev;
    }

    int64_t weighted = 0;
    const int64_t max_solvetime = EIGHTTC_LWMA_SOLVETIME_CLAMP * T;
    for (int i = 0; i < N; ++i) {
        int64_t solvetime = solvetimes[i];
        if (solvetime < 1) solvetime = 1;
        if (solvetime > max_solvetime) solvetime = max_solvetime;
        weighted += solvetime * (i + 1);
    }
    if (weighted < 1) weighted = 1;

    arith_uint256 next = sum_target; // average of the last N targets
    const arith_uint256 limit = UintToArith256(params.powLimit);
    if (next.bits() + 20 > 256) {
        next /= k;
        next *= weighted;
    } else {
        next *= weighted;
        next /= k;
    }

    arith_uint256 prev;
    prev.SetCompact(pindexLast->nBits);
    arith_uint256 min_target = prev >> EIGHTTC_LWMA_MAX_HARDER_BITS;
    if (min_target == 0) min_target = 1;
    arith_uint256 max_target = prev;
    if (max_target.bits() + EIGHTTC_LWMA_MAX_EASIER_BITS < 256) max_target <<= EIGHTTC_LWMA_MAX_EASIER_BITS; else max_target = limit;
    if (next < min_target) next = min_target;
    if (next > max_target) next = max_target;

    if (next > limit) next = limit;
    if (next == 0) next = 1;
    return next.GetCompact();
}
} // namespace

unsigned int GetNextWorkRequired(const CBlockIndex* pindexLast, const CBlockHeader *pblock, const Consensus::Params& params)
{
    assert(pindexLast != nullptr);
    const unsigned int nProofOfWorkLimit = UintToArith256(params.powLimit).GetCompact();

    // Testnet only: a block whose timestamp is more than two spacings after
    // its parent may use the minimum difficulty.
    if (params.fPowAllowMinDifficultyBlocks && pblock != nullptr) {
        if (pblock->GetBlockTime() > pindexLast->GetBlockTime() + params.nPowTargetSpacing * 2)
            return nProofOfWorkLimit;
    }

    if (params.fPowNoRetargeting)
        return pindexLast->nBits;

    return LwmaNextWorkRequired(pindexLast, params);
}

unsigned int CalculateNextWorkRequired(const CBlockIndex* pindexLast, int64_t nFirstBlockTime, const Consensus::Params& params)
{
    if (params.fPowNoRetargeting)
        return pindexLast->nBits;

    // Limit adjustment step
    int64_t nActualTimespan = pindexLast->GetBlockTime() - nFirstBlockTime;
    if (nActualTimespan < params.nPowTargetTimespan/4)
        nActualTimespan = params.nPowTargetTimespan/4;
    if (nActualTimespan > params.nPowTargetTimespan*4)
        nActualTimespan = params.nPowTargetTimespan*4;

    // Retarget
    const arith_uint256 bnPowLimit = UintToArith256(params.powLimit);
    arith_uint256 bnNew;

    // Special difficulty rule for Testnet4
    if (params.enforce_BIP94) {
        // Here we use the first block of the difficulty period. This way
        // the real difficulty is always preserved in the first block as
        // it is not allowed to use the min-difficulty exception.
        int nHeightFirst = pindexLast->nHeight - (params.DifficultyAdjustmentInterval()-1);
        const CBlockIndex* pindexFirst = pindexLast->GetAncestor(nHeightFirst);
        bnNew.SetCompact(pindexFirst->nBits);
    } else {
        bnNew.SetCompact(pindexLast->nBits);
    }

    bnNew *= nActualTimespan;
    bnNew /= params.nPowTargetTimespan;

    if (bnNew > bnPowLimit)
        bnNew = bnPowLimit;

    return bnNew.GetCompact();
}

// Check that on difficulty adjustments, the new difficulty does not increase
// or decrease beyond the permitted limits.
bool PermittedDifficultyTransition(const Consensus::Params& params, int64_t height, uint32_t old_nbits, uint32_t new_nbits)
{
    // 8TC: LWMA retargets every block, bounded to [old/16, old*8] (and powLimit).
    if (params.fPowAllowMinDifficultyBlocks || params.fPowNoRetargeting) return true;
    const arith_uint256 pow_limit = UintToArith256(params.powLimit);
    arith_uint256 oldt, newt;
    oldt.SetCompact(old_nbits);
    newt.SetCompact(new_nbits);
    arith_uint256 hi = oldt;
    if (hi.bits() + 4 < 256) hi <<= 4; else hi = pow_limit; // generous slack for compact rounding
    if (hi > pow_limit) hi = pow_limit;
    arith_uint256 lo = oldt >> 5;
    if (newt > hi) return false;
    if (newt < lo) return false;
    return true;
}

// Bypasses the actual proof of work check during fuzz testing with a simplified validation checking whether
// the most significant bit of the last byte of the hash is set.
bool CheckProofOfWork(uint256 hash, unsigned int nBits, const Consensus::Params& params)
{
    if (EnableFuzzDeterminism()) return (hash.data()[31] & 0x80) == 0;
    return CheckProofOfWorkImpl(hash, nBits, params);
}

std::optional<arith_uint256> DeriveTarget(unsigned int nBits, const uint256 pow_limit)
{
    bool fNegative;
    bool fOverflow;
    arith_uint256 bnTarget;

    bnTarget.SetCompact(nBits, &fNegative, &fOverflow);

    // Check range
    if (fNegative || bnTarget == 0 || fOverflow || bnTarget > UintToArith256(pow_limit))
        return {};

    return bnTarget;
}

bool CheckProofOfWorkImpl(uint256 hash, unsigned int nBits, const Consensus::Params& params)
{
    auto bnTarget{DeriveTarget(nBits, params.powLimit)};
    if (!bnTarget) return false;

    // Check proof of work matches claimed amount
    if (UintToArith256(hash) > bnTarget)
        return false;

    return true;
}
