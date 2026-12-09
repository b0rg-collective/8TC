#!/usr/bin/env python3
"""Mine an 8TC genesis block (Bitcoin-style CreateGenesisBlock, reward 0, OP_RETURN output).
usage: genesis.py "<timestamp msg>" <nTime> <nBits hex> [startnonce]"""
import hashlib, struct, sys
def dsha(b): return hashlib.sha256(hashlib.sha256(b).digest()).digest()
def pushdata(b):
    n=len(b)
    if n<0x4c: return bytes([n])+b
    if n<=0xff: return b'\x4c'+bytes([n])+b
    return b'\x4d'+struct.pack('<H',n)+b
def varint(n): return bytes([n]) if n<0xfd else b'\xfd'+struct.pack('<H',n)
msg=sys.argv[1].encode(); nTime=int(sys.argv[2]); nBits=int(sys.argv[3],16); start=int(sys.argv[4]) if len(sys.argv)>4 else 0
# CScript() << 486604799 << CScriptNum(4) << msg
sig=pushdata(struct.pack('<I',486604799)) + b'\x01\x04' + pushdata(msg)
spk=b'\x6a'+pushdata(b'8TC')
tx=struct.pack('<i',1)+b'\x01'+b'\x00'*32+b'\xff\xff\xff\xff'+varint(len(sig))+sig+b'\xff\xff\xff\xff'+b'\x01'+struct.pack('<q',0)+varint(len(spk))+spk+b'\x00\x00\x00\x00'
merkle=dsha(tx)
exp=nBits>>24; target=(nBits&0xffffff)<<(8*(exp-3))
hdr=struct.pack('<i',1)+b'\x00'*32+merkle+struct.pack('<II',nTime,nBits)
n=start
while True:
    h=dsha(hdr+struct.pack('<I',n))
    if int.from_bytes(h,'little')<=target: break
    n+=1
print('nonce',n,'hash',h[::-1].hex(),'merkle',merkle[::-1].hex())
