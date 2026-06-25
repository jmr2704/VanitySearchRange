/*
 * This file is part of the VanitySearch distribution (https://github.com/JeanLucPons/VanitySearch).
 * Copyright (c) 2019 Jean Luc PONS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
*/

// ---------------------------------------------------------------------------------
// SHA256
// ---------------------------------------------------------------------------------

__device__ __constant__ uint32_t K[] =
{
    0x428A2F98, 0x71374491, 0xB5C0FBCF, 0xE9B5DBA5,
    0x3956C25B, 0x59F111F1, 0x923F82A4, 0xAB1C5ED5,
    0xD807AA98, 0x12835B01, 0x243185BE, 0x550C7DC3,
    0x72BE5D74, 0x80DEB1FE, 0x9BDC06A7, 0xC19BF174,
    0xE49B69C1, 0xEFBE4786, 0x0FC19DC6, 0x240CA1CC,
    0x2DE92C6F, 0x4A7484AA, 0x5CB0A9DC, 0x76F988DA,
    0x983E5152, 0xA831C66D, 0xB00327C8, 0xBF597FC7,
    0xC6E00BF3, 0xD5A79147, 0x06CA6351, 0x14292967,
    0x27B70A85, 0x2E1B2138, 0x4D2C6DFC, 0x53380D13,
    0x650A7354, 0x766A0ABB, 0x81C2C92E, 0x92722C85,
    0xA2BFE8A1, 0xA81A664B, 0xC24B8B70, 0xC76C51A3,
    0xD192E819, 0xD6990624, 0xF40E3585, 0x106AA070,
    0x19A4C116, 0x1E376C08, 0x2748774C, 0x34B0BCB5,
    0x391C0CB3, 0x4ED8AA4A, 0x5B9CCA4F, 0x682E6FF3,
    0x748F82EE, 0x78A5636F, 0x84C87814, 0x8CC70208,
    0x90BEFFFA, 0xA4506CEB, 0xBEF9A3F7, 0xC67178F2,
};

__device__ __constant__ uint32_t I[] = {
  0x6a09e667ul,
  0xbb67ae85ul,
  0x3c6ef372ul,
  0xa54ff53aul,
  0x510e527ful,
  0x9b05688cul,
  0x1f83d9abul,
  0x5be0cd19ul,
};

//#define ASSEMBLY_SIGMA
#ifdef ASSEMBLY_SIGMA

__device__ __forceinline__ uint32_t S0(uint32_t x) {

  uint32_t y;
  asm("{\n\t" 
      " .reg .u64 r1,r2,r3;\n\t"
      " cvt.u64.u32 r1, %1;\n\t"
      " mov.u64 r2, r1;\n\t"
      " shl.b64 r2, r2,32;\n\t"
      " or.b64  r1, r1,r2;\n\t"
      " shr.b64 r3, r1, 2;\n\t"
      " mov.u64 r2, r3;\n\t"
      " shr.b64 r3, r1, 13;\n\t"
      " xor.b64 r2, r2, r3;\n\t"
      " shr.b64 r3, r1, 22;\n\t"
      " xor.b64 r2, r2, r3;\n\t"
      " cvt.u32.u64 %0,r2;\n\t"
      "}\n\t"
    : "=r"(y) : "r" (x));
  return y;

}

__device__ __forceinline__ uint32_t S1(uint32_t x) {

  uint32_t y;
  asm("{\n\t"
    " .reg .u64 r1,r2,r3;\n\t"
    " cvt.u64.u32 r1, %1;\n\t"
    " mov.u64 r2, r1;\n\t"
    " shl.b64 r2, r2,32;\n\t"
    " or.b64  r1, r1,r2;\n\t"
    " shr.b64 r3, r1, 6;\n\t"
    " mov.u64 r2, r3;\n\t"
    " shr.b64 r3, r1, 11;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " shr.b64 r3, r1, 25;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " cvt.u32.u64 %0,r2;\n\t"
    "}\n\t"
    : "=r"(y) : "r" (x));
  return y;

}

__device__ __forceinline__ uint32_t s0(uint32_t x) {

  uint32_t y;
  asm("{\n\t"
    " .reg .u64 r1,r2,r3;\n\t"
    " cvt.u64.u32 r1, %1;\n\t"
    " mov.u64 r2, r1;\n\t"
    " shl.b64 r2, r2,32;\n\t"
    " or.b64  r1, r1,r2;\n\t"
    " shr.b64 r2, r2, 35;\n\t"
    " shr.b64 r3, r1, 18;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " shr.b64 r3, r1, 7;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " cvt.u32.u64 %0,r2;\n\t"
    "}\n\t"
    : "=r"(y) : "r" (x));
  return y;

}

__device__ __forceinline__ uint32_t s1(uint32_t x) {

  uint32_t y;
  asm("{\n\t"
    " .reg .u64 r1,r2,r3;\n\t"
    " cvt.u64.u32 r1, %1;\n\t"
    " mov.u64 r2, r1;\n\t"
    " shl.b64 r2, r2,32;\n\t"
    " or.b64  r1, r1,r2;\n\t"
    " shr.b64 r2, r2, 42;\n\t"
    " shr.b64 r3, r1, 19;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " shr.b64 r3, r1, 17;\n\t"
    " xor.b64 r2, r2, r3;\n\t"
    " cvt.u32.u64 %0,r2;\n\t"
    "}\n\t"
    : "=r"(y) : "r" (x));
  return y;

}

#else

#define ROR(x,n) ((x>>n)|(x<<(32-n)))
#define S0(x) (ROR(x,2) ^ ROR(x,13) ^ ROR(x,22))
#define S1(x) (ROR(x,6) ^ ROR(x,11) ^ ROR(x,25))
#define s0(x) (ROR(x,7) ^ ROR(x,18) ^ (x >> 3))
#define s1(x) (ROR(x,17) ^ ROR(x,19) ^ (x >> 10))

#endif

//#define Maj(x,y,z) ((x&y)^(x&z)^(y&z))
//#define Ch(x,y,z)  ((x&y)^(~x&z))

// The following functions are equivalent to the above
#define Maj(x,y,z) ((x & y) | (z & (x | y)))
#define Ch(x,y,z) (z ^ (x & (y ^ z)))

// SHA-256 inner round
#define S2Round(a, b, c, d, e, f, g, h, k, w) \
    t1 = h + S1(e) + Ch(e,f,g) + k + (w); \
    t2 = S0(a) + Maj(a,b,c); \
    d += t1; \
    h = t1 + t2;

// WMIX
#define WMIX() { \
w[0] += s1(w[14]) + w[9] + s0(w[1]);\
w[1] += s1(w[15]) + w[10] + s0(w[2]);\
w[2] += s1(w[0]) + w[11] + s0(w[3]);\
w[3] += s1(w[1]) + w[12] + s0(w[4]);\
w[4] += s1(w[2]) + w[13] + s0(w[5]);\
w[5] += s1(w[3]) + w[14] + s0(w[6]);\
w[6] += s1(w[4]) + w[15] + s0(w[7]);\
w[7] += s1(w[5]) + w[0] + s0(w[8]);\
w[8] += s1(w[6]) + w[1] + s0(w[9]);\
w[9] += s1(w[7]) + w[2] + s0(w[10]);\
w[10] += s1(w[8]) + w[3] + s0(w[11]);\
w[11] += s1(w[9]) + w[4] + s0(w[12]);\
w[12] += s1(w[10]) + w[5] + s0(w[13]);\
w[13] += s1(w[11]) + w[6] + s0(w[14]);\
w[14] += s1(w[12]) + w[7] + s0(w[15]);\
w[15] += s1(w[13]) + w[8] + s0(w[0]);\
}

// ROUND
#define SHA256_RND(k) {\
S2Round(a, b, c, d, e, f, g, h, K[k], w[0]);\
S2Round(h, a, b, c, d, e, f, g, K[k + 1], w[1]);\
S2Round(g, h, a, b, c, d, e, f, K[k + 2], w[2]);\
S2Round(f, g, h, a, b, c, d, e, K[k + 3], w[3]);\
S2Round(e, f, g, h, a, b, c, d, K[k + 4], w[4]);\
S2Round(d, e, f, g, h, a, b, c, K[k + 5], w[5]);\
S2Round(c, d, e, f, g, h, a, b, K[k + 6], w[6]);\
S2Round(b, c, d, e, f, g, h, a, K[k + 7], w[7]);\
S2Round(a, b, c, d, e, f, g, h, K[k + 8], w[8]);\
S2Round(h, a, b, c, d, e, f, g, K[k + 9], w[9]);\
S2Round(g, h, a, b, c, d, e, f, K[k + 10], w[10]);\
S2Round(f, g, h, a, b, c, d, e, K[k + 11], w[11]);\
S2Round(e, f, g, h, a, b, c, d, K[k + 12], w[12]);\
S2Round(d, e, f, g, h, a, b, c, K[k + 13], w[13]);\
S2Round(c, d, e, f, g, h, a, b, K[k + 14], w[14]);\
S2Round(b, c, d, e, f, g, h, a, K[k + 15], w[15]);\
}

//#define bswap32(v) (((v) >> 24) | (((v) >> 8) & 0xff00) | (((v) << 8) & 0xff0000) | ((v) << 24))
#define bswap32(v) __byte_perm(v, 0, 0x0123)

// Initialise state
__device__ void SHA256Initialize(uint32_t s[8]) {
#pragma unroll 8
  for (int i = 0; i < 8; i++)
    s[i] = I[i];
}

#define DEF(x,y) uint32_t x = s[y]

