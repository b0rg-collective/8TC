# 8TC node source

This branch holds the complete source tree of the 8TC v1.1.0 node, wallet and tools (`8tcd`, `8tc-cli`, `8tc-qt`).

- **Base:** Namecoin Core `auxpow-32.x` ([domob1812/namecore](https://github.com/domob1812/namecore), commit `5e3b923c6`), which is Bitcoin Core 32.2 with Namecoin's AuxPoW (merge-mining) code and without Namecoin's name features.
- **8TC changes:** 21 files on top of that base (17 text files plus 4 icon images). Review them in one place: [`source/8tc-core.patch`](https://github.com/b0rg-collective/8TC/blob/main/source/8tc-core.patch) on the `main` branch is the full text diff against the base commit (the four icon images are binary and are not in the text diff).
- **What the changes do:** 8TC name, ticker and units (8 decimals, 7,000,000,009 max supply), mainnet chain parameters (genesis, ports 18880/18881, address prefixes `8tc1` / `8` / `C`, AuxPoW chain ID `0x0838`), 30-second blocks with LWMA difficulty (60-block window), 1,750 reward halving every 2,000,000 blocks, OP_CAT enabled, Taproot off, and the five built-in seed nodes.
- **License:** MIT, as in `COPYING` (Bitcoin Core and Namecoin copyright notices are kept).
- **Build:** the same as Bitcoin Core 32: `cmake -B build && cmake --build build -j$(nproc)`. See `doc/build-unix.md` for the dependencies. Run mainnet with `-chain=main`.

This tree contains tracked source only. There are no build outputs, wallets, keys, passwords or config files. There is no third-party audit of the 8TC changes yet. The source is published so anyone can check it.
