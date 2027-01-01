<p align="center">
  <img src="8tc-logo.jpg" alt="8TC" width="180">
</p>

# 8TC - Hive Mind Coin

8TC - Hive Mind Coin is a SHA-256 coin in the B0RG family, from the B0RG Collective. **Mainnet has been live since December 8, 2026** (11:16 PM CST).

The current version, v1.1.1, is built from Bitcoin Core 32.2 with Namecoin's merge-mining (AuxPoW) code, and uses SHA-256 proof of work, so SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine it. 8TC is an AuxPoW chain: it can be **merge mined with any SHA-256 coin** (Bitcoin, Bitcoin Cash, and others), and it can also be mined on its own. The rules do not name a parent coin and do not require merge mining. ShedMiners' own pools use Bitcoin Cash as the parent. There is no premine and no developer fee in the consensus rules. Native addresses look like `8tc1q…` (bech32, lowercase). Legacy addresses start with `8`.

**What is live:** SHA-256 AuxPoW from block 0, 30-second blocks, OP_CAT enabled from block 0, zero premine (all coins mined). **What is not available yet:** Taproot is off for now, so Ordinals-style inscriptions and BRC-20-style tokens (which depend on Taproot) are not available yet.

Official website: [b0rgcoin.com](https://b0rgcoin.com)

Mining pool: [shed-p00l.com](https://shed-p00l.com)

Block explorer: [8tc-explorer.shed-p00l.com](https://8tc-explorer.shed-p00l.com)

Source code: [node-source branch](https://github.com/b0rg-collective/8TC/tree/node-source) · [8TC changes as one patch](source/8tc-core.patch)

White paper: [8TC-whitepaper.md](8TC-whitepaper.md) ([PDF](8TC-whitepaper.pdf))

## Download (mainnet)

**Latest version: [8TC v1.1.1](https://github.com/b0rg-collective/8TC/releases/tag/v1.1.1)**, an optional update that protects new nodes while they sync. It is not a hard fork and does not change the coin rules, so v1.1.0 nodes stay compatible.

- **Windows wallet:** [8TC-Wallet-v1.1.1-mainnet-win64.zip](https://github.com/b0rg-collective/8TC/releases/download/v1.1.1/8TC-Wallet-v1.1.1-mainnet-win64.zip)
- **Linux node:** [8tc-v1.1.1-linux-x86_64.tar.gz](https://github.com/b0rg-collective/8TC/releases/download/v1.1.1/8tc-v1.1.1-linux-x86_64.tar.gz) (Ubuntu 22.04 or newer)
- **Already have the wallet?** Follow the [upgrade steps](https://github.com/b0rg-collective/8TC/releases/tag/v1.1.1).
- The Windows wallet is unsigned, so SmartScreen may warn you. Only continue if you downloaded it from the official link above.
- Checksums, also in [SHA256SUMS.txt](https://github.com/b0rg-collective/8TC/releases/download/v1.1.1/SHA256SUMS.txt):

  ```
  5d3af73c65f2a8668862dbf2804bf43c8d8ef30164477ef42eefe637728a439c  8TC-Wallet-v1.1.1-mainnet-win64.zip
  263a1df15dd4e7f44452adbef567c8b5eebfd34f9bd5676ee71daa421073cfcf  8tc-v1.1.1-linux-x86_64.tar.gz
  ```

## Chain facts

Mainnet genesis hash: `0000000076d2a94eabc67add591ad1f293c69584d4baa7ee07b01140aa90fcf0`

Genesis message: `8TC launch BCH 980961 000000000000000001527254cb32a607771583adbd7f7ca5f46d83d541d5527c` (the hash of Bitcoin Cash block 980961, found nine minutes before genesis, so genesis could not have been created before that block existed). The genesis block pays 0 and is not spendable.

| | |
|---|---|
| Name | 8TC - Hive Mind Coin |
| Ticker | 8TC |
| Family | B0RG Collective |
| Codebase | Bitcoin Core 32.2 + Namecoin AuxPoW (v1.1.0 and v1.1.1). v1.0.0 used Bitcoin Core 29.1 |
| Proof of work | SHA-256 (SHA256d). AuxPoW from block 0: merge mined with any SHA-256 coin, or mined on its own |
| AuxPoW chain ID | `0x0838` (2104) |
| Block time | 30 seconds (target) |
| Difficulty | Zawy LWMA-1, 60-block window, every block, from height 61 |
| Reward | 1,750 8TC per block, halves every 2,000,000 blocks (about 1.9 years). Block 1 pays 1,759.28 8TC |
| Supply | 7,000,000,009 8TC, no premine, no developer fee |
| Coinbase maturity | 100 blocks |
| Address prefixes | `8tc1` bech32 (native) / `8` legacy / `C` script-hash |
| Scripts | OP_CAT enabled from block 0 (520-byte limit). Taproot off for now |
| Ports | P2P 18880, RPC 18881 (local use) |
| Seeds (built in, P2P 18880) | `174.138.71.205` (New York), `108.165.15.103` (Houston), `178.128.6.117` (San Francisco), `159.223.214.155` (Amsterdam), `5.222.39.105` (Helsinki) |
| Pools (ShedMiners, BCH parent) | PROP on port 3380, SOLO on port 4380, at [shed-p00l.com/pool/8tc](https://shed-p00l.com/pool/8tc) |
| Status | Mainnet live since December 8, 2026 |

**Merge mining is optional.** The consensus rules accept standalone blocks and any SHA-256 parent chain, so merge mining adds a parent chain's security only as far as its miners take part. Details and a dated mainnet snapshot are in section 3.1 of the white paper.

**Launch disclosure.** Blocks 1 through 19 were mined by the project's own address, `8c81Eovnu5bH3BhPdpnc8RbwqNTebK8SpR`, during launch testing. That address has mined 33 blocks in total (up to block 883, as of block 921), 57,759.28 8TC. All 8TC is mined, with no premine and no developer fee in the consensus rules.

**Known limits.** The five seed relays are all run by ShedMiners, and there are no DNS seeds or checkpoints beyond genesis. The wallet is unsigned. The node source is published on the [`node-source`](https://github.com/b0rg-collective/8TC/tree/node-source) branch, and every 8TC change is in [`source/8tc-core.patch`](source/8tc-core.patch). There has been no third-party security audit. See the risks section of the white paper.

## Planned future features (not being built yet)

These ideas are listed for the record. They are **not implemented** and **not scheduled**.

- **CD-style time-lock reward.** A holder can choose to lock 8TC for a set time, such as 3, 6, or 12 months, using time-locks. Like a certificate of deposit, the coins stay locked until the end, and when the lock ends a reward is paid from a reserved part of the supply. This would need review before it is ever enabled.
- **Atomic swaps.** People could swap 8TC directly with other coins, such as BCH, BTC, LTC, or DOGE, peer to peer, using hash time-locked contracts. No middleman holds anyone's coins.
- **Also planned only:** quantum-safe addresses, Lightning, a batch-signature system, a legacy-address sunset, and switching Taproot on.

The consensus rules, planned ideas, and the risk statement are in the white paper. Do not treat this README as an offer to sell coins.

## Community & Links

**Websites**

- B0RG website (with the 8TC section): [b0rgcoin.com](https://b0rgcoin.com) · [8TC section](https://b0rgcoin.com/#8tc)
- Shed-P00l mining pool: [shed-p00l.com](https://shed-p00l.com)
- 8TC block explorer: [8tc-explorer.shed-p00l.com](https://8tc-explorer.shed-p00l.com)
- B0RG block explorer: [explorer.shed-p00l.com](https://explorer.shed-p00l.com)
- AintPool (B0RG SOLO pool): [aintpool.com](https://aintpool.com)

**GitHub**

- B0RG Collective on GitHub: [github.com/b0rg-collective](https://github.com/b0rg-collective)
- B0RG (Assimilation Coin) node: [b0rg-collective/b0rg](https://github.com/b0rg-collective/b0rg)
- 8TC: [b0rg-collective/8TC](https://github.com/b0rg-collective/8TC)
- B0RGAXE Dashboard (Bitaxe fleet dashboard): [b0rg-collective/B0RGAXE-Dashboard](https://github.com/b0rg-collective/B0RGAXE-Dashboard)
- ShedMiners Split (hashrate splitter and scheduler): [b0rg-collective/ShedMiners-Split](https://github.com/b0rg-collective/ShedMiners-Split)

**Socials**

- Discord (B0RG C0LLECTIVE): [discord.gg/tyFcYMPSKq](https://discord.gg/tyFcYMPSKq)
- Telegram (B0RG_COLLECTIVE): [t.me/+FVT3yf_9KVQ3MDcx](https://t.me/+FVT3yf_9KVQ3MDcx)
- X: [@b0rg79](https://x.com/b0rg79)
- Bitcointalk [ANN] thread: [topic 5601184](https://bitcointalk.org/index.php?topic=5601184.0)
- Bitcointalk account B0RG_COLLECTIVE: [profile](https://bitcointalk.org/index.php?action=profile;u=3775711)