// Perform SHA-256 transformations, process 64-byte chunks
__device__ void SHA256Transform(uint32_t s[8],uint32_t* w) {
  
  uint32_t t1;
  uint32_t t2;

  DEF(a, 0);
  DEF(b, 1);
  DEF(c, 2);
  DEF(d, 3);
  DEF(e, 4);
  DEF(f, 5);
  DEF(g, 6);
  DEF(h, 7);

  SHA256_RND(0);
  WMIX();
  SHA256_RND(16);
  WMIX();
  SHA256_RND(32);
  WMIX();
  SHA256_RND(48);

  s[0] += a;
  s[1] += b;
  s[2] += c;
  s[3] += d;
  s[4] += e;
  s[5] += f;
  s[6] += g;
  s[7] += h;

}


// ---------------------------------------------------------------------------------
// RIPEMD160
// ---------------------------------------------------------------------------------
__device__ __constant__ uint64_t ripemd160_sizedesc_32 = 32 << 3;

__device__ void RIPEMD160Initialize(uint32_t s[5]) {

  s[0] = 0x67452301ul;
  s[1] = 0xEFCDAB89ul;
  s[2] = 0x98BADCFEul;
  s[3] = 0x10325476ul;
  s[4] = 0xC3D2E1F0ul;

}

#define ROL(x,n) ((x>>(32-n))|(x<<n))
#define f1(x, y, z) (x ^ y ^ z)
#define f2(x, y, z) ((x & y) | (~x & z))
#define f3(x, y, z) ((x | ~y) ^ z)
#define f4(x, y, z) ((x & z) | (~z & y))
#define f5(x, y, z) (x ^ (y | ~z))

#define RPRound(a,b,c,d,e,f,x,k,r) \
  u = a + f + x + k; \
  a = ROL(u, r) + e; \
  c = ROL(c, 10);

#define R11(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f1(b, c, d), x, 0, r)
#define R21(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f2(b, c, d), x, 0x5A827999ul, r)
#define R31(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f3(b, c, d), x, 0x6ED9EBA1ul, r)
#define R41(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f4(b, c, d), x, 0x8F1BBCDCul, r)
#define R51(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f5(b, c, d), x, 0xA953FD4Eul, r)
#define R12(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f5(b, c, d), x, 0x50A28BE6ul, r)
#define R22(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f4(b, c, d), x, 0x5C4DD124ul, r)
#define R32(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f3(b, c, d), x, 0x6D703EF3ul, r)
#define R42(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f2(b, c, d), x, 0x7A6D76E9ul, r)
#define R52(a,b,c,d,e,x,r) RPRound(a, b, c, d, e, f1(b, c, d), x, 0, r)

/** Perform a RIPEMD-160 transformation, processing a 64-byte chunk. */
__device__ void RIPEMD160Transform(uint32_t s[5],uint32_t* w) {

  uint32_t u;
  uint32_t a1 = s[0], b1 = s[1], c1 = s[2], d1 = s[3], e1 = s[4];
  uint32_t a2 = a1, b2 = b1, c2 = c1, d2 = d1, e2 = e1;

  R11(a1, b1, c1, d1, e1, w[0], 11);
  R12(a2, b2, c2, d2, e2, w[5], 8);
  R11(e1, a1, b1, c1, d1, w[1], 14);
  R12(e2, a2, b2, c2, d2, w[14], 9);
  R11(d1, e1, a1, b1, c1, w[2], 15);
  R12(d2, e2, a2, b2, c2, w[7], 9);
  R11(c1, d1, e1, a1, b1, w[3], 12);
  R12(c2, d2, e2, a2, b2, w[0], 11);
  R11(b1, c1, d1, e1, a1, w[4], 5);
  R12(b2, c2, d2, e2, a2, w[9], 13);
  R11(a1, b1, c1, d1, e1, w[5], 8);
  R12(a2, b2, c2, d2, e2, w[2], 15);
  R11(e1, a1, b1, c1, d1, w[6], 7);
  R12(e2, a2, b2, c2, d2, w[11], 15);
  R11(d1, e1, a1, b1, c1, w[7], 9);
  R12(d2, e2, a2, b2, c2, w[4], 5);
  R11(c1, d1, e1, a1, b1, w[8], 11);
  R12(c2, d2, e2, a2, b2, w[13], 7);
  R11(b1, c1, d1, e1, a1, w[9], 13);
  R12(b2, c2, d2, e2, a2, w[6], 7);
  R11(a1, b1, c1, d1, e1, w[10], 14);
  R12(a2, b2, c2, d2, e2, w[15], 8);
  R11(e1, a1, b1, c1, d1, w[11], 15);
  R12(e2, a2, b2, c2, d2, w[8], 11);
  R11(d1, e1, a1, b1, c1, w[12], 6);
  R12(d2, e2, a2, b2, c2, w[1], 14);
  R11(c1, d1, e1, a1, b1, w[13], 7);
  R12(c2, d2, e2, a2, b2, w[10], 14);
  R11(b1, c1, d1, e1, a1, w[14], 9);
  R12(b2, c2, d2, e2, a2, w[3], 12);
  R11(a1, b1, c1, d1, e1, w[15], 8);
  R12(a2, b2, c2, d2, e2, w[12], 6);

  R21(e1, a1, b1, c1, d1, w[7], 7);
  R22(e2, a2, b2, c2, d2, w[6], 9);
  R21(d1, e1, a1, b1, c1, w[4], 6);
  R22(d2, e2, a2, b2, c2, w[11], 13);
  R21(c1, d1, e1, a1, b1, w[13], 8);
  R22(c2, d2, e2, a2, b2, w[3], 15);
  R21(b1, c1, d1, e1, a1, w[1], 13);
  R22(b2, c2, d2, e2, a2, w[7], 7);
  R21(a1, b1, c1, d1, e1, w[10], 11);
  R22(a2, b2, c2, d2, e2, w[0], 12);
  R21(e1, a1, b1, c1, d1, w[6], 9);
  R22(e2, a2, b2, c2, d2, w[13], 8);
  R21(d1, e1, a1, b1, c1, w[15], 7);
  R22(d2, e2, a2, b2, c2, w[5], 9);
  R21(c1, d1, e1, a1, b1, w[3], 15);
  R22(c2, d2, e2, a2, b2, w[10], 11);
  R21(b1, c1, d1, e1, a1, w[12], 7);
  R22(b2, c2, d2, e2, a2, w[14], 7);
  R21(a1, b1, c1, d1, e1, w[0], 12);
  R22(a2, b2, c2, d2, e2, w[15], 7);
  R21(e1, a1, b1, c1, d1, w[9], 15);
  R22(e2, a2, b2, c2, d2, w[8], 12);
  R21(d1, e1, a1, b1, c1, w[5], 9);
  R22(d2, e2, a2, b2, c2, w[12], 7);
  R21(c1, d1, e1, a1, b1, w[2], 11);
  R22(c2, d2, e2, a2, b2, w[4], 6);
  R21(b1, c1, d1, e1, a1, w[14], 7);
  R22(b2, c2, d2, e2, a2, w[9], 15);
  R21(a1, b1, c1, d1, e1, w[11], 13);
  R22(a2, b2, c2, d2, e2, w[1], 13);
  R21(e1, a1, b1, c1, d1, w[8], 12);
  R22(e2, a2, b2, c2, d2, w[2], 11);

  R31(d1, e1, a1, b1, c1, w[3], 11);
  R32(d2, e2, a2, b2, c2, w[15], 9);
  R31(c1, d1, e1, a1, b1, w[10], 13);
  R32(c2, d2, e2, a2, b2, w[5], 7);
  R31(b1, c1, d1, e1, a1, w[14], 6);
  R32(b2, c2, d2, e2, a2, w[1], 15);
  R31(a1, b1, c1, d1, e1, w[4], 7);
  R32(a2, b2, c2, d2, e2, w[3], 11);
  R31(e1, a1, b1, c1, d1, w[9], 14);
  R32(e2, a2, b2, c2, d2, w[7], 8);
  R31(d1, e1, a1, b1, c1, w[15], 9);
  R32(d2, e2, a2, b2, c2, w[14], 6);
  R31(c1, d1, e1, a1, b1, w[8], 13);
  R32(c2, d2, e2, a2, b2, w[6], 6);
  R31(b1, c1, d1, e1, a1, w[1], 15);
  R32(b2, c2, d2, e2, a2, w[9], 14);
  R31(a1, b1, c1, d1, e1, w[2], 14);
  R32(a2, b2, c2, d2, e2, w[11], 12);
  R31(e1, a1, b1, c1, d1, w[7], 8);
  R32(e2, a2, b2, c2, d2, w[8], 13);
  R31(d1, e1, a1, b1, c1, w[0], 13);
  R32(d2, e2, a2, b2, c2, w[12], 5);
  R31(c1, d1, e1, a1, b1, w[6], 6);
  R32(c2, d2, e2, a2, b2, w[2], 14);
  R31(b1, c1, d1, e1, a1, w[13], 5);
  R32(b2, c2, d2, e2, a2, w[10], 13);
  R31(a1, b1, c1, d1, e1, w[11], 12);
  R32(a2, b2, c2, d2, e2, w[0], 13);
  R31(e1, a1, b1, c1, d1, w[5], 7);
  R32(e2, a2, b2, c2, d2, w[4], 7);
  R31(d1, e1, a1, b1, c1, w[12], 5);
  R32(d2, e2, a2, b2, c2, w[13], 5);

  R41(c1, d1, e1, a1, b1, w[1], 11);
  R42(c2, d2, e2, a2, b2, w[8], 15);
  R41(b1, c1, d1, e1, a1, w[9], 12);
  R42(b2, c2, d2, e2, a2, w[6], 5);
  R41(a1, b1, c1, d1, e1, w[11], 14);
  R42(a2, b2, c2, d2, e2, w[4], 8);
  R41(e1, a1, b1, c1, d1, w[10], 15);
  R42(e2, a2, b2, c2, d2, w[1], 11);
  R41(d1, e1, a1, b1, c1, w[0], 14);
  R42(d2, e2, a2, b2, c2, w[3], 14);
  R41(c1, d1, e1, a1, b1, w[8], 15);
  R42(c2, d2, e2, a2, b2, w[11], 14);
  R41(b1, c1, d1, e1, a1, w[12], 9);
  R42(b2, c2, d2, e2, a2, w[15], 6);
  R41(a1, b1, c1, d1, e1, w[4], 8);
  R42(a2, b2, c2, d2, e2, w[0], 14);
  R41(e1, a1, b1, c1, d1, w[13], 9);
  R42(e2, a2, b2, c2, d2, w[5], 6);
  R41(d1, e1, a1, b1, c1, w[3], 14);
  R42(d2, e2, a2, b2, c2, w[12], 9);
  R41(c1, d1, e1, a1, b1, w[7], 5);
  R42(c2, d2, e2, a2, b2, w[2], 12);
  R41(b1, c1, d1, e1, a1, w[15], 6);
  R42(b2, c2, d2, e2, a2, w[13], 9);
  R41(a1, b1, c1, d1, e1, w[14], 8);
  R42(a2, b2, c2, d2, e2, w[9], 12);
  R41(e1, a1, b1, c1, d1, w[5], 6);
  R42(e2, a2, b2, c2, d2, w[7], 5);
  R41(d1, e1, a1, b1, c1, w[6], 5);
  R42(d2, e2, a2, b2, c2, w[10], 15);
  R41(c1, d1, e1, a1, b1, w[2], 12);
  R42(c2, d2, e2, a2, b2, w[14], 8);

  R51(b1, c1, d1, e1, a1, w[4], 9);
  R52(b2, c2, d2, e2, a2, w[12], 8);
  R51(a1, b1, c1, d1, e1, w[0], 15);
  R52(a2, b2, c2, d2, e2, w[15], 5);
  R51(e1, a1, b1, c1, d1, w[5], 5);
  R52(e2, a2, b2, c2, d2, w[10], 12);
  R51(d1, e1, a1, b1, c1, w[9], 11);
  R52(d2, e2, a2, b2, c2, w[4], 9);
  R51(c1, d1, e1, a1, b1, w[7], 6);
  R52(c2, d2, e2, a2, b2, w[1], 12);
  R51(b1, c1, d1, e1, a1, w[12], 8);
  R52(b2, c2, d2, e2, a2, w[5], 5);
  R51(a1, b1, c1, d1, e1, w[2], 13);
  R52(a2, b2, c2, d2, e2, w[8], 14);
  R51(e1, a1, b1, c1, d1, w[10], 12);
  R52(e2, a2, b2, c2, d2, w[7], 6);
  R51(d1, e1, a1, b1, c1, w[14], 5);
  R52(d2, e2, a2, b2, c2, w[6], 8);
  R51(c1, d1, e1, a1, b1, w[1], 12);
  R52(c2, d2, e2, a2, b2, w[2], 13);
  R51(b1, c1, d1, e1, a1, w[3], 13);
  R52(b2, c2, d2, e2, a2, w[13], 6);
  R51(a1, b1, c1, d1, e1, w[8], 14);
  R52(a2, b2, c2, d2, e2, w[14], 5);
  R51(e1, a1, b1, c1, d1, w[11], 11);
  R52(e2, a2, b2, c2, d2, w[0], 15);
  R51(d1, e1, a1, b1, c1, w[6], 8);
  R52(d2, e2, a2, b2, c2, w[3], 13);
  R51(c1, d1, e1, a1, b1, w[15], 5);
  R52(c2, d2, e2, a2, b2, w[9], 11);
  R51(b1, c1, d1, e1, a1, w[13], 6);
  R52(b2, c2, d2, e2, a2, w[11], 11);

  uint32_t t = s[0];
  s[0] = s[1] + c1 + d2;
  s[1] = s[2] + d1 + e2;
  s[2] = s[3] + e1 + a2;
  s[3] = s[4] + a1 + b2;
  s[4] = t + b1 + c2;
}

