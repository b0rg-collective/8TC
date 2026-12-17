# 8TC - Hive Mind Coin

<p align="center">
  <img src="8tc-logo.jpg" alt="8TC logo" width="140">
</p>

**White paper.** 8TC - Hive Mind Coin mainnet is live. This paper describes the rules the live software enforces, the facts anyone can check on the chain, and a short list of ideas that are planned only and are not built. It is not an offer to sell a token, and it promises no listing, liquidity, or return.

Date: December 3, 2026 (America/Chicago)

Updated: December 9, 2026 (America/Chicago). Rewritten to match the live mainnet software. Corrections in this version: the node is built from Bitcoin Core 29.1 with Namecoin's AuxPoW code (not Litecoin Core); merge mining works with any SHA-256 coin, and 8TC can also be mined on its own (earlier text said Bitcoin Cash only); MWEB and the Litecoin- and Dogecoin-style items are removed; Taproot is off, so Ordinals-style inscriptions and BRC-20-style tokens are not available yet; the ports, seeds, genesis details and launch notes are now published.

Website: [https://b0rgcoin.com](https://b0rgcoin.com) · Pool: [https://shed-p00l.com](https://shed-p00l.com)

8TC is a coin in the B0RG family, published under the B0RG Collective. The node is built from Bitcoin Core 29.1 with the Namecoin AuxPoW (merge-mining) code, in the form of the Namecoin Core developer's Bitcoin Core 29.x port (`auxpow-29.x` branch), without Namecoin's name features. Copyright notices for Bitcoin Core and Namecoin are kept with the node.

As of December 9, 2026 this repository holds this paper and the README. The node source patch is not published here yet, so the genesis hash and the live chain are the facts that anyone can check today.

## Abstract

8TC - Hive Mind Coin (ticker **8TC**) is a single-chain proof-of-work network. The work function is SHA-256 (SHA256d), the same proof of work Bitcoin and Bitcoin Cash use, so SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine it. 8TC uses AuxPoW (auxiliary proof of work, as Namecoin does) from block 0. A miner of any SHA-256 coin, such as Bitcoin (BTC) or Bitcoin Cash (BCH), can merge mine 8TC: the same work counts for both chains. 8TC can also be mined on its own, with no parent chain. The rules do not name a parent coin and do not require merge mining. ShedMiners' own pools use Bitcoin Cash as the parent.

Blocks are targeted at 30 seconds. Spendable supply is exactly **7,000,000,009** 8TC. Genesis pays nothing and is not spendable. There is no premine and no developer fee in the consensus rules. The subsidy starts at 1,750 8TC per block and halves, by an integer right shift, every 2,000,000 blocks (about 1.9 years at the target spacing). Block 1 pays 1,759.28 8TC so the series lands on that supply exactly. Coinbase outputs mature after 100 blocks. Difficulty is Zawy LWMA-1 over a 60-block window, first applied at height 61.

OP_CAT is enabled from block 0. Taproot is off for now, so Ordinals-style inscriptions and BRC-20-style tokens, which depend on Taproot, are not available yet. See section 7.

Transfers are transparent. Native SegWit addresses use bech32 with the human-readable part `8tc`, so they look like `8tc1q…`. Bech32 is written in lowercase and does not care about upper or lower case. Legacy base58 addresses use version byte `0x12` (decimal 18), which makes them start with `8`. The wallet should never reuse addresses by default.

Everything else in this paper that is not in the rules above is a plan, not software: quantum-safe addresses, Lightning, a batch-signature system, a legacy-address sunset height, a CD-style time-lock reward and atomic swaps. None of them is built, and none has a date. See sections 9 and 14.

## 1. Motivation

SHA-256 is the proof of work used by Bitcoin and Bitcoin Cash, and there is a very large amount of SHA-256 mining power in the world, including mining power that can be rented. That is useful, because Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine 8TC, but it is also a risk: a small SHA-256 coin can be easier for one large renter to overwhelm or attack. AuxPoW lets miners of any SHA-256 coin add their work to 8TC at no extra hardware cost. That can add the parent chain's security to 8TC, but only as far as parent-chain miners actually choose to merge mine it. The rules do not force it (see section 3.1).

8TC keeps 30-second blocks and a node built on Bitcoin Core, which node operators, pools, and wallet software already know how to run.

The design rule is launch light, upgrade later. Day one ships fast and stays cheap to run on a small computer. Features that are not ready are not built into the launch rules. If one is built later, it would arrive as a software release that miners signal for (BIP9-style version bits), not as a surprise chain split.

Quantum computers are part of that future, but they are not a reason to make every transaction heavy on day one. A strong enough quantum computer would threaten wallet signatures, which is how coins are unlocked, not SHA-256 mining in any serious way. 8TC therefore uses today's Bitcoin-style ECDSA signatures, and a later, optional quantum-safe address type is a planned idea only (section 10).

This is a compatibility and upgradeability choice. It is not a claim that any exchange has listed 8TC, and this paper does not ask for a listing.

## 2. Units and supply

| | |
|---|---|
| Name and ticker | 8TC |
| Mining | SHA-256, AuxPoW from block 0: merge mined with any SHA-256 coin, or mined on its own |
| Family | B0RG Collective |
| Base unit | 1 atomic unit = 10⁻⁸ 8TC |
| `COIN` | 100,000,000 atomic units |
| Maximum spendable supply | 7,000,000,009.00000000 8TC |
| Premine | 0 |
| Protocol developer fee | 0 |
| Genesis subsidy | 0 |

`MAX_MONEY` equals that maximum supply. An amount outside `0 .. MAX_MONEY` is not valid money.

The subsidy function is an integer-halving schedule, the same schedule the B0RG chain uses:

- Height 0 returns 0.
- For height `h >= 1`, the era is `(h - 1) / 2,000,000`.
- The subsidy is `1,750 * COIN` shifted right by that many bits.
- If the shift count is 64 or more, or the shifted value is 0, the subsidy is 0.
- Height 1 adds `928,000,000` atomic units (9.28 8TC) on top of the base subsidy, so block 1 pays **1,759.28** 8TC.

Heights 1 through 2,000,000 are era 0 (1,750 8TC, except block 1). Height 2,000,001 is the first block of era 1, at half the base subsidy in integer units. The unadjusted series of `2,000,000` blocks of each term `(1,750 * COIN >> k)` sums to 6,999,999,999.72 8TC. The 9.28 8TC remainder on block 1 closes the gap to 7,000,000,009.

Under that arithmetic, paying blocks run from height 1 through 76,000,000. Height 76,000,000, era 37, pays 1 atomic unit. Height 0 pays 0. Summing every paying block with integer arithmetic gives exactly 7,000,000,009.00000000 8TC (checked on December 9, 2026).

A pool may still charge its own fee. That is pool policy, not a consensus rule. The fees and payout rules of the ShedMiners pools are described on their pool page.

## 3. Proof of work

**Proof of work.** The proof of work is SHA256d (SHA-256 applied twice) of the serialized 80-byte Bitcoin-style header, the same function Bitcoin and Bitcoin Cash use, so existing SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine 8TC. The block is identified by that same hash. The digest is read as a little-endian integer and must be less than or equal to the target expanded from `nBits`. The target must be in range and must not be easier than `powLimit`, which on mainnet is `00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff` (genesis `nBits` is `0x1d00ffff`).

The header layout is the usual Bitcoin header: version, previous block hash, merkle root, timestamp, compact target, and 32-bit nonce. 8TC does not use B0RG's 88-byte Kadena-style header or BLAKE2s.

### 3.1 AuxPoW: merge mining with any SHA-256 coin

8TC uses the Namecoin AuxPoW rules from block 0. With merge mining (AuxPoW, short for auxiliary proof of work), a miner builds a block of a parent SHA-256 coin that also carries a small proof of the 8TC block in its coinbase. When that parent block's hash meets 8TC's difficulty, the 8TC block is accepted too. The miner does not split its power between the coins, and the parent coin is not changed.

What the consensus rules enforce, and what they do not:

- **Chain ID.** Every block carries the 8TC chain ID `0x0838` (2104) in its version field. A parent block that carries the same chain ID is rejected.
- **AuxPoW block.** If a block has the AuxPoW flag, it must include the AuxPoW proof: the parent block header, the parent coinbase, and the merkle branches that tie the 8TC block hash into that coinbase. The parent block hash must meet 8TC's target.
- **Standalone block.** A block without the AuxPoW flag and without a proof is valid if its own SHA256d hash meets the target. So 8TC can be mined on its own.
- **Any SHA-256 parent.** The rules check the proof, not the identity of the parent coin. Bitcoin, Bitcoin Cash, or any other SHA-256 coin (or a header that simply follows the format) can be the parent. The rules do not name Bitcoin Cash and do not require merge mining.

That means merge mining is an option miners can use, not a protection the rules guarantee. A parent chain's security carries over to 8TC only as far as that chain's miners actually merge mine 8TC. A miner with rented SHA-256 power can still mine 8TC directly.

ShedMiners' own pools at [shed-p00l.com](https://shed-p00l.com) build their 8TC blocks with Bitcoin Cash as the parent: PROP on port 3380 and SOLO on port 4380. Miners outside those pools are free to use any other SHA-256 parent chain, or no parent.

**Observed on mainnet** (a dated snapshot, taken at block 921 on December 9, 2026, 10:36 AM CST): all 921 blocks after genesis carried AuxPoW, and none was mined standalone. 721 used a Bitcoin Cash parent block and 200 used a Bitcoin parent block. The 200 Bitcoin-parent blocks came from two other mining addresses. These numbers will change as the chain grows.

### 3.2 Genesis

Genesis pays 0. The genesis transaction is not connected into the UTXO set, and its only output is an unspendable `OP_RETURN` with the bytes `8TC`.

| | |
|---|---|
| Genesis hash | `0000000076d2a94eabc67add591ad1f293c69584d4baa7ee07b01140aa90fcf0` |
| Merkle root | `d7f54ade97a17832b8730138801471f0257ad8917daca95a257f14365548a5c8` |
| Timestamp | 1796793403 (December 8, 2026, 11:16:43 PM CST) |
| Nonce | 436169511 |
| `nBits` | `0x1d00ffff` |
| Message | `8TC launch BCH 980961 000000000000000001527254cb32a607771583adbd7f7ca5f46d83d541d5527c` |

The message names Bitcoin Cash block 980961 and its hash. That Bitcoin Cash block was found on December 9, 2026 at 05:07:27 UTC (December 8, 11:07:27 PM CST), about nine minutes before the 8TC genesis timestamp. So the 8TC genesis block could not have been created before that Bitcoin Cash block existed. The message ties the launch time to Bitcoin Cash only as a timestamp; it does not make Bitcoin Cash the parent chain.

## 4. Difficulty

Difficulty retargets every block with Zawy LWMA-1, not Bitcoin's 2016-block retarget.

Constants: window `N = 60`, spacing `T = 30` seconds, `k = N * (N + 1) * T / 2`. While the tip height is below 60, the next target is `powLimit`. The first block whose difficulty is the LWMA result is **height 61**.

For a tip at height 60 or more, the algorithm:

1. Takes the last 60 blocks. Solvetime is the difference of `nTime` values.
2. Clamps each solvetime to the closed range `[1, 6*T]` seconds, which is `[1, 180]`.
3. Weights the oldest clamped solvetime by 1 and the newest by 60.
4. Sets the next target to `(average of those 60 targets) * (weighted solvetimes) / k`.
5. Clamps that target to `[previous >> 4, previous << 3]`: at most 16 times harder, at most 8 times easier than the previous block, and never easier than `powLimit`. A zero target is rejected.

LWMA limits how far one block can move the target. It does not stop a large miner from producing many blocks in a row, and it does not stop a reorg.

## 5. Other consensus parameters

| Rule | Mainnet value |
|---|---|
| Target spacing | 30 seconds |
| Proof of work | SHA-256 (SHA256d), AuxPoW from block 0: merge mined with any SHA-256 coin, or mined on its own |
| AuxPoW chain ID | `0x0838` (2104), strict: every block must carry it |
| LWMA window | 60 blocks, from height 61 |
| Halving interval | 2,000,000 blocks (about 1.9 years) |
| Base subsidy | 1,750 8TC |
| Block 1 subsidy | 1,759.28 8TC |
| Maximum spendable supply | 7,000,000,009 8TC |
| Premine | 0 |
| Protocol developer fee | 0 |
| Coinbase maturity | 100 blocks (50 minutes at the target spacing) |
| SegWit | active from genesis; BIP34, BIP65, BIP66 and CSV active from height 1 |
| Native SegWit | bech32 human-readable part `8tc` (addresses look like `8tc1q…`) |
| Legacy P2PKH | base58 version byte `0x12`, addresses start with `8` |
| OP_CAT | enabled from block 0 (see section 7) |
| Taproot | off (never activates in the current rules) |
| Checkpoints | none beyond the genesis block |

Coinbase maturity is the consensus constant 100. At a 30-second target that is 50 minutes. A coinbase output cannot be spent before then. It is the same 100-block rule Bitcoin uses.

## 6. Addresses and wallets

Mainnet:

| Use | Encoding |
|---|---|
| Legacy P2PKH | base58, version byte `0x12` (decimal 18), addresses start with `8` |
| Script hash (P2SH) | base58, version byte `0x1c` (decimal 28), addresses start with `C` |
| Native SegWit | bech32 human-readable part `8tc`, addresses look like `8tc1q…` |
| Private key (WIF) | version byte `0x92` (decimal 146) |
| Extended keys | standard Bitcoin `xpub` / `xprv` version bytes |

With `0x12`, every possible 25-byte base58check address starts with `8`, and with `0x1c` every one starts with `C`. Testnet and regtest use their own prefixes (for example regtest bech32 starts with `r8tc1q`).

The wallet should never reuse addresses by default. A public key only becomes visible when coins are spent from that address. Using a fresh address every time keeps most coins hidden, including from a future quantum attacker. That costs nothing.

The Windows wallet (8TC-Qt) v1.0.0 is on the GitHub release page. It is not code-signed. The release lists its SHA-256 in `SHA256SUMS.txt`.

## 7. Scripts: OP_CAT is on, Taproot is off

- **OP_CAT.** The OP_CAT script operation (opcode `0x7e`) is enabled from block 0. It joins two pieces of data together, which lets people write smarter contracts and covenants (rules about how coins may be spent later). If the joined result is longer than 520 bytes, the script fails, as with any stack element. The behavior was tested on a regtest node running the mainnet binary: a script that joins two pieces and compares the result was accepted and mined, and a wrong concatenation was rejected.
- **Taproot is off for now.** The Taproot deployment slot (version bit 2) is set so that it never activates in the current rules. The node does not relay Taproot (witness version 1) outputs under its default policy, and the wallet does not create bech32m addresses.
- **Inscriptions and tokens are not available yet.** Ordinals-style inscriptions and BRC-20-style tokens depend on Taproot, so they are not available on 8TC yet. If Taproot is switched on in a later software release, that could change. There is no date for it.

Other covenant designs that build on OP_CAT are still research.

## 8. Network and launch facts

| | |
|---|---|
| Mainnet launch | December 8, 2026, 11:16 PM CST (genesis timestamp) |
| P2P port | 18880 |
| RPC port | 18881 (local use; not for the public internet) |
| P2P message start | `e8 74 63 d9` |
| Node version string | `/Satoshi:29.1.0/` (Bitcoin Core 29.1 base) |
| DNS seeds | none |

The node has five built-in seed nodes, the five shed-p00l relays:

| Location | Seed (P2P port 18880) |
|---|---|
| New York | `174.138.71.205` |
| Houston | `108.165.15.103` |
| San Francisco | `178.128.6.117` |
| Amsterdam | `159.223.214.155` |
| Helsinki | `5.222.39.105` |

All five relays are run by the same operator (ShedMiners). That is a centralization risk for finding peers. Anyone can run a node and add peers by hand (`addnode`).

**Launch disclosure.** The first mainnet blocks, heights 1 through 19, were mined by a project address, `8c81Eovnu5bH3BhPdpnc8RbwqNTebK8SpR`, during launch testing. Block 1 was found about 46 minutes after the genesis timestamp. Including those, that same project address has mined 33 blocks in total, up to block 883, as of block 921, for a total of 57,759.28 8TC (block 1 at 1,759.28 8TC and 32 blocks at 1,750 8TC). Every one of those coins was mined under the same rules as everyone else's. There is no premine and no developer fee in the consensus rules: genesis pays 0, and each block pays one output to whichever miner found it.

## 9. Planned add-ons (none are built)

The consensus rules above are the whole launch. The ideas below are plans only. None of them is built or scheduled, and none of them has a reserved or active switch in the node, except that the Taproot slot exists and is set to never activate.

| Idea | What it would do | Status |
|---|---|---|
| Taproot | Neater, more private spend conditions. It is also what inscriptions and BRC-20-style tokens need. | Slot exists, set to never activate. Would need a later software release and miner signaling. |
| Quantum-safe addresses | A new address type that still works if quantum computers break today's signatures. | Planned only. Real cryptography work and an audit are needed. Possible options are NIST ML-DSA or FN-DSA (Falcon). |
| Lightning Network | Instant, low-fee payments on a side layer. | Planned only. Not built or tested on 8TC. |
| Batch signatures | A way to check many signatures together, to keep later quantum-safe use lighter. | Planned only. To be designed only from public research and public standards. It will not use Soqucoin's patented PAT. |
| Legacy-address sunset | A block after which old-style addresses can no longer receive coins. | Planned only. No height is set. It would need a clear warning well before it kicks in. |
| CD-style time-lock reward | A reward for locking 8TC for a set time. | Planned only. See section 14. |
| Atomic swaps | Trade 8TC for other coins without a middleman. | Planned only. See section 14. |

Activating any consensus change later would take a software release that miners signal for (BIP9-style version bits). This paper sets no calendar dates for any of these ideas.

Fees should scale with size, so if larger quantum-safe signatures are ever switched on, they pay their way and do not crowd out ordinary transactions.

## 10. Quantum-safe path (planned only)

Mining stays as it is. There are two different quantum tricks, and they are not equal.

- Shor's method is the real risk. A strong enough quantum computer could work out a wallet's secret from its public key. That is how coins get spent. Today's ECDSA signatures, the same family Bitcoin uses, are in this boat.
- Grover's method only makes guessing a bit faster, including the guessing miners already do. It does not give a big edge on SHA-256 mining. 8TC can keep SHA-256, and current SHA-256 miners, such as Bitaxes and Bitcoin or Bitcoin Cash ASICs, can mine it.

A later soft-fork upgrade could add a quantum-safe address type beside normal addresses. People would move coins when they are ready. Making that type optional, and charging fees by size, is how the chain would stay light enough for a cheap PC or a small cloud computer. Nothing of this is built.

Adding quantum-safe addresses is real cryptography work, and it needs a careful review before people trust it with coins. Open-source libraries such as liboqs, from the Open Quantum Safe project, are a sensible starting point for the code. They are not a finished coin.

Signature and public-key sizes, in bytes:

| Scheme | Signature | Public key | Status |
|---|---|---|---|
| Today's Bitcoin-style (ECDSA) | 70 to 72 | 33 | In use now |
| FN-DSA-512 (Falcon) | 666 | 897 | FIPS 206 not published yet |
| FN-DSA-1024 (Falcon) | 1,280 | 1,793 | FIPS 206 not published yet |
| ML-DSA-44 (Dilithium) | 2,420 | 1,312 | FIPS 204, published 2024 |
| ML-DSA-65 (Dilithium) | 3,309 | 1,952 | FIPS 204, published 2024 |
| SLH-DSA-128s (SPHINCS+) | 7,856 | 32 | FIPS 205, published 2024 |

ML-DSA and SLH-DSA figures are from NIST FIPS 204 and FIPS 205, published August 13, 2024. FN-DSA figures are the Falcon parameter-set sizes cited in the IETF FN-DSA draft; FIPS 206 is not published yet. The first row is the usual encoded size for today's Bitcoin signatures, not a NIST figure. Figures were checked for the design plan on December 3, 2026.

FN-DSA is the most compact of the three, but it is harder to implement safely, and the standard is not final. ML-DSA and SLH-DSA are published U.S. standards and can be used if that upgrade is ever built.

## 11. Roadmap

**Phase 1: Launch (done).** Mainnet started December 8, 2026. It shipped the node (Bitcoin Core 29.1 with Namecoin AuxPoW), a Windows wallet, five built-in seed relays, and the ShedMiners merged-mining pools (SOLO on port 4380 and PROP on port 3380, with Bitcoin Cash as the parent). SHA-256 miners, and pools of any SHA-256 coin that merge mine, can point at 8TC.

**Phase 2: Possible upgrades (planned only).** If and when they are built and reviewed, a later release could switch on Taproot and add features such as a quantum-safe address type or batch signatures. This paper does not set calendar dates for any of them.

**Phase 3: Legacy sunset (planned only).** At a block height that is not set yet, old-style addresses could stop receiving coins. That height should be set only when quantum risk is close enough, and with plenty of warning.

## 12. Related work

Soqucoin (SOQ) has had a mainnet since October 13, 2026. It uses ML-DSA-44 on every transaction from the first block (2,420-byte signature, 1,312-byte public key), 60-second blocks, DigiShield every block, and AuxPoW with Litecoin and Dogecoin from block 0. It is a Dogecoin Core fork. Its authors have published a Halborn audit with 30 findings remediated, 21 provisional patent applications, and a PAT batch-attestation design. Its SoquObscura confidential transactions were not active at the time of that description.

8TC will not beat Soqucoin at being quantum-first. Soqucoin already runs that way on mainnet. 8TC is a lighter, simpler launch on a Bitcoin Core base, with SHA-256 merge mining that accepts any SHA-256 parent, and the B0RG ecosystem: the shed-p00l.com pool, explorer, and Discord.

Fractal Bitcoin is another Bitcoin Core based, SHA-256 chain with 30-second blocks, OP_CAT enabled, and Namecoin-style merge mining with Bitcoin. The differences are that Fractal's documentation describes a "cadence" mix of merged, permissionless and index mining with separate difficulty targets, and a pre-allocated part of its supply at launch. 8TC has one difficulty, no required mix between merged and standalone blocks, accepts any SHA-256 parent, and has zero premine.

8TC will stay on public NIST and BIP standards. It will not copy Soqucoin's patented pieces. The planned batch-signature idea is a separate design from public research, not PAT.

## 13. Risks and disclaimer

The software is experimental and the chain is young. Please read these facts before you hold a balance.

- **Merge mining is optional.** The rules accept standalone blocks and any SHA-256 parent. Merge mining can add a parent chain's security only if that chain's miners actually take part, so it is not a guaranteed defense. Because 8TC uses SHA-256, a large renter of SHA-256 mining power could try to attack it, and LWMA does not prevent a reorg.
- **Few miners.** In the first hours of mainnet, a handful of mining addresses found most blocks. One address found about half of them.
- **Uneven block times.** From height 61 the difficulty had to find its level. Blocks 61 to 200 arrived in about 3.5 minutes in total. Later, when nobody was mining, one gap lasted about 5 hours (December 9, 1:51 AM to 6:56 AM CST). The average spacing over the first 921 blocks was about 44 seconds, and over the last 100 of them about 28 seconds, against the 30-second target.
- **Few seeds, one operator.** The five built-in seed nodes are all run by ShedMiners. There are no DNS seeds, no checkpoints beyond genesis, and no minimum-chain-work setting.
- **Unsigned wallet.** The Windows wallet is not code-signed. Check its SHA-256 against the release before you run it.
- **Source not published yet.** As of December 9, 2026, the node source is not in this repository (see the note at the top).
- **No third-party security audit.** A bug in the node, in a later upgrade, in quantum-safe signatures, or in a wallet can lose coins. Run a node you built yourself if you are going to hold a balance, and keep the wallet file and its passphrase offline from the pool host.

Building ML-DSA, FN-DSA, SLH-DSA, or a batch-signature system is development and audit work, not a settings change. A specialist review should happen before those features are switched on. The sunset has to be announced early and clearly, or people could send coins to addresses that can no longer receive them.

The authors and the publisher of [shed-p00l.com](https://shed-p00l.com) do not promise that 8TC will have buyers, that an exchange will list it, that the pool will stay online, or that mining will return more value than the electricity it uses. 8TC is the unit of account of this chain. It is not a claim on the authors, on the pool, or on any asset. Nothing in this paper is financial advice, a solicitation, or an offer of a security.

The node is based on Bitcoin Core and Namecoin code. Review the eventual diff against Bitcoin Core 29.1 and the Namecoin AuxPoW branch before you depend on it. The license for the node will be stated in its source repository when it is published. Until then, this paper is provided as is, without warranty.

## 14. Planned future features (not being built yet)

The two ideas below are written down so they are not forgotten. They are **not implemented**, they are **not scheduled**, and they are not part of the launch rules.

### CD-style time-lock reward

A holder could choose to lock some 8TC for a set time, for example 3, 6, or 12 months, using time-locks, a feature Bitcoin-style coins already have. Like a certificate of deposit, the coins could not be moved until the lock ends. When they are unlocked, the network could pay a reward from a reserved part of the supply, so no coins are added on top of the 7,000,000,009 supply. Longer locks could earn a larger reward. This would need review before it is ever enabled.

### Atomic swaps

People could trade 8TC directly with other coins, for example Bitcoin Cash (BCH), Bitcoin (BTC), Litecoin (LTC), or Dogecoin (DOGE), peer to peer, without a middleman. The method is a hash time-locked contract (HTLC): each side locks its coins so that either both sides of the trade complete, or both are refunded. Neither side hands its coins to anyone else, so there is no custody.

## Sources

- NIST FIPS 204, Module-Lattice-Based Digital Signature Standard (ML-DSA): [https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.204.pdf](https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.204.pdf)
- NIST FIPS 205, Stateless Hash-Based Digital Signature Standard (SLH-DSA): [https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.205.pdf](https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.205.pdf)
- NIST Post-Quantum Cryptography project: [https://csrc.nist.gov/Projects/Post-Quantum-Cryptography](https://csrc.nist.gov/Projects/Post-Quantum-Cryptography)
- IETF draft on FN-DSA (Falcon) sizes and FIPS 206 status: [https://datatracker.ietf.org/doc/html/draft-ietf-cose-falcon-05](https://datatracker.ietf.org/doc/html/draft-ietf-cose-falcon-05)
- Open Quantum Safe and liboqs: [https://openquantumsafe.org/](https://openquantumsafe.org/)
- Bitcoin Core: [https://github.com/bitcoin/bitcoin](https://github.com/bitcoin/bitcoin)
- Namecoin AuxPoW port for Bitcoin Core 29.x (`auxpow-29.x`): [https://github.com/domob1812/namecore](https://github.com/domob1812/namecore)
- Fractal Bitcoin documentation, mining overview: [https://docs.fractalbitcoin.io/for-miners/minning-overview](https://docs.fractalbitcoin.io/for-miners/minning-overview)
- B0RG white paper, in the B0RG node repository, used here as the model for structure and tone
- Soqucoin site and source, used only as related work: [https://soqu.org/](https://soqu.org/), [https://github.com/soqucoin/soqucoin](https://github.com/soqucoin/soqucoin)
- Public pool and site for the B0RG family: [https://shed-p00l.com](https://shed-p00l.com)
