# 8TC node source

The full node source tree is on the [`node-source`](https://github.com/b0rg-collective/8TC/tree/node-source) branch of this repository. The newest commit there is v1.1.0, and the commit before it is the v1.0.0 tree.

- `8tc-core.patch` is every 8TC v1.1.0 change to the base code in one text diff. Base: [Namecoin Core](https://github.com/domob1812/namecore) branch `auxpow-32.x`, commit `5e3b923c6` (Bitcoin Core 32.2 plus Namecoin AuxPoW). Apply it with `git apply` on that commit. The four icon images change too and are not in this text diff, so use the `node-source` branch for the exact tree.
- `8tc-core-v1.0.0.patch` is the same thing for v1.0.0. Base: branch `auxpow-29.x`, commit `56855fd0` (Bitcoin Core 29.1 plus Namecoin AuxPoW).
- `genesis.py` is the helper used to search for the mainnet genesis block.
- Mainnet genesis hash: `0000000076d2a94eabc67add591ad1f293c69584d4baa7ee07b01140aa90fcf0`.
- Build: `cmake -B build && cmake --build build -j$(nproc)`, as for Bitcoin Core 32.

There is no third-party audit of these changes yet.