// ---------------------------------------------------------------------------------
// Key encoding
// ---------------------------------------------------------------------------------
__device__ __noinline__ void _GetHash160Comp(uint64_t *x, uint8_t isOdd, uint8_t *hash) {

  uint32_t *x32 = (uint32_t *)(x);
  uint32_t publicKeyBytes[16];
  uint32_t s[16];

  // Compressed public key
  publicKeyBytes[0] = __byte_perm(x32[7], 0x2 + isOdd, 0x4321);
  publicKeyBytes[1] = __byte_perm(x32[7], x32[6], 0x0765);
  publicKeyBytes[2] = __byte_perm(x32[6], x32[5], 0x0765);
  publicKeyBytes[3] = __byte_perm(x32[5], x32[4], 0x0765);
  publicKeyBytes[4] = __byte_perm(x32[4], x32[3], 0x0765);
  publicKeyBytes[5] = __byte_perm(x32[3], x32[2], 0x0765);
  publicKeyBytes[6] = __byte_perm(x32[2], x32[1], 0x0765);
  publicKeyBytes[7] = __byte_perm(x32[1], x32[0], 0x0765);
  publicKeyBytes[8] = __byte_perm(x32[0], 0x80, 0x0456);
  publicKeyBytes[9] = 0;
  publicKeyBytes[10] = 0;
  publicKeyBytes[11] = 0;
  publicKeyBytes[12] = 0;
  publicKeyBytes[13] = 0;
  publicKeyBytes[14] = 0;
  publicKeyBytes[15] = 0x108;

  SHA256Initialize(s);
  SHA256Transform(s, publicKeyBytes);

#pragma unroll 8
  for (int i = 0; i < 8; i++)
    s[i] = bswap32(s[i]);

  *(uint64_t *)(s + 8) = 0x80ULL;
  *(uint64_t *)(s + 10) = 0ULL;
  *(uint64_t *)(s + 12) = 0ULL;
  *(uint64_t *)(s + 14) = ripemd160_sizedesc_32;

  RIPEMD160Initialize((uint32_t *)hash);
  RIPEMD160Transform((uint32_t *)hash, s);
}

__device__ __noinline__ void _GetHash160CompSym(uint64_t* x, uint8_t* h1, uint8_t* h2) {

    uint32_t* x32 = (uint32_t*)(x);
    uint32_t publicKeyBytes[16];
    uint32_t publicKeyBytes2[16];
    uint32_t s[16];

    // Compressed public key

    // Even
    publicKeyBytes[0] = __byte_perm(x32[7], 0x2, 0x4321);
    publicKeyBytes[1] = __byte_perm(x32[7], x32[6], 0x0765);
    publicKeyBytes[2] = __byte_perm(x32[6], x32[5], 0x0765);
    publicKeyBytes[3] = __byte_perm(x32[5], x32[4], 0x0765);
    publicKeyBytes[4] = __byte_perm(x32[4], x32[3], 0x0765);
    publicKeyBytes[5] = __byte_perm(x32[3], x32[2], 0x0765);
    publicKeyBytes[6] = __byte_perm(x32[2], x32[1], 0x0765);
    publicKeyBytes[7] = __byte_perm(x32[1], x32[0], 0x0765);
    publicKeyBytes[8] = __byte_perm(x32[0], 0x80, 0x0456);
    publicKeyBytes[9] = 0;
    publicKeyBytes[10] = 0;
    publicKeyBytes[11] = 0;
    publicKeyBytes[12] = 0;
    publicKeyBytes[13] = 0;
    publicKeyBytes[14] = 0;
    publicKeyBytes[15] = 0x108;

    // Odd
    publicKeyBytes2[0] = __byte_perm(x32[7], 0x3, 0x4321);
    publicKeyBytes2[1] = publicKeyBytes[1];
    *(uint64_t*)(&publicKeyBytes2[2]) = *(uint64_t*)(&publicKeyBytes[2]);
    *(uint64_t*)(&publicKeyBytes2[4]) = *(uint64_t*)(&publicKeyBytes[4]);
    *(uint64_t*)(&publicKeyBytes2[6]) = *(uint64_t*)(&publicKeyBytes[6]);
    *(uint64_t*)(&publicKeyBytes2[8]) = *(uint64_t*)(&publicKeyBytes[8]);
    *(uint64_t*)(&publicKeyBytes2[10]) = *(uint64_t*)(&publicKeyBytes[10]);
    *(uint64_t*)(&publicKeyBytes2[12]) = *(uint64_t*)(&publicKeyBytes[12]);
    *(uint64_t*)(&publicKeyBytes2[14]) = *(uint64_t*)(&publicKeyBytes[14]);

    SHA256Initialize(s);
    SHA256Transform(s, publicKeyBytes);

#pragma unroll 8
    for (int i = 0; i < 8; i++)
        s[i] = bswap32(s[i]);

    *(uint64_t*)(s + 8) = 0x80ULL;
    *(uint64_t*)(s + 10) = 0ULL;
    *(uint64_t*)(s + 12) = 0ULL;
    *(uint64_t*)(s + 14) = ripemd160_sizedesc_32;

    RIPEMD160Initialize((uint32_t*)h1);
    RIPEMD160Transform((uint32_t*)h1, s);

    SHA256Initialize(s);
    SHA256Transform(s, publicKeyBytes2);

#pragma unroll 8
    for (int i = 0; i < 8; i++)
        s[i] = bswap32(s[i]);

    RIPEMD160Initialize((uint32_t*)h2);
    RIPEMD160Transform((uint32_t*)h2, s);
}

