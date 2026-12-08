# 8TC

<p align="center">
  <img src="8tc-logo.jpg" alt="8TC logo" width="140">
</p>

**White paper.** Draft for review. Not a public release. Software has not shipped. This document describes the planned consensus rules and the reserved add-ons for 8TC. It is not an offer to sell a token, and it promises no listing, liquidity, or return.

Date: December 3, 2026 (America/Chicago)

Updated: December 8, 2026 (America/Chicago). Switched the proof of work to SHA-256, merge mined with Bitcoin Cash from launch. Changed addresses to start with 8TC. Added the planned future features section. Also on December 8, 2026: added cheap tokens and inscriptions, with OP_CAT, as launch features.

Website: [https://shed-p00l.com](https://shed-p00l.com)

8TC is a coin in the B0RG family, published under the B0RG Collective. The node will be built from the Litecoin Core codebase. Litecoin Core is itself a fork of Bitcoin Core. Copyright notices for those projects will be kept with the node when it is released.

Until that node is released, treat this paper as a design for review. Numbers in the parameter tables below are locked as of this draft. Ports, seed nodes, genesis hashes, and other node details will be published with the software. They are not invented here.

## Abstract

8TC (ticker **8TC**) is a single-chain proof-of-work network. The work function is SHA-256 (SHA256d), the same proof of work Bitcoin and Bitcoin Cash use, so SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine it. From launch, 8TC is planned to be merge mined (AuxPoW) with Bitcoin Cash: a Bitcoin Cash miner can do the work for both chains at once, so the large amount of mining power behind Bitcoin Cash helps protect 8TC.

Blocks are targeted at 30 seconds. Spendable supply is exactly **7,000,000,009** 8TC. Genesis pays nothing and is not spendable. There is no premine and no developer fee in the consensus rules. The subsidy starts at 1,750 8TC per block and halves, by an integer right shift, every 2,000,000 blocks (about 1.9 years at the target spacing). Block 1 pays 1,759.28 8TC so the series lands on that supply exactly. Coinbase outputs mature after 100 blocks. Difficulty is Zawy LWMA-1 over a 60-block window, first applied at height 61.

From launch, 8TC also supports cheap tokens and inscriptions (Ordinals-style inscriptions and BRC-20-style tokens), kept cheap by 30-second blocks and low fees, and OP_CAT is enabled at launch for smarter contracts and covenants. See section 7.

The launch is meant to be lightning easy: a node built from the Litecoin Core codebase, using SHA-256 and merge mined with Bitcoin Cash, which pools and exchanges already understand. Future add-ons are pre-wired as dormant switches and left off at launch. Miners can later signal to turn a feature on, without a messy hard fork that splits the chain. Those reserved add-ons include optional quantum-safe addresses, MWEB privacy, Taproot, Lightning, a batch-signature system built only from public research, and a legacy-address sunset height. Two more ideas, a lock bonus (holder reward) and atomic swaps, are listed later as planned future features that are not being built yet.

Transfers are transparent at launch. Native SegWit addresses use bech32 with the human-readable part `8tc`, so they look like `8tc1q…`. Bech32 is written in lowercase and does not care about upper or lower case. Legacy base58 addresses use version byte `0x12` (decimal 18), which makes them start with `8`. The wallet should never reuse addresses by default.

## 1. Motivation

SHA-256 is the proof of work used by Bitcoin and Bitcoin Cash, and there is a very large amount of SHA-256 mining power in the world, including mining power that can be rented. That is useful, because Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine 8TC, but it is also a risk: a small SHA-256 coin can be easier for one large renter to overwhelm or attack. Merge mining with Bitcoin Cash from launch is 8TC's main protection against that. 8TC keeps 30-second blocks and a node built from the Litecoin Core codebase that node operators, pools, and wallet software already know how to run.

The design rule is launch light, upgrade anything. Day one should ship fast and stay cheap to run on a small computer. Day two and after should not require a chain split every time a feature is ready. That is why add-ons are reserved from the first block as dormant switches, in the style of BIP9 or BIP8 version bits, with spare script hooks and a reserved witness version for later address types.

Quantum computers are part of that future, but they are not a reason to make every transaction heavy on day one. A strong enough quantum computer would threaten wallet signatures, which is how coins are unlocked, not SHA-256 mining in any serious way. 8TC therefore keeps today's Litecoin-style signatures at launch, and reserves a later, optional quantum-safe address type. People can move coins into that type when they want.

This is a compatibility and upgradeability choice. It is not a claim that any exchange has listed 8TC, and this paper does not ask for a listing.

## 2. Units and supply

| | |
|---|---|
| Name and ticker | 8TC |
| Mining | SHA-256, merge mined with Bitcoin Cash (BCH) from launch |
| Family | B0RG Collective |
| Base unit | 1 atomic unit = 10⁻⁸ 8TC |
| `COIN` | 100,000,000 atomic units |
| Maximum spendable supply | 7,000,000,009.00000000 8TC |
| Premine | 0 |
| Protocol developer fee | 0 |
| Genesis subsidy | 0 |

`MAX_MONEY` equals that maximum supply. An amount outside `0 .. MAX_MONEY` is not valid money.

The planned subsidy function matches the integer-halving schedule already used by B0RG, because those are the same locked numbers:

- Height 0 returns 0.
- For height `h >= 1`, the era is `(h - 1) / 2,000,000`.
- The subsidy is `1,750 * COIN` shifted right by that many bits.
- If the shift count is 64 or more, or the shifted value is 0, the subsidy is 0.
- Height 1 adds `928,000,000` atomic units (9.28 8TC) on top of the base subsidy, so block 1 pays **1,759.28** 8TC.

Heights 1 through 2,000,000 are era 0 (1,750 8TC, except block 1). Height 2,000,001 is the first block of era 1, at half the base subsidy in integer units. The unadjusted series of `2,000,000` blocks of each term `(1,750 * COIN >> k)` sums to 6,999,999,999.72 8TC. The 9.28 8TC remainder on block 1 closes the gap to 7,000,000,009.

Under that arithmetic, paying blocks run from height 1 through 76,000,000. Height 76,000,000, era 37, pays 1 atomic unit. Height 0 pays 0. The node should ship with a unit test that sums every paying block and requires that exact total.

A pool may still charge its own fee. That is pool policy, not a consensus rule.

## 3. Proof of work

**Proof of work.** The proof of work is SHA256d (SHA-256 applied twice) of the serialized 80-byte Bitcoin-style header, the same function Bitcoin and Bitcoin Cash use, so existing SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine 8TC. The block is identified by that same hash. The digest is read as a little-endian integer and must be less than or equal to the target expanded from `nBits`. The target must be in range and must not be easier than `powLimit`. The exact `powLimit` will be locked in the node at release.

The header layout is the usual Litecoin and Bitcoin header: version, previous block hash, merkle root, timestamp, compact target, and 32-bit nonce. 8TC does not use B0RG's 88-byte Kadena-style header or BLAKE2s.

### 3.1 Merge mining with Bitcoin Cash (AuxPoW)

From launch, 8TC is planned to be merge mined with Bitcoin Cash. With merge mining (AuxPoW, short for auxiliary proof of work), a Bitcoin Cash miner puts a small proof of the 8TC block inside a Bitcoin Cash block. When that work meets 8TC's difficulty, the 8TC block is accepted too. The miner does not split its power between the two coins, and Bitcoin Cash is not changed.

This is the main protection for 8TC. Because Bitcoin Cash has a large amount of mining power, an attacker would have to outwork the Bitcoin Cash miners who merge mine 8TC, not just a small 8TC-only pool. 8TC can also be mined on its own, but blocks found through merge mining add the Bitcoin Cash miners' protection.

How AuxPoW is added to a node built from the Litecoin Core codebase, and the AuxPoW chain ID for 8TC, will be published with the node.

### 3.2 Genesis

Genesis pays 0. The genesis transaction is not connected into the UTXO set. The genesis message, timestamp, nonce, and hashes will be fixed when the node is released. They are not set in this draft.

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

| Rule | Planned mainnet value |
|---|---|
| Target spacing | 30 seconds |
| Proof of work | SHA-256 (SHA256d), merge mined with Bitcoin Cash (AuxPoW) from launch |
| LWMA window | 60 blocks, from height 61 |
| Halving interval | 2,000,000 blocks (about 1.9 years) |
| Base subsidy | 1,750 8TC |
| Block 1 subsidy | 1,759.28 8TC |
| Maximum spendable supply | 7,000,000,009 8TC |
| Premine | 0 |
| Protocol developer fee | 0 |
| Coinbase maturity | 100 blocks (50 minutes at the target spacing) |
| Native SegWit | bech32 human-readable part `8tc` (addresses look like `8tc1q…`) |
| Legacy P2PKH | base58 version byte `0x12`, addresses start with `8` |
| AuxPoW merge mining with Bitcoin Cash | on from launch |
| Tokens, inscriptions, OP_CAT | on from launch (see section 7) |
| MWEB, Taproot, quantum-safe addresses, batch signatures, sunset | reserved at genesis, dormant at launch |

Coinbase maturity is the consensus constant 100. At a 30-second target that is 50 minutes. A coinbase output cannot be spent before then. The same 100-block rule is Litecoin's; 8TC does not lower it.

This paper treats the bech32 human-readable part as `8tc`, so addresses look like `8tc1q…`. That matches how Bitcoin uses `bc` and Litecoin uses `ltc`. Bech32 addresses are lowercase; the encoding treats upper and lower case the same. Script-hash prefixes, private-key encodings, P2P ports, RPC ports, and message-start bytes will be published with the node.

## 6. Addresses and wallets

Mainnet, as locked in this draft:

| Use | Encoding |
|---|---|
| Legacy P2PKH | base58, version byte `0x12` (decimal 18), addresses start with `8` |
| Native SegWit | bech32 human-readable part `8tc`, addresses look like `8tc1q…` |

Script-hash prefixes, private-key encodings, and testnet or regtest strings will be published with the node. If MWEB is later switched on, its address human-readable part will be defined in that upgrade. It is not set here.

The legacy version byte was checked for this draft: with `0x12`, every possible 25-byte base58check address starts with `8`. No other single version byte does that for every address.

The wallet should never reuse addresses by default. A public key only becomes visible when coins are spent from that address. Using a fresh address every time keeps most coins hidden, including from a future quantum attacker. That costs nothing.

## 7. Launch features: tokens, inscriptions, and OP_CAT

These are **launch features**, on from the first block. They are not dormant switches and not later add-ons.

- **Inscriptions.** Ordinals-style inscriptions let people attach data, such as text or pictures, to coins and keep it on the chain.
- **Tokens.** BRC-20-style tokens let people create and move their own tokens on 8TC.
- **Why they are cheap.** Blocks come every 30 seconds, and fees are planned to be low, so inscriptions and tokens on 8TC are cheap and quick to confirm.
- **OP_CAT.** The OP_CAT script operation is enabled at launch. It joins two pieces of data together, which lets people write smarter contracts and covenants (rules about how coins may be spent later).

In short: zero premine (all coins are mined), merge mined with Bitcoin Cash from launch, and cheap tokens and inscriptions with OP_CAT from launch.

## 8. Reserved add-ons

8TC is meant to launch as a plain coin and still have a Swiss Army knife of options ready for later. Each add-on below is reserved at genesis and left off unless the notes say otherwise: AuxPoW merge mining with Bitcoin Cash is planned from launch, and MWEB is already in the Litecoin Core code and kept unused by default. Activation is planned through miner signaling (BIP9 or BIP8-style version bits), not through a hard fork.

Spare slots in the script language, including Taproot, tapscript, and OP_SUCCESS-style hooks, are set aside so later rules can fill in. A witness version is reserved for quantum-safe addresses. Merge mining (AuxPoW) with Bitcoin Cash is not a later switch: it is planned to be on from the first block.

| Add-on | What it does | When | Effort | Notes |
|---|---|---|---|---|
| AuxPoW merge mining with Bitcoin Cash | The same SHA-256 work counts for both Bitcoin Cash and 8TC, which protects 8TC. | On from launch | Medium | Not in Litecoin Core. This is the Dogecoin-style add-on, used here with Bitcoin Cash as the main chain. See section 3.1. |
| Quantum-safe addresses | A new address type that still works if quantum computers break today's signatures. | Later switch | Large | Real cryptography work and an audit. A witness version is reserved at launch. Planned options are NIST ML-DSA or FN-DSA (Falcon). |
| MWEB privacy | Optional private payments, the same system Litecoin already has. | In the code; off by default | Small | Inherited from Litecoin Core. Users opt in, so default blocks stay light. |
| Lightning Network | Instant, low-fee payments on a side layer. | Later, as an ecosystem | Small | Works with SegWit and Taproot if 8TC stays a close Litecoin fork. |
| Taproot scripts | Neater, more private spend conditions, plus spare hooks for later upgrades. | Later switch | Small | Litecoin already has Taproot. Pre-wire tapscript and OP_SUCCESS-style slots. |
| Tokens and inscriptions | Ordinals-style inscriptions and BRC-20-style tokens on 8TC, cheap thanks to 30-second blocks and low fees. | On from launch | Medium | Launch feature, not a dormant switch. See section 7. |
| Atomic swaps | Trade 8TC for other coins without a middleman. | Planned future feature, not being built yet | Small | See the planned future features section. |
| OP_CAT, covenants and vaults | Smarter contracts and covenants: rules that limit how coins can be spent later, useful for safer custody. | OP_CAT on from launch | Medium | OP_CAT is enabled at launch (see section 7). Other covenant designs are still research. |
| Legacy-address sunset | A planned block after which old-style addresses can no longer receive coins. | Reserved at launch | Medium | Placeholder height at launch. Needs clear warning before it kicks in. |
| Checkpoints / anti-51% | Extra brakes against a deep chain rewrite if hashrate is low. | Checkpoints at launch | Small | Checkpoints are already in Litecoin Core. Stronger defenses are extra work. |
| Batch signatures | A way to check many signatures together, to keep later quantum-safe use lighter. | Later switch | Large | To be designed only from public research and public standards. It will not use Soqucoin's patented PAT. |

Effort in that table is a rough size of the work, not a cost or a timeline. Small means it is mostly already in Litecoin Core. Medium and large mean real extra development.

Fees should scale with size, so if larger quantum-safe signatures are later switched on, they pay their way and do not crowd out ordinary transactions.

## 9. Quantum-safe path

Mining stays as it is. There are two different quantum tricks, and they are not equal.

- Shor's method is the real risk. A strong enough quantum computer could work out a wallet's secret from its public key. That is how coins get spent. Today's Litecoin-style signatures, the same family Bitcoin uses, are in this boat.
- Grover's method only makes guessing a bit faster, including the guessing miners already do. It does not give a big edge on SHA-256 mining. 8TC can keep SHA-256, and current SHA-256 miners, such as Bitaxes and Bitcoin or Bitcoin Cash ASICs, can mine it.

A later soft-fork upgrade can add the quantum-safe address type beside normal addresses. People move coins when they are ready. Making that type optional, and charging fees by size, is how the chain stays light enough for a cheap PC or a small cloud computer.

No Litecoin fork already ships quantum-safe addresses ready to copy. Adding them is real cryptography work, and it needs a careful review before people trust it with coins. Open-source libraries such as liboqs, from the Open Quantum Safe project, are a sensible starting point for the code. They are not a finished coin.

Signature and public-key sizes, in bytes:

| Scheme | Signature | Public key | Status |
|---|---|---|---|
| Today's Litecoin-style (ECDSA) | 70 to 72 | 33 | In use now |
| FN-DSA-512 (Falcon) | 666 | 897 | FIPS 206 not published yet |
| FN-DSA-1024 (Falcon) | 1,280 | 1,793 | FIPS 206 not published yet |
| ML-DSA-44 (Dilithium) | 2,420 | 1,312 | FIPS 204, published 2024 |
| ML-DSA-65 (Dilithium) | 3,309 | 1,952 | FIPS 204, published 2024 |
| SLH-DSA-128s (SPHINCS+) | 7,856 | 32 | FIPS 205, published 2024 |

ML-DSA and SLH-DSA figures are from NIST FIPS 204 and FIPS 205, published August 13, 2024. FN-DSA figures are the Falcon parameter-set sizes cited in the IETF FN-DSA draft; FIPS 206 is not published yet. The first row is the usual encoded size for today's Litecoin and Bitcoin signatures, not a NIST figure. Figures were checked for the design plan on December 3, 2026.

FN-DSA is the most compact of the three, but it is harder to implement safely, and the standard is not final. ML-DSA and SLH-DSA are published U.S. standards and can be used when that upgrade is built. Larger official sets exist; they are bigger still. The launch should leave room for the choice.

## 10. Roadmap

**Phase 1: Lightning-fast launch.** Ship a node built from the Litecoin Core codebase, using SHA-256 and merge mined with Bitcoin Cash from launch, with cheap tokens and inscriptions and OP_CAT from the first block, which pools and exchanges already understand. Every other add-on switch is reserved from day one and left off. The wallet does not reuse addresses. SHA-256 miners, and Bitcoin Cash pools that merge mine, can point at 8TC once it is up. This phase is the node, a desktop wallet, and pool support. It has not shipped as of this draft.

**Phase 2: Switch on add-ons.** Turn features on by miner signaling as they are ready, starting with the quantum-safe address type. Older software can still run. People move coins into the safer type when they want. Other reserved add-ons, including MWEB, Taproot, and batch signatures, can be switched on when each one is built and reviewed. This paper does not set calendar dates for those switches.

**Phase 3: Legacy sunset.** At the planned block height, old-style addresses can no longer receive coins. That height should be set only when quantum risk is close enough, and with plenty of warning. A placeholder is reserved at launch so this does not require a messy later split.

## 11. Related work

Soqucoin (SOQ) has had a mainnet since October 13, 2026. It uses ML-DSA-44 on every transaction from the first block (2,420-byte signature, 1,312-byte public key), 60-second blocks, DigiShield every block, and AuxPoW with Litecoin and Dogecoin from block 0. It is a Dogecoin Core fork. Its authors have published a Halborn audit with 30 findings remediated, 21 provisional patent applications, and a PAT batch-attestation design. Its SoquObscura confidential transactions were not active at the time of that description.

8TC will not beat Soqucoin at being quantum-first. Soqucoin already runs that way on mainnet. 8TC's differences are a lighter, simpler launch, the option of smaller signatures later with Falcon (666 bytes, though that standard is not final), the broader add-on toolbox that comes with a Litecoin Core base (MWEB, Lightning, and Taproot), SHA-256 merge mining with Bitcoin Cash from launch, and the B0RG ecosystem: the shed-p00l.com pool, explorer, and Discord.

8TC will stay on public NIST and BIP standards. It will not copy Soqucoin's patented pieces. The planned batch-signature add-on is a separate design from public research, not PAT.

## 12. Risks and disclaimer

This is a draft for review, and the chain has not launched. The software will be experimental. A young proof-of-work chain can be reorganized, and LWMA does not prevent that. Because 8TC uses SHA-256, a large renter of SHA-256 mining power could try to attack it; merge mining with Bitcoin Cash from launch is the main protection against this. A bug in the fork, in a later upgrade, in MWEB, in quantum-safe signatures, or in a wallet can lose coins. Run a node you built yourself if you are going to hold a balance, and keep the wallet file and its passphrase offline from the pool host.

Building ML-DSA, FN-DSA, SLH-DSA, or a batch-signature system is development and audit work, not a settings change. A specialist review should happen before those features are switched on. The sunset has to be announced early and clearly, or people could send coins to addresses that can no longer receive them.

Tokens and inscriptions add data to the chain, so heavy use can make the chain bigger and raise fees for everyone. Cheap, frequent blocks help, but they do not remove that trade-off.

The authors and the publisher of [shed-p00l.com](https://shed-p00l.com) do not promise that 8TC will have buyers, that an exchange will list it, that the pool will stay online, or that mining will return more value than the electricity it uses. 8TC is the unit of account of this chain. It is not a claim on the authors, on the pool, or on any asset. Nothing in this paper is financial advice, a solicitation, or an offer of a security.

Review the eventual diff against Litecoin Core before you depend on it. The license for the node, including this paper when it is published with the software, will be stated in that repository. Until then, this draft is provided as is, without warranty, and is not a public release.

## 13. Planned future features (not being built yet)

The two ideas below are written down so they are not forgotten. They are **not implemented**, they are **not scheduled**, and they are not part of the launch rules.

### Lock bonus (holder reward)

A holder could choose to lock some 8TC for a set time, for example 3, 6, or 12 months, using time-locks, a feature Bitcoin-style coins already have. Locked coins could not be moved until the lock ends. When they are unlocked, the network could pay a lock bonus (a holder reward) from a reserved part of the supply, so no coins are added on top of the 7,000,000,009 supply. Longer locks could earn a larger bonus. This would need review before it is ever enabled.

### Atomic swaps

People could trade 8TC directly with other coins, for example Bitcoin Cash (BCH), Bitcoin (BTC), Litecoin (LTC), or Dogecoin (DOGE), peer to peer, without a middleman. The method is a hash time-locked contract (HTLC): each side locks its coins so that either both sides of the trade complete, or both are refunded. Neither side hands its coins to anyone else, so there is no custody.

## Sources

- NIST FIPS 204, Module-Lattice-Based Digital Signature Standard (ML-DSA): [https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.204.pdf](https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.204.pdf)
- NIST FIPS 205, Stateless Hash-Based Digital Signature Standard (SLH-DSA): [https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.205.pdf](https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.205.pdf)
- NIST Post-Quantum Cryptography project: [https://csrc.nist.gov/Projects/Post-Quantum-Cryptography](https://csrc.nist.gov/Projects/Post-Quantum-Cryptography)
- IETF draft on FN-DSA (Falcon) sizes and FIPS 206 status: [https://datatracker.ietf.org/doc/html/draft-ietf-cose-falcon-05](https://datatracker.ietf.org/doc/html/draft-ietf-cose-falcon-05)
- Open Quantum Safe and liboqs: [https://openquantumsafe.org/](https://openquantumsafe.org/)
- Litecoin Core: [https://github.com/litecoin-project/litecoin](https://github.com/litecoin-project/litecoin)
- B0RG white paper, in the B0RG node repository, used here as the model for structure and tone
- Soqucoin site and source, used only as related work: [https://soqu.org/](https://soqu.org/), [https://github.com/soqucoin/soqucoin](https://github.com/soqucoin/soqucoin)
- Public pool and site for the B0RG family: [https://shed-p00l.com](https://shed-p00l.com)
