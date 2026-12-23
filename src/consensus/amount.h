// Copyright (c) 2009-2010 Satoshi Nakamoto
// Copyright (c) 2009-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef BITCOIN_CONSENSUS_AMOUNT_H
#define BITCOIN_CONSENSUS_AMOUNT_H

#include <cstdint>

/** Amount in satoshis (Can be negative) */
typedef int64_t CAmount;

/** The amount of satoshis in one BTC. */
inline constexpr CAmount COIN{100'000'000};

/** No amount larger than this (in satoshi) is valid.
 *
 * Note that this constant is *not* the total money supply, which in Bitcoin
 * currently happens to be less than 21,000,000 BTC for various reasons, but
 * rather a sanity check. As this sanity check is used by consensus-critical
 * validation code, the exact value of the MAX_MONEY constant is consensus
 * critical; in unusual circumstances like a(nother) overflow bug that allowed
 * for the creation of coins out of thin air modification could lead to a fork.
 * */
/** 8TC: base subsidy (era 0) per block. */
inline constexpr CAmount EIGHTTC_BASE_SUBSIDY{1750 * COIN};
/** 8TC: extra paid once, by block 1, so the integer right-shift series totals exactly 7,000,000,009 8TC. */
inline constexpr CAmount EIGHTTC_BLOCK1_REMAINDER{928'000'000}; // 9.28 8TC
/** 8TC: maximum spendable supply. */
inline constexpr CAmount EIGHTTC_MAX_SUPPLY{7'000'000'009LL * COIN};
inline constexpr CAmount MAX_MONEY{EIGHTTC_MAX_SUPPLY};
inline bool MoneyRange(const CAmount& nValue) { return (nValue >= 0 && nValue <= MAX_MONEY); }

#endif // BITCOIN_CONSENSUS_AMOUNT_H