__device__ __noinline__ void _GetHash160(uint64_t *x, uint64_t *y, uint8_t *hash) {

  uint32_t *x32 = (uint32_t *)(x);
  uint32_t *y32 = (uint32_t *)(y);
  uint32_t publicKeyBytes[32];
  uint32_t s[16];

  // Uncompressed public key
  publicKeyBytes[0] = __byte_perm(x32[7], 0x04, 0x4321);
  publicKeyBytes[1] = __byte_perm(x32[7], x32[6], 0x0765);
  publicKeyBytes[2] = __byte_perm(x32[6], x32[5], 0x0765);
  publicKeyBytes[3] = __byte_perm(x32[5], x32[4], 0x0765);
  publicKeyBytes[4] = __byte_perm(x32[4], x32[3], 0x0765);
  publicKeyBytes[5] = __byte_perm(x32[3], x32[2], 0x0765);
  publicKeyBytes[6] = __byte_perm(x32[2], x32[1], 0x0765);
  publicKeyBytes[7] = __byte_perm(x32[1], x32[0], 0x0765);
  publicKeyBytes[8] = __byte_perm(x32[0], y32[7], 0x0765);
  publicKeyBytes[9] = __byte_perm(y32[7], y32[6], 0x0765);
  publicKeyBytes[10] = __byte_perm(y32[6], y32[5], 0x0765);
  publicKeyBytes[11] = __byte_perm(y32[5], y32[4], 0x0765);
  publicKeyBytes[12] = __byte_perm(y32[4], y32[3], 0x0765);
  publicKeyBytes[13] = __byte_perm(y32[3], y32[2], 0x0765);
  publicKeyBytes[14] = __byte_perm(y32[2], y32[1], 0x0765);
  publicKeyBytes[15] = __byte_perm(y32[1], y32[0], 0x0765);
  publicKeyBytes[16] = __byte_perm(y32[0], 0x80, 0x0456);
  publicKeyBytes[17] = 0;
  publicKeyBytes[18] = 0;
  publicKeyBytes[19] = 0;
  publicKeyBytes[20] = 0;
  publicKeyBytes[21] = 0;
  publicKeyBytes[22] = 0;
  publicKeyBytes[23] = 0;
  publicKeyBytes[24] = 0;
  publicKeyBytes[25] = 0;
  publicKeyBytes[26] = 0;
  publicKeyBytes[27] = 0;
  publicKeyBytes[28] = 0;
  publicKeyBytes[29] = 0;
  publicKeyBytes[30] = 0;
  publicKeyBytes[31] = 0x208;

  SHA256Initialize(s);
  SHA256Transform(s, publicKeyBytes);
  SHA256Transform(s, publicKeyBytes + 16);

#pragma unroll 8
  for (int i = 0; i < 8; i++)
    s[i] = bswap32(s[i]);

  *(uint64_t *)(s + 8) = 0x80ULL;
  *(uint64_t *)(s + 10) = 0ULL;
  *(uint64_t *)(s + 12) = 0ULL;
  *(uint64_t *)(s + 14) = ripemd160_sizedesc_32;

  RIPEMD160Initialize((uint32_t *)hash);
  RIPEMD160Transform((uint32_t *)hash, s);
}

__device__ __noinline__ void _GetHash160P2SHComp(uint64_t *x, uint8_t isOdd, uint8_t *hash) {

  uint32_t h[5];
  uint32_t scriptBytes[16];
  uint32_t s[16];
  _GetHash160Comp(x,isOdd,(uint8_t *)h);

  // P2SH script script
  scriptBytes[0] = __byte_perm(h[0], 0x14, 0x5401);
  scriptBytes[1] = __byte_perm(h[0], h[1], 0x2345);
  scriptBytes[2] = __byte_perm(h[1], h[2], 0x2345);
  scriptBytes[3] = __byte_perm(h[2], h[3], 0x2345);
  scriptBytes[4] = __byte_perm(h[3], h[4], 0x2345);
  scriptBytes[5] = __byte_perm(h[4], 0x80, 0x2345);
  scriptBytes[6] = 0;
  scriptBytes[7] = 0;
  scriptBytes[8] = 0;
  scriptBytes[9] = 0;
  scriptBytes[10] = 0;
  scriptBytes[11] = 0;
  scriptBytes[12] = 0;
  scriptBytes[13] = 0;
  scriptBytes[14] = 0;
  scriptBytes[15] = 0xB0;

  SHA256Initialize(s);
  SHA256Transform(s, scriptBytes);

#pragma unroll 8
  for (int i = 0; i < 8; i++)
    s[i] = bswap32(s[i]);

  *(uint64_t *)(s + 8) = 0x80ULL;
  *(uint64_t *)(s + 10) = 0ULL;
  *(uint64_t *)(s + 12) = 0ULL;
  *(uint64_t *)(s + 14) = ripemd160_sizedesc_32;

  RIPEMD160Initialize((uint32_t *)hash);
  RIPEMD160Transform((uint32_t *)hash, s);
}

__device__ __noinline__ void _GetHash160P2SHUncomp(uint64_t *x, uint64_t *y, uint8_t *hash) {

  uint32_t h[5];
  uint32_t scriptBytes[16];
  uint32_t s[16];
  _GetHash160(x, y, (uint8_t*)h);

  // P2SH script script
  scriptBytes[0] = __byte_perm(h[0], 0x14, 0x5401);
  scriptBytes[1] = __byte_perm(h[0], h[1], 0x2345);
  scriptBytes[2] = __byte_perm(h[1], h[2], 0x2345);
  scriptBytes[3] = __byte_perm(h[2], h[3], 0x2345);
  scriptBytes[4] = __byte_perm(h[3], h[4], 0x2345);
  scriptBytes[5] = __byte_perm(h[4], 0x80, 0x2345);
  scriptBytes[6] = 0;
  scriptBytes[7] = 0;
  scriptBytes[8] = 0;
  scriptBytes[9] = 0;
  scriptBytes[10] = 0;
  scriptBytes[11] = 0;
  scriptBytes[12] = 0;
  scriptBytes[13] = 0;
  scriptBytes[14] = 0;
  scriptBytes[15] = 0xB0;

  SHA256Initialize(s);
  SHA256Transform(s, scriptBytes);

#pragma unroll 8
  for (int i = 0; i < 8; i++)
    s[i] = bswap32(s[i]);

  *(uint64_t *)(s + 8) = 0x80ULL;
  *(uint64_t *)(s + 10) = 0ULL;
  *(uint64_t *)(s + 12) = 0ULL;
  *(uint64_t *)(s + 14) = ripemd160_sizedesc_32;

  RIPEMD160Initialize((uint32_t *)hash);
  RIPEMD160Transform((uint32_t *)hash, s);

}

// ---------------------------------------------------------------------------------
// Dual SHA-256 Transform (processes 2 blocks with interleaved rounds for ILP)
// ---------------------------------------------------------------------------------
__device__ void SHA256Transform2x(uint32_t s1[8], uint32_t* w1, uint32_t s2[8], uint32_t* w2) {

  uint32_t t1;
  uint32_t t2;

  uint32_t a1 = s1[0]; uint32_t b1 = s1[1]; uint32_t c1 = s1[2]; uint32_t d1 = s1[3];
  uint32_t e1 = s1[4]; uint32_t f1 = s1[5]; uint32_t g1 = s1[6]; uint32_t h1 = s1[7];

  uint32_t a2 = s2[0], b2 = s2[1], c2 = s2[2], d2 = s2[3];
  uint32_t e2 = s2[4], f2 = s2[5], g2 = s2[6], h2 = s2[7];

#define S2R_1(k, w) {\
  t1 = h1 + S1(e1) + Ch(e1,f1,g1) + K[k] + w;\
  t2 = S0(a1) + Maj(a1,b1,c1);\
  d1 += t1; h1 = t1 + t2;}
#define S2R_2(k, w) {\
  t1 = h2 + S1(e2) + Ch(e2,f2,g2) + K[k] + w;\
  t2 = S0(a2) + Maj(a2,b2,c2);\
  d2 += t1; h2 = t1 + t2;}

#define SWAP_STATE_1() { uint32_t _t = a1; a1 = h1; h1 = g1; g1 = f1; f1 = e1; e1 = d1; d1 = c1; c1 = b1; b1 = _t; }
#define SWAP_STATE_2() { uint32_t _t = a2; a2 = h2; h2 = g2; g2 = f2; f2 = e2; e2 = d2; d2 = c2; c2 = b2; b2 = _t; }

#define RND_BLOCK_1(k, off) {\
  S2R_1(k+0,  w1[off+0]);  SWAP_STATE_1();\
  S2R_1(k+1,  w1[off+1]);  SWAP_STATE_1();\
  S2R_1(k+2,  w1[off+2]);  SWAP_STATE_1();\
  S2R_1(k+3,  w1[off+3]);  SWAP_STATE_1();\
  S2R_1(k+4,  w1[off+4]);  SWAP_STATE_1();\
  S2R_1(k+5,  w1[off+5]);  SWAP_STATE_1();\
  S2R_1(k+6,  w1[off+6]);  SWAP_STATE_1();\
  S2R_1(k+7,  w1[off+7]);  SWAP_STATE_1();\
  S2R_1(k+8,  w1[off+8]);  SWAP_STATE_1();\
  S2R_1(k+9,  w1[off+9]);  SWAP_STATE_1();\
  S2R_1(k+10, w1[off+10]); SWAP_STATE_1();\
  S2R_1(k+11, w1[off+11]); SWAP_STATE_1();\
  S2R_1(k+12, w1[off+12]); SWAP_STATE_1();\
  S2R_1(k+13, w1[off+13]); SWAP_STATE_1();\
  S2R_1(k+14, w1[off+14]); SWAP_STATE_1();\
  S2R_1(k+15, w1[off+15]); SWAP_STATE_1();}

