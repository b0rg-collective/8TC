<p align="center">
  <img src="8tc-logo.jpg" alt="8TC" width="180">
</p>

# 8TC

8TC is a SHA-256 coin in the B0RG family, from the B0RG Collective. **Mainnet has been live since December 8, 2026** (11:16 PM CST), and it is merge mined with Bitcoin Cash (BCH).

It is built from Bitcoin Core 29.1 with Namecoin's merge-mining (AuxPoW) code, and uses SHA-256 proof of work, so SHA-256 miners such as Bitaxes and Bitcoin or Bitcoin Cash ASICs can mine it. Merge mining with Bitcoin Cash is its main protection against attacks from rented SHA-256 mining power. There is no premine and no developer fee in the consensus rules. Native addresses look like `8tc1q…` (bech32, lowercase). Legacy addresses start with `8`.

**Launch features:** cheap tokens and inscriptions from day one (Ordinals-style inscriptions and BRC-20-style tokens, kept cheap by 30-second blocks and low fees), with OP_CAT enabled at launch for smarter contracts and covenants. In short: zero premine (all coins mined), merge mined with Bitcoin Cash from launch, and cheap tokens and inscriptions with OP_CAT from launch.

Official website: [b0rgcoin.com](https://b0rgcoin.com)

Mining pool: [shed-p00l.com](https://shed-p00l.com)

White paper: [8TC-whitepaper.md](8TC-whitepaper.md) ([PDF](8TC-whitepaper.pdf))

## Download Wallet (Windows, mainnet)

**[Download 8TC Wallet v1.0.0 (Mainnet) for Windows](https://github.com/b0rg-collective/8TC/releases/tag/v1.0.0)** (`8TC-Wallet-v1.0.0-mainnet-win64.zip`)

- This is the **mainnet** wallet. It uses mainnet by default.
- The wallet is unsigned, so Windows SmartScreen may warn you: click **More info**, then **Run anyway**.
- SHA-256 of the zip: `b88ba5a67bb4e3af944a50dd6c5b5e9de23cbab2cd18563a5edc145e31b7feee`
- Direct mirror: [b0rgcoin.com/downloads/8TC-Wallet-v1.0.0-mainnet-win64.zip](https://b0rgcoin.com/downloads/8TC-Wallet-v1.0.0-mainnet-win64.zip)

Mainnet genesis hash: `0000000076d2a94eabc67add591ad1f293c69584d4baa7ee07b01140aa90fcf0`

| | |
|---|---|
| Name and ticker | 8TC |
| Family | B0RG Collective |
| Proof of work | SHA-256, merge mined with Bitcoin Cash (BCH) from launch |
| Block time | 30 seconds |
| Supply | 7,000,000,009 8TC, no premine |
| Address prefix | 8tc1 (native) / 8 (legacy) |
| Tokens and inscriptions | Cheap Ordinals-style inscriptions and BRC-20-style tokens, OP_CAT enabled, from launch |
| Status | Mainnet live since December 8, 2026 |

## Planned future features (not being built yet)

These ideas are listed for the record. They are **not implemented** and **not scheduled**.

- **Lock bonus (holder reward).** A holder can choose to lock 8TC for a set time, such as 3, 6, or 12 months, using time-locks. When the lock ends and the coins are unlocked, a bonus is paid from a reserved part of the supply. This would need review before it is ever enabled.
- **Atomic swaps.** People could swap 8TC directly with other coins, such as BCH, BTC, LTC, or DOGE, peer to peer, using hash time-locked contracts. No middleman holds anyone's coins.

The consensus rules, reserved add-ons, planned future features, and the risk statement are in the white paper. Do not treat this README as an offer to sell coins.

## Community & Links

**Websites**

- B0RG website (with the 8TC section): [b0rgcoin.com](https://b0rgcoin.com) · [8TC section](https://b0rgcoin.com/#8tc)
- Shed-P00l mining pool: [shed-p00l.com](https://shed-p00l.com)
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