#define RND_BLOCK_2(k, off) {\
  S2R_2(k+0,  w2[off+0]);  SWAP_STATE_2();\
  S2R_2(k+1,  w2[off+1]);  SWAP_STATE_2();\
  S2R_2(k+2,  w2[off+2]);  SWAP_STATE_2();\
  S2R_2(k+3,  w2[off+3]);  SWAP_STATE_2();\
  S2R_2(k+4,  w2[off+4]);  SWAP_STATE_2();\
  S2R_2(k+5,  w2[off+5]);  SWAP_STATE_2();\
  S2R_2(k+6,  w2[off+6]);  SWAP_STATE_2();\
  S2R_2(k+7,  w2[off+7]);  SWAP_STATE_2();\
  S2R_2(k+8,  w2[off+8]);  SWAP_STATE_2();\
  S2R_2(k+9,  w2[off+9]);  SWAP_STATE_2();\
  S2R_2(k+10, w2[off+10]); SWAP_STATE_2();\
  S2R_2(k+11, w2[off+11]); SWAP_STATE_2();\
  S2R_2(k+12, w2[off+12]); SWAP_STATE_2();\
  S2R_2(k+13, w2[off+13]); SWAP_STATE_2();\
  S2R_2(k+14, w2[off+14]); SWAP_STATE_2();\
  S2R_2(k+15, w2[off+15]); SWAP_STATE_2();}

  // Block 0: rounds 0-15 for key1, then key2
  RND_BLOCK_1(0, 0);
  RND_BLOCK_2(0, 0);

  // WMIX for key1
  w1[0] += s1(w1[14]) + w1[9] + s0(w1[1]);
  w1[1] += s1(w1[15]) + w1[10] + s0(w1[2]);
  w1[2] += s1(w1[0]) + w1[11] + s0(w1[3]);
  w1[3] += s1(w1[1]) + w1[12] + s0(w1[4]);
  w1[4] += s1(w1[2]) + w1[13] + s0(w1[5]);
  w1[5] += s1(w1[3]) + w1[14] + s0(w1[6]);
  w1[6] += s1(w1[4]) + w1[15] + s0(w1[7]);
  w1[7] += s1(w1[5]) + w1[0] + s0(w1[8]);
  w1[8] += s1(w1[6]) + w1[1] + s0(w1[9]);
  w1[9] += s1(w1[7]) + w1[2] + s0(w1[10]);
  w1[10] += s1(w1[8]) + w1[3] + s0(w1[11]);
  w1[11] += s1(w1[9]) + w1[4] + s0(w1[12]);
  w1[12] += s1(w1[10]) + w1[5] + s0(w1[13]);
  w1[13] += s1(w1[11]) + w1[6] + s0(w1[14]);
  w1[14] += s1(w1[12]) + w1[7] + s0(w1[15]);
  w1[15] += s1(w1[13]) + w1[8] + s0(w1[0]);

  // WMIX for key2
  w2[0] += s1(w2[14]) + w2[9] + s0(w2[1]);
  w2[1] += s1(w2[15]) + w2[10] + s0(w2[2]);
  w2[2] += s1(w2[0]) + w2[11] + s0(w2[3]);
  w2[3] += s1(w2[1]) + w2[12] + s0(w2[4]);
  w2[4] += s1(w2[2]) + w2[13] + s0(w2[5]);
  w2[5] += s1(w2[3]) + w2[14] + s0(w2[6]);
  w2[6] += s1(w2[4]) + w2[15] + s0(w2[7]);
  w2[7] += s1(w2[5]) + w2[0] + s0(w2[8]);
  w2[8] += s1(w2[6]) + w2[1] + s0(w2[9]);
  w2[9] += s1(w2[7]) + w2[2] + s0(w2[10]);
  w2[10] += s1(w2[8]) + w2[3] + s0(w2[11]);
  w2[11] += s1(w2[9]) + w2[4] + s0(w2[12]);
  w2[12] += s1(w2[10]) + w2[5] + s0(w2[13]);
  w2[13] += s1(w2[11]) + w2[6] + s0(w2[14]);
  w2[14] += s1(w2[12]) + w2[7] + s0(w2[15]);
  w2[15] += s1(w2[13]) + w2[8] + s0(w2[0]);

  // Block 1: rounds 16-31
  RND_BLOCK_1(16, 0);
  RND_BLOCK_2(16, 0);

  // WMIX for key1 (w[16..31])
  w1[0] += s1(w1[14]) + w1[9] + s0(w1[1]);
  w1[1] += s1(w1[15]) + w1[10] + s0(w1[2]);
  w1[2] += s1(w1[0]) + w1[11] + s0(w1[3]);
  w1[3] += s1(w1[1]) + w1[12] + s0(w1[4]);
  w1[4] += s1(w1[2]) + w1[13] + s0(w1[5]);
  w1[5] += s1(w1[3]) + w1[14] + s0(w1[6]);
  w1[6] += s1(w1[4]) + w1[15] + s0(w1[7]);
  w1[7] += s1(w1[5]) + w1[0] + s0(w1[8]);
  w1[8] += s1(w1[6]) + w1[1] + s0(w1[9]);
  w1[9] += s1(w1[7]) + w1[2] + s0(w1[10]);
  w1[10] += s1(w1[8]) + w1[3] + s0(w1[11]);
  w1[11] += s1(w1[9]) + w1[4] + s0(w1[12]);
  w1[12] += s1(w1[10]) + w1[5] + s0(w1[13]);
  w1[13] += s1(w1[11]) + w1[6] + s0(w1[14]);
  w1[14] += s1(w1[12]) + w1[7] + s0(w1[15]);
  w1[15] += s1(w1[13]) + w1[8] + s0(w1[0]);

  // WMIX for key2
  w2[0] += s1(w2[14]) + w2[9] + s0(w2[1]);
  w2[1] += s1(w2[15]) + w2[10] + s0(w2[2]);
  w2[2] += s1(w2[0]) + w2[11] + s0(w2[3]);
  w2[3] += s1(w2[1]) + w2[12] + s0(w2[4]);
  w2[4] += s1(w2[2]) + w2[13] + s0(w2[5]);
  w2[5] += s1(w2[3]) + w2[14] + s0(w2[6]);
  w2[6] += s1(w2[4]) + w2[15] + s0(w2[7]);
  w2[7] += s1(w2[5]) + w2[0] + s0(w2[8]);
  w2[8] += s1(w2[6]) + w2[1] + s0(w2[9]);
  w2[9] += s1(w2[7]) + w2[2] + s0(w2[10]);
  w2[10] += s1(w2[8]) + w2[3] + s0(w2[11]);
  w2[11] += s1(w2[9]) + w2[4] + s0(w2[12]);
  w2[12] += s1(w2[10]) + w2[5] + s0(w2[13]);
  w2[13] += s1(w2[11]) + w2[6] + s0(w2[14]);
  w2[14] += s1(w2[12]) + w2[7] + s0(w2[15]);
  w2[15] += s1(w2[13]) + w2[8] + s0(w2[0]);

  // Block 2: rounds 32-47
  RND_BLOCK_1(32, 0);
  RND_BLOCK_2(32, 0);

  // WMIX for key1 (w[32..47])
  w1[0] += s1(w1[14]) + w1[9] + s0(w1[1]);
  w1[1] += s1(w1[15]) + w1[10] + s0(w1[2]);
  w1[2] += s1(w1[0]) + w1[11] + s0(w1[3]);
  w1[3] += s1(w1[1]) + w1[12] + s0(w1[4]);
  w1[4] += s1(w1[2]) + w1[13] + s0(w1[5]);
  w1[5] += s1(w1[3]) + w1[14] + s0(w1[6]);
  w1[6] += s1(w1[4]) + w1[15] + s0(w1[7]);
  w1[7] += s1(w1[5]) + w1[0] + s0(w1[8]);
  w1[8] += s1(w1[6]) + w1[1] + s0(w1[9]);
  w1[9] += s1(w1[7]) + w1[2] + s0(w1[10]);
  w1[10] += s1(w1[8]) + w1[3] + s0(w1[11]);
  w1[11] += s1(w1[9]) + w1[4] + s0(w1[12]);
  w1[12] += s1(w1[10]) + w1[5] + s0(w1[13]);
  w1[13] += s1(w1[11]) + w1[6] + s0(w1[14]);
  w1[14] += s1(w1[12]) + w1[7] + s0(w1[15]);
  w1[15] += s1(w1[13]) + w1[8] + s0(w1[0]);

  // WMIX for key2
  w2[0] += s1(w2[14]) + w2[9] + s0(w2[1]);
  w2[1] += s1(w2[15]) + w2[10] + s0(w2[2]);
  w2[2] += s1(w2[0]) + w2[11] + s0(w2[3]);
  w2[3] += s1(w2[1]) + w2[12] + s0(w2[4]);
  w2[4] += s1(w2[2]) + w2[13] + s0(w2[5]);
  w2[5] += s1(w2[3]) + w2[14] + s0(w2[6]);
  w2[6] += s1(w2[4]) + w2[15] + s0(w2[7]);
  w2[7] += s1(w2[5]) + w2[0] + s0(w2[8]);
  w2[8] += s1(w2[6]) + w2[1] + s0(w2[9]);
  w2[9] += s1(w2[7]) + w2[2] + s0(w2[10]);
  w2[10] += s1(w2[8]) + w2[3] + s0(w2[11]);
  w2[11] += s1(w2[9]) + w2[4] + s0(w2[12]);
  w2[12] += s1(w2[10]) + w2[5] + s0(w2[13]);
  w2[13] += s1(w2[11]) + w2[6] + s0(w2[14]);
  w2[14] += s1(w2[12]) + w2[7] + s0(w2[15]);
  w2[15] += s1(w2[13]) + w2[8] + s0(w2[0]);

  // Block 3: rounds 48-63
  RND_BLOCK_1(48, 0);
  RND_BLOCK_2(48, 0);

  // Accumulate result (NO SWAP needed - state is already in correct position after 64 rounds)
  s1[0] += a1; s1[1] += b1; s1[2] += c1; s1[3] += d1;
  s1[4] += e1; s1[5] += f1; s1[6] += g1; s1[7] += h1;

  s2[0] += a2; s2[1] += b2; s2[2] += c2; s2[3] += d2;
  s2[4] += e2; s2[5] += f2; s2[6] += g2; s2[7] += h2;

#undef S2R_1
#undef S2R_2
#undef SWAP_STATE_1
#undef SWAP_STATE_2
#undef RND_BLOCK_1
#undef RND_BLOCK_2
}

// ---------------------------------------------------------------------------------
// Dual RIPEMD-160 Transform (processes 2 blocks with interleaved rounds for ILP)
// ---------------------------------------------------------------------------------
__device__ void RIPEMD160Transform2x(uint32_t s1[5], uint32_t* w1, uint32_t s2[5], uint32_t* w2) {

  uint32_t u;

  // Key1 chains
  uint32_t a1 = s1[0], b1 = s1[1], c1 = s1[2], d1 = s1[3], e1 = s1[4];
  uint32_t a2 = a1, b2 = b1, c2 = c1, d2 = d1, e2 = e1;
  // Key2 chains
  uint32_t a3 = s2[0], b3 = s2[1], c3 = s2[2], d3 = s2[3], e3 = s2[4];
  uint32_t a4 = a3, b4 = b3, c4 = c3, d4 = d3, e4 = e3;

  // 4-way interleave: k1c1, k2c1, k1c2, k2c2

  // Round 1 (0-15)
  R11(a1, b1, c1, d1, e1, w1[0], 11);
  R11(a3, b3, c3, d3, e3, w2[0], 11);
  R12(a2, b2, c2, d2, e2, w1[5], 8);
  R12(a4, b4, c4, d4, e4, w2[5], 8);
  R11(e1, a1, b1, c1, d1, w1[1], 14);
  R11(e3, a3, b3, c3, d3, w2[1], 14);
  R12(e2, a2, b2, c2, d2, w1[14], 9);
  R12(e4, a4, b4, c4, d4, w2[14], 9);
  R11(d1, e1, a1, b1, c1, w1[2], 15);
  R11(d3, e3, a3, b3, c3, w2[2], 15);
  R12(d2, e2, a2, b2, c2, w1[7], 9);
  R12(d4, e4, a4, b4, c4, w2[7], 9);
  R11(c1, d1, e1, a1, b1, w1[3], 12);
  R11(c3, d3, e3, a3, b3, w2[3], 12);
  R12(c2, d2, e2, a2, b2, w1[0], 11);
  R12(c4, d4, e4, a4, b4, w2[0], 11);
  R11(b1, c1, d1, e1, a1, w1[4], 5);
  R11(b3, c3, d3, e3, a3, w2[4], 5);
  R12(b2, c2, d2, e2, a2, w1[9], 13);
  R12(b4, c4, d4, e4, a4, w2[9], 13);
  R11(a1, b1, c1, d1, e1, w1[5], 8);
  R11(a3, b3, c3, d3, e3, w2[5], 8);
  R12(a2, b2, c2, d2, e2, w1[2], 15);
  R12(a4, b4, c4, d4, e4, w2[2], 15);
  R11(e1, a1, b1, c1, d1, w1[6], 7);
  R11(e3, a3, b3, c3, d3, w2[6], 7);
  R12(e2, a2, b2, c2, d2, w1[11], 15);
  R12(e4, a4, b4, c4, d4, w2[11], 15);
  R11(d1, e1, a1, b1, c1, w1[7], 9);
  R11(d3, e3, a3, b3, c3, w2[7], 9);
  R12(d2, e2, a2, b2, c2, w1[4], 5);
  R12(d4, e4, a4, b4, c4, w2[4], 5);
  R11(c1, d1, e1, a1, b1, w1[8], 11);
  R11(c3, d3, e3, a3, b3, w2[8], 11);
  R12(c2, d2, e2, a2, b2, w1[13], 7);
  R12(c4, d4, e4, a4, b4, w2[13], 7);
  R11(b1, c1, d1, e1, a1, w1[9], 13);
  R11(b3, c3, d3, e3, a3, w2[9], 13);
  R12(b2, c2, d2, e2, a2, w1[6], 7);
  R12(b4, c4, d4, e4, a4, w2[6], 7);
  R11(a1, b1, c1, d1, e1, w1[10], 14);
  R11(a3, b3, c3, d3, e3, w2[10], 14);
  R12(a2, b2, c2, d2, e2, w1[15], 8);
  R12(a4, b4, c4, d4, e4, w2[15], 8);
  R11(e1, a1, b1, c1, d1, w1[11], 15);
  R11(e3, a3, b3, c3, d3, w2[11], 15);
  R12(e2, a2, b2, c2, d2, w1[8], 11);
  R12(e4, a4, b4, c4, d4, w2[8], 11);
  R11(d1, e1, a1, b1, c1, w1[12], 6);
  R11(d3, e3, a3, b3, c3, w2[12], 6);
  R12(d2, e2, a2, b2, c2, w1[1], 14);
  R12(d4, e4, a4, b4, c4, w2[1], 14);
  R11(c1, d1, e1, a1, b1, w1[13], 7);
  R11(c3, d3, e3, a3, b3, w2[13], 7);
  R12(c2, d2, e2, a2, b2, w1[10], 14);
  R12(c4, d4, e4, a4, b4, w2[10], 14);
  R11(b1, c1, d1, e1, a1, w1[14], 9);
  R11(b3, c3, d3, e3, a3, w2[14], 9);
  R12(b2, c2, d2, e2, a2, w1[3], 12);
  R12(b4, c4, d4, e4, a4, w2[3], 12);
  R11(a1, b1, c1, d1, e1, w1[15], 8);
  R11(a3, b3, c3, d3, e3, w2[15], 8);
  R12(a2, b2, c2, d2, e2, w1[12], 6);
  R12(a4, b4, c4, d4, e4, w2[12], 6);

  // Round 2 (16-31)
  R21(e1, a1, b1, c1, d1, w1[7], 7);
  R21(e3, a3, b3, c3, d3, w2[7], 7);
  R22(e2, a2, b2, c2, d2, w1[6], 9);
  R22(e4, a4, b4, c4, d4, w2[6], 9);
  R21(d1, e1, a1, b1, c1, w1[4], 6);
  R21(d3, e3, a3, b3, c3, w2[4], 6);
  R22(d2, e2, a2, b2, c2, w1[11], 13);
  R22(d4, e4, a4, b4, c4, w2[11], 13);
  R21(c1, d1, e1, a1, b1, w1[13], 8);
  R21(c3, d3, e3, a3, b3, w2[13], 8);
  R22(c2, d2, e2, a2, b2, w1[3], 15);
  R22(c4, d4, e4, a4, b4, w2[3], 15);
  R21(b1, c1, d1, e1, a1, w1[1], 13);
  R21(b3, c3, d3, e3, a3, w2[1], 13);
  R22(b2, c2, d2, e2, a2, w1[7], 7);
  R22(b4, c4, d4, e4, a4, w2[7], 7);
  R21(a1, b1, c1, d1, e1, w1[10], 11);
  R21(a3, b3, c3, d3, e3, w2[10], 11);
  R22(a2, b2, c2, d2, e2, w1[0], 12);
  R22(a4, b4, c4, d4, e4, w2[0], 12);
  R21(e1, a1, b1, c1, d1, w1[6], 9);
  R21(e3, a3, b3, c3, d3, w2[6], 9);
  R22(e2, a2, b2, c2, d2, w1[13], 8);
  R22(e4, a4, b4, c4, d4, w2[13], 8);
  R21(d1, e1, a1, b1, c1, w1[15], 7);
  R21(d3, e3, a3, b3, c3, w2[15], 7);
  R22(d2, e2, a2, b2, c2, w1[5], 9);
  R22(d4, e4, a4, b4, c4, w2[5], 9);
  R21(c1, d1, e1, a1, b1, w1[3], 15);
  R21(c3, d3, e3, a3, b3, w2[3], 15);
  R22(c2, d2, e2, a2, b2, w1[10], 11);
  R22(c4, d4, e4, a4, b4, w2[10], 11);
  R21(b1, c1, d1, e1, a1, w1[12], 7);
  R21(b3, c3, d3, e3, a3, w2[12], 7);
  R22(b2, c2, d2, e2, a2, w1[14], 7);
  R22(b4, c4, d4, e4, a4, w2[14], 7);
  R21(a1, b1, c1, d1, e1, w1[0], 12);
  R21(a3, b3, c3, d3, e3, w2[0], 12);
  R22(a2, b2, c2, d2, e2, w1[15], 7);
  R22(a4, b4, c4, d4, e4, w2[15], 7);
  R21(e1, a1, b1, c1, d1, w1[9], 15);
  R21(e3, a3, b3, c3, d3, w2[9], 15);
  R22(e2, a2, b2, c2, d2, w1[8], 12);
  R22(e4, a4, b4, c4, d4, w2[8], 12);
  R21(d1, e1, a1, b1, c1, w1[5], 9);
  R21(d3, e3, a3, b3, c3, w2[5], 9);
  R22(d2, e2, a2, b2, c2, w1[12], 7);
  R22(d4, e4, a4, b4, c4, w2[12], 7);
  R21(c1, d1, e1, a1, b1, w1[2], 11);
  R21(c3, d3, e3, a3, b3, w2[2], 11);
  R22(c2, d2, e2, a2, b2, w1[4], 6);
  R22(c4, d4, e4, a4, b4, w2[4], 6);
  R21(b1, c1, d1, e1, a1, w1[14], 7);
  R21(b3, c3, d3, e3, a3, w2[14], 7);
  R22(b2, c2, d2, e2, a2, w1[9], 15);
  R22(b4, c4, d4, e4, a4, w2[9], 15);
  R21(a1, b1, c1, d1, e1, w1[11], 13);
  R21(a3, b3, c3, d3, e3, w2[11], 13);
  R22(a2, b2, c2, d2, e2, w1[1], 13);
  R22(a4, b4, c4, d4, e4, w2[1], 13);
  R21(e1, a1, b1, c1, d1, w1[8], 12);
  R21(e3, a3, b3, c3, d3, w2[8], 12);
  R22(e2, a2, b2, c2, d2, w1[2], 11);
  R22(e4, a4, b4, c4, d4, w2[2], 11);

  // Round 3 (32-47)
  R31(d1, e1, a1, b1, c1, w1[3], 11);
  R31(d3, e3, a3, b3, c3, w2[3], 11);
  R32(d2, e2, a2, b2, c2, w1[15], 9);
  R32(d4, e4, a4, b4, c4, w2[15], 9);
  R31(c1, d1, e1, a1, b1, w1[10], 13);
  R31(c3, d3, e3, a3, b3, w2[10], 13);
  R32(c2, d2, e2, a2, b2, w1[5], 7);
  R32(c4, d4, e4, a4, b4, w2[5], 7);
  R31(b1, c1, d1, e1, a1, w1[14], 6);
  R31(b3, c3, d3, e3, a3, w2[14], 6);
  R32(b2, c2, d2, e2, a2, w1[1], 15);
  R32(b4, c4, d4, e4, a4, w2[1], 15);
  R31(a1, b1, c1, d1, e1, w1[4], 7);
  R31(a3, b3, c3, d3, e3, w2[4], 7);
  R32(a2, b2, c2, d2, e2, w1[3], 11);
  R32(a4, b4, c4, d4, e4, w2[3], 11);
  R31(e1, a1, b1, c1, d1, w1[9], 14);
  R31(e3, a3, b3, c3, d3, w2[9], 14);
  R32(e2, a2, b2, c2, d2, w1[7], 8);
  R32(e4, a4, b4, c4, d4, w2[7], 8);
  R31(d1, e1, a1, b1, c1, w1[15], 9);
  R31(d3, e3, a3, b3, c3, w2[15], 9);
  R32(d2, e2, a2, b2, c2, w1[14], 6);
  R32(d4, e4, a4, b4, c4, w2[14], 6);
  R31(c1, d1, e1, a1, b1, w1[8], 13);
  R31(c3, d3, e3, a3, b3, w2[8], 13);
  R32(c2, d2, e2, a2, b2, w1[6], 6);
  R32(c4, d4, e4, a4, b4, w2[6], 6);
  R31(b1, c1, d1, e1, a1, w1[1], 15);
  R31(b3, c3, d3, e3, a3, w2[1], 15);
  R32(b2, c2, d2, e2, a2, w1[9], 14);
  R32(b4, c4, d4, e4, a4, w2[9], 14);
  R31(a1, b1, c1, d1, e1, w1[2], 14);
  R31(a3, b3, c3, d3, e3, w2[2], 14);
  R32(a2, b2, c2, d2, e2, w1[11], 12);
  R32(a4, b4, c4, d4, e4, w2[11], 12);
  R31(e1, a1, b1, c1, d1, w1[7], 8);
  R31(e3, a3, b3, c3, d3, w2[7], 8);
  R32(e2, a2, b2, c2, d2, w1[8], 13);
  R32(e4, a4, b4, c4, d4, w2[8], 13);
  R31(d1, e1, a1, b1, c1, w1[0], 13);
  R31(d3, e3, a3, b3, c3, w2[0], 13);
  R32(d2, e2, a2, b2, c2, w1[12], 5);
  R32(d4, e4, a4, b4, c4, w2[12], 5);
  R31(c1, d1, e1, a1, b1, w1[6], 6);
  R31(c3, d3, e3, a3, b3, w2[6], 6);
  R32(c2, d2, e2, a2, b2, w1[2], 14);
  R32(c4, d4, e4, a4, b4, w2[2], 14);
  R31(b1, c1, d1, e1, a1, w1[13], 5);
  R31(b3, c3, d3, e3, a3, w2[13], 5);
  R32(b2, c2, d2, e2, a2, w1[10], 13);
  R32(b4, c4, d4, e4, a4, w2[10], 13);
  R31(a1, b1, c1, d1, e1, w1[11], 12);
  R31(a3, b3, c3, d3, e3, w2[11], 12);
  R32(a2, b2, c2, d2, e2, w1[0], 13);
  R32(a4, b4, c4, d4, e4, w2[0], 13);
  R31(e1, a1, b1, c1, d1, w1[5], 7);
  R31(e3, a3, b3, c3, d3, w2[5], 7);
  R32(e2, a2, b2, c2, d2, w1[4], 7);
  R32(e4, a4, b4, c4, d4, w2[4], 7);
  R31(d1, e1, a1, b1, c1, w1[12], 5);
  R31(d3, e3, a3, b3, c3, w2[12], 5);
  R32(d2, e2, a2, b2, c2, w1[13], 5);
  R32(d4, e4, a4, b4, c4, w2[13], 5);

  // Round 4 (48-63)
  R41(c1, d1, e1, a1, b1, w1[1], 11);
  R41(c3, d3, e3, a3, b3, w2[1], 11);
  R42(c2, d2, e2, a2, b2, w1[8], 15);
  R42(c4, d4, e4, a4, b4, w2[8], 15);
  R41(b1, c1, d1, e1, a1, w1[9], 12);
  R41(b3, c3, d3, e3, a3, w2[9], 12);
  R42(b2, c2, d2, e2, a2, w1[6], 5);
  R42(b4, c4, d4, e4, a4, w2[6], 5);
  R41(a1, b1, c1, d1, e1, w1[11], 14);
  R41(a3, b3, c3, d3, e3, w2[11], 14);
  R42(a2, b2, c2, d2, e2, w1[4], 8);
  R42(a4, b4, c4, d4, e4, w2[4], 8);
  R41(e1, a1, b1, c1, d1, w1[10], 15);
  R41(e3, a3, b3, c3, d3, w2[10], 15);
  R42(e2, a2, b2, c2, d2, w1[1], 11);
  R42(e4, a4, b4, c4, d4, w2[1], 11);
  R41(d1, e1, a1, b1, c1, w1[0], 14);
  R41(d3, e3, a3, b3, c3, w2[0], 14);
  R42(d2, e2, a2, b2, c2, w1[3], 14);
  R42(d4, e4, a4, b4, c4, w2[3], 14);
  R41(c1, d1, e1, a1, b1, w1[8], 15);
  R41(c3, d3, e3, a3, b3, w2[8], 15);
  R42(c2, d2, e2, a2, b2, w1[11], 14);
  R42(c4, d4, e4, a4, b4, w2[11], 14);
  R41(b1, c1, d1, e1, a1, w1[12], 9);
  R41(b3, c3, d3, e3, a3, w2[12], 9);
  R42(b2, c2, d2, e2, a2, w1[15], 6);
  R42(b4, c4, d4, e4, a4, w2[15], 6);
  R41(a1, b1, c1, d1, e1, w1[4], 8);
  R41(a3, b3, c3, d3, e3, w2[4], 8);
  R42(a2, b2, c2, d2, e2, w1[0], 14);
  R42(a4, b4, c4, d4, e4, w2[0], 14);
  R41(e1, a1, b1, c1, d1, w1[13], 9);
  R41(e3, a3, b3, c3, d3, w2[13], 9);
  R42(e2, a2, b2, c2, d2, w1[5], 6);
  R42(e4, a4, b4, c4, d4, w2[5], 6);
  R41(d1, e1, a1, b1, c1, w1[3], 14);
  R41(d3, e3, a3, b3, c3, w2[3], 14);
  R42(d2, e2, a2, b2, c2, w1[12], 9);
  R42(d4, e4, a4, b4, c4, w2[12], 9);
  R41(c1, d1, e1, a1, b1, w1[7], 5);
  R41(c3, d3, e3, a3, b3, w2[7], 5);
  R42(c2, d2, e2, a2, b2, w1[2], 12);
  R42(c4, d4, e4, a4, b4, w2[2], 12);
  R41(b1, c1, d1, e1, a1, w1[15], 6);
  R41(b3, c3, d3, e3, a3, w2[15], 6);
  R42(b2, c2, d2, e2, a2, w1[13], 9);
  R42(b4, c4, d4, e4, a4, w2[13], 9);
  R41(a1, b1, c1, d1, e1, w1[14], 8);
  R41(a3, b3, c3, d3, e3, w2[14], 8);
  R42(a2, b2, c2, d2, e2, w1[9], 12);
  R42(a4, b4, c4, d4, e4, w2[9], 12);
  R41(e1, a1, b1, c1, d1, w1[5], 6);
  R41(e3, a3, b3, c3, d3, w2[5], 6);
  R42(e2, a2, b2, c2, d2, w1[7], 5);
  R42(e4, a4, b4, c4, d4, w2[7], 5);
  R41(d1, e1, a1, b1, c1, w1[6], 5);
  R41(d3, e3, a3, b3, c3, w2[6], 5);
  R42(d2, e2, a2, b2, c2, w1[10], 15);
  R42(d4, e4, a4, b4, c4, w2[10], 15);
  R41(c1, d1, e1, a1, b1, w1[2], 12);
  R41(c3, d3, e3, a3, b3, w2[2], 12);
  R42(c2, d2, e2, a2, b2, w1[14], 8);
  R42(c4, d4, e4, a4, b4, w2[14], 8);

  // Round 5 (64-79)
  R51(b1, c1, d1, e1, a1, w1[4], 9);
  R51(b3, c3, d3, e3, a3, w2[4], 9);
  R52(b2, c2, d2, e2, a2, w1[12], 8);
  R52(b4, c4, d4, e4, a4, w2[12], 8);
  R51(a1, b1, c1, d1, e1, w1[0], 15);
  R51(a3, b3, c3, d3, e3, w2[0], 15);
  R52(a2, b2, c2, d2, e2, w1[15], 5);
  R52(a4, b4, c4, d4, e4, w2[15], 5);
  R51(e1, a1, b1, c1, d1, w1[5], 5);
  R51(e3, a3, b3, c3, d3, w2[5], 5);
  R52(e2, a2, b2, c2, d2, w1[10], 12);
  R52(e4, a4, b4, c4, d4, w2[10], 12);
  R51(d1, e1, a1, b1, c1, w1[9], 11);
  R51(d3, e3, a3, b3, c3, w2[9], 11);
  R52(d2, e2, a2, b2, c2, w1[4], 9);
  R52(d4, e4, a4, b4, c4, w2[4], 9);
  R51(c1, d1, e1, a1, b1, w1[7], 6);
  R51(c3, d3, e3, a3, b3, w2[7], 6);
  R52(c2, d2, e2, a2, b2, w1[1], 12);
  R52(c4, d4, e4, a4, b4, w2[1], 12);
  R51(b1, c1, d1, e1, a1, w1[12], 8);
  R51(b3, c3, d3, e3, a3, w2[12], 8);
  R52(b2, c2, d2, e2, a2, w1[5], 5);
  R52(b4, c4, d4, e4, a4, w2[5], 5);
  R51(a1, b1, c1, d1, e1, w1[2], 13);
  R51(a3, b3, c3, d3, e3, w2[2], 13);
  R52(a2, b2, c2, d2, e2, w1[8], 14);
  R52(a4, b4, c4, d4, e4, w2[8], 14);
  R51(e1, a1, b1, c1, d1, w1[10], 12);
  R51(e3, a3, b3, c3, d3, w2[10], 12);
  R52(e2, a2, b2, c2, d2, w1[7], 6);
  R52(e4, a4, b4, c4, d4, w2[7], 6);
  R51(d1, e1, a1, b1, c1, w1[14], 5);
  R51(d3, e3, a3, b3, c3, w2[14], 5);
  R52(d2, e2, a2, b2, c2, w1[6], 8);
  R52(d4, e4, a4, b4, c4, w2[6], 8);
  R51(c1, d1, e1, a1, b1, w1[1], 12);
  R51(c3, d3, e3, a3, b3, w2[1], 12);
  R52(c2, d2, e2, a2, b2, w1[2], 13);
  R52(c4, d4, e4, a4, b4, w2[2], 13);
  R51(b1, c1, d1, e1, a1, w1[3], 13);
  R51(b3, c3, d3, e3, a3, w2[3], 13);
  R52(b2, c2, d2, e2, a2, w1[13], 6);
  R52(b4, c4, d4, e4, a4, w2[13], 6);
  R51(a1, b1, c1, d1, e1, w1[8], 14);
  R51(a3, b3, c3, d3, e3, w2[8], 14);
  R52(a2, b2, c2, d2, e2, w1[14], 5);
  R52(a4, b4, c4, d4, e4, w2[14], 5);
  R51(e1, a1, b1, c1, d1, w1[11], 11);
  R51(e3, a3, b3, c3, d3, w2[11], 11);
  R52(e2, a2, b2, c2, d2, w1[0], 15);
  R52(e4, a4, b4, c4, d4, w2[0], 15);
  R51(d1, e1, a1, b1, c1, w1[6], 8);
  R51(d3, e3, a3, b3, c3, w2[6], 8);
  R52(d2, e2, a2, b2, c2, w1[3], 13);
  R52(d4, e4, a4, b4, c4, w2[3], 13);
  R51(c1, d1, e1, a1, b1, w1[15], 5);
  R51(c3, d3, e3, a3, b3, w2[15], 5);
  R52(c2, d2, e2, a2, b2, w1[9], 11);
  R52(c4, d4, e4, a4, b4, w2[9], 11);
  R51(b1, c1, d1, e1, a1, w1[13], 6);
  R51(b3, c3, d3, e3, a3, w2[13], 6);
  R52(b2, c2, d2, e2, a2, w1[11], 11);
  R52(b4, c4, d4, e4, a4, w2[11], 11);

  uint32_t t;

  // Accumulate for key1
  t = s1[0]; s1[0] = s1[1] + c1 + d2;
  s1[1] = s1[2] + d1 + e2;
  s1[2] = s1[3] + e1 + a2;
  s1[3] = s1[4] + a1 + b2;
  s1[4] = t + b1 + c2;

  // Accumulate for key2
  t = s2[0]; s2[0] = s2[1] + c3 + d4;
  s2[1] = s2[2] + d3 + e4;
  s2[2] = s2[3] + e3 + a4;
  s2[3] = s2[4] + a3 + b4;
  s2[4] = t + b3 + c4;
}

// ---------------------------------------------------------------------------------
// Compressed public key -> 2x Hash160 (processes 2 keys with interleaved ILP)
// ---------------------------------------------------------------------------------
__device__ __noinline__ void _GetHash160Comp2x(
    uint64_t *x1, uint8_t isOdd1,
    uint64_t *x2, uint8_t isOdd2,
    uint8_t *hash1, uint8_t *hash2) {

  uint32_t *x32_1 = (uint32_t *)(x1);
  uint32_t *x32_2 = (uint32_t *)(x2);
  uint32_t pub1[32], pub2[32];
  uint32_t s1[16], s2[16];

  // ---- KEY1 compressed encoding ----
  pub1[0] = __byte_perm(x32_1[7], 0x2 + isOdd1, 0x4321);
  pub1[1] = __byte_perm(x32_1[7], x32_1[6], 0x0765);
  pub1[2] = __byte_perm(x32_1[6], x32_1[5], 0x0765);
  pub1[3] = __byte_perm(x32_1[5], x32_1[4], 0x0765);
  pub1[4] = __byte_perm(x32_1[4], x32_1[3], 0x0765);
  pub1[5] = __byte_perm(x32_1[3], x32_1[2], 0x0765);
  pub1[6] = __byte_perm(x32_1[2], x32_1[1], 0x0765);
  pub1[7] = __byte_perm(x32_1[1], x32_1[0], 0x0765);
  pub1[8] = __byte_perm(x32_1[0], 0x80, 0x0456);
  pub1[9] = 0; pub1[10] = 0; pub1[11] = 0;
  pub1[12] = 0; pub1[13] = 0; pub1[14] = 0; pub1[15] = 0x108;

  // ---- KEY2 compressed encoding ----
  pub2[0] = __byte_perm(x32_2[7], 0x2 + isOdd2, 0x4321);
  pub2[1] = __byte_perm(x32_2[7], x32_2[6], 0x0765);
  pub2[2] = __byte_perm(x32_2[6], x32_2[5], 0x0765);
  pub2[3] = __byte_perm(x32_2[5], x32_2[4], 0x0765);
  pub2[4] = __byte_perm(x32_2[4], x32_2[3], 0x0765);
  pub2[5] = __byte_perm(x32_2[3], x32_2[2], 0x0765);
  pub2[6] = __byte_perm(x32_2[2], x32_2[1], 0x0765);
  pub2[7] = __byte_perm(x32_2[1], x32_2[0], 0x0765);
  pub2[8] = __byte_perm(x32_2[0], 0x80, 0x0456);
  pub2[9] = 0; pub2[10] = 0; pub2[11] = 0;
  pub2[12] = 0; pub2[13] = 0; pub2[14] = 0; pub2[15] = 0x108;

  // ---- Dual SHA-256 ----
  SHA256Initialize(s1);
  SHA256Initialize(s2);
  SHA256Transform2x(s1, pub1, s2, pub2);

  // ---- Byte swap both ----
  #pragma unroll 8
  for (int i = 0; i < 8; i++) {
    s1[i] = bswap32(s1[i]);
    s2[i] = bswap32(s2[i]);
  }

  // ---- Setup RIPEMD-160 padding for both ----
  *(uint64_t *)(s1 + 8) = 0x80ULL;
  *(uint64_t *)(s1 + 10) = 0ULL;
  *(uint64_t *)(s1 + 12) = 0ULL;
  *(uint64_t *)(s1 + 14) = ripemd160_sizedesc_32;

  *(uint64_t *)(s2 + 8) = 0x80ULL;
  *(uint64_t *)(s2 + 10) = 0ULL;
  *(uint64_t *)(s2 + 12) = 0ULL;
  *(uint64_t *)(s2 + 14) = ripemd160_sizedesc_32;

  // ---- Dual RIPEMD-160 ----
  RIPEMD160Initialize((uint32_t *)hash1);
  RIPEMD160Initialize((uint32_t *)hash2);
  RIPEMD160Transform2x((uint32_t *)hash1, s1, (uint32_t *)hash2, s2);
}