/*
 *      Author: YAHIA ABDALLA SABER ABDALLA 2101086
 *              MARIAM AHMED MOHAMED        2100433
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

typedef unsigned long long int64;


const int initial_msg_p[64] ={
        58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17,  9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7
};

const int final_msg_p[64] = {
    40,  8, 48, 16, 56, 24, 64, 32,
    39,  7, 47, 15, 55, 23, 63, 31,
    38,  6, 46, 14, 54, 22, 62, 30,
    37,  5, 45, 13, 53, 21, 61, 29,
    36,  4, 44, 12, 52, 20, 60, 28,
    35,  3, 43, 11, 51, 19, 59, 27,
    34,  2, 42, 10, 50, 18, 58, 26,
    33,  1, 41,  9, 49, 17, 57, 25
};

const int expansion[48] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1
};

const int round_p[32] = {
    16,  7, 20, 21,
    29, 12, 28, 17,
     1, 15, 23, 26,
     5, 18, 31, 10,
     2,  8, 24, 14,
    32, 27,  3,  9,
    19, 13, 30,  6,
    22, 11,  4, 25
};

const int p_choice_1[56] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4
};

const int p_choice_2[48] = {
    14, 17, 11, 24,  1,  5,
     3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8,
    16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

const int circular_shift[16] = {
    1, 1, 2, 2,
    2, 2, 2, 2,
    1, 2, 2, 2,
    2, 2, 2, 1
};

const int s_boxes[8][64] = {
        {14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7,
          0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8,
          4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0,
         15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13},

        {15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10,
          3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5,
          0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15,
         13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9},

        {10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8,
         13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1,
         13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7,
          1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12},

        { 7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15,
         13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9,
         10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4,
          3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14},

        { 2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9,
         14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6,
          4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14,
         11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3},

        { 12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11,
          10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8,
           9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6,
           4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13},

        { 4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1,
         13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6,
          1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2,
          6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12},

        {13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7,
          1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2,
          7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8,
          2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11}
};

#define LEFT_CIRCULAR_SHIFT_28(half, shift) ( \
    ( ((half) << ((shift) & 0x1F)) & 0x0FFFFFFF ) | \
    ( ((half) >> (28 - ((shift) & 0x1F))) & ((1U << ((shift) & 0x1F)) - 1U) ) \
)

#define PC2(left28, right28, out_var)                     \
    do {                                                  \
        uint64_t combined = (((uint64_t)(left28)) << 28) | (uint64_t)(right28); \
        (out_var) = 0ULL;                                 \
        for (int _i = 0; _i < 48; ++_i) {                 \
            (out_var) |= (((combined >> (56 - p_choice_2[_i])) & 1ULL) << (47 - _i)); \
        }                                                 \
    } while (0)

#define EXPANSION_FUNC(right32) ({                                     \
    uint64_t _out = 0;                                                 \
    for (int _i = 0; _i < 48; ++_i) {                                  \
        _out |= (((uint64_t)(right32) >> (32 - expansion[_i])) & 1ULL) \
                << (47 - _i);                                          \
    }                                                                  \
    _out;                                                              \
})

#define P_PERMUTE(x32) ({                                      \
    uint32_t _out = 0;                                         \
    for (int _i = 0; _i < 32; ++_i) {                          \
        _out |= (((x32 >> (32 - round_p[_i])) & 1U) << (31 - _i)); \
    }                                                          \
    _out;                                                      \
})

#define APPLY_SBOXES(x48) ({                                            \
    uint32_t _out = 0;                                                  \
    for (int _i = 0; _i < 8; ++_i) {                                   \
        uint8_t _six = (uint8_t)(((x48) >> (42 - 6 * _i)) & 0x3F);     \
        int _row = ((_six & 0x20) >> 4) | (_six & 0x01);               \
        int _col = (_six >> 1) & 0x0F;                                 \
        int _sval = s_boxes[_i][_row * 16 + _col];                     \
        _out |= ((uint32_t)_sval << (28 - 4 * _i));                    \
    }                                                                  \
    _out;                                                              \
})

#define FEISTAL_F(R, roundkey) ({                                \
    uint64_t _expanded = EXPANSION_FUNC(R);              \
    uint64_t _x = _expanded ^ (roundkey);                \
    uint32_t _sout = APPLY_SBOXES(_x);                   \
    uint32_t _pout = P_PERMUTE(_sout);                   \
    _pout;                                               \
})

#define INITIAL_PERMUTE(msg, result)                        \
    do {                                                    \
        (result) = 0ULL;                                    \
        for (int _i = 0; _i < 64; ++_i) {                   \
            (result) |= (((msg) >> (64 - initial_msg_p[_i])) & 1ULL) << (63 - _i); \
        }                                                   \
    } while (0)

int64 initial_permute(int64 msg) {
    int64 out = 0;
    for (int i = 0; i < 64; ++i) {
        out |= (((msg >> (64 - initial_msg_p[i])) & 1ULL) << (63 - i));
    }
    return out;
}


int64 final_permute(int64 msg) {
    int64 out = 0;
    for (int i = 0; i < 64; ++i) {
        out |= (((msg >> (64 - final_msg_p[i])) & 1ULL) << (63 - i));
    }
    return out;
}


int64 pc1(int64 key) {
    int64 out = 0;
    for (int i = 0; i < 56; ++i) {
        out |= (((key >> (64 - p_choice_1[i])) & 1ULL) << (55 - i));
    }
    return out;
}


unsigned int left_circular_shift_28(unsigned int half, int shift) {
    shift &= 0x1F;
    unsigned int mask = (1U << 28) - 1U;
    unsigned int res = ((half << shift) & mask) | ((half >> (28 - shift)) & ((1U << shift) - 1U));
    return res & mask;
}


uint64_t pc2(unsigned int left28, unsigned int right28) {
    uint64_t combined = (((uint64_t)left28) << 28) | (uint64_t)right28;
    uint64_t out = 0;
    for (int i = 0; i < 48; ++i) {
        out |= (((combined >> (56 - p_choice_2[i])) & 1ULL) << (47 - i));
    }
    return out;
}


uint64_t expansion_func(uint32_t right32) {
    uint64_t out = 0;
    for (int i = 0; i < 48; ++i) {
        out |= (((uint64_t)right32 >> (32 - expansion[i]) & 1ULL) << (47 - i));
    }
    return out;
}

uint32_t apply_sboxes(uint64_t x48) {
    uint32_t out = 0;
    for (int i = 0; i < 8; ++i) {
        uint8_t six = (x48 >> (42 - 6 * i)) & 0x3F;
        int row = ((six & 0x20) >> 4) | (six & 0x01);
        int col = (six >> 1) & 0x0F;
        int sval = s_boxes[i][row * 16 + col];
        out |= ((uint32_t)sval << (28 - 4 * i));
    }
    return out;
}


uint32_t p_permute(uint32_t x32) {
    uint32_t out = 0;
    for (int i = 0; i < 32; ++i) {
        out |= (((x32 >> (32 - round_p[i])) & 1U) << (31 - i));
    }
    return out;
}


uint32_t F(uint32_t R, uint64_t roundkey) {
    uint64_t expanded = EXPANSION_FUNC(R);
    uint64_t x = expanded ^ roundkey;
    uint32_t s_out = APPLY_SBOXES(x);
    uint32_t p_out = P_PERMUTE(s_out);
    return p_out;
}


void generate_round_keys(int64 key64, uint64_t round_keys[16]) {
    int64 key56 = pc1(key64);
    unsigned int left = (unsigned int)((key56 >> 28) & 0x0FFFFFFF);
    unsigned int right = (unsigned int)(key56 & 0x0FFFFFFF);
    for (int i = 0; i < 16; ++i) {
        left = LEFT_CIRCULAR_SHIFT_28(left, circular_shift[i]);
        right = LEFT_CIRCULAR_SHIFT_28(right, circular_shift[i]);
        PC2(left, right, round_keys[i]);
    }
}


int64 des_block(int64 block_in, const uint64_t round_keys[16], int encrypt) {
    int64 permuted = initial_permute(block_in) ;
    uint32_t L = (uint32_t)(permuted >> 32) & 0xFFFFFFFFU;
    uint32_t R = (uint32_t)(permuted & 0xFFFFFFFFU);

    if (encrypt) {
        for (int i = 0; i < 16; ++i) {
            uint32_t tmp = R;
            R = L ^ F(R, round_keys[i]);
            L = tmp;
        }
    } else {
        for (int i = 15; i >= 0; --i) {
            uint32_t tmp = R;
            R = L ^ F(R, round_keys[i]);
            L = tmp;
        }
    }


    int64 preoutput = (((int64)R) << 32) | (int64)L;
    int64 final_out = final_permute(preoutput);
    return final_out;
}


int read_block_be(FILE *f, int64 *out) {
    unsigned char buf[8];
    size_t r = fread(buf, 1, 8, f);
    if (r == 0) return -1; /* EOF */
    if (r < 8) {
        for (size_t i = r; i < 8; ++i) buf[i] = 0;
    }
    uint64_t val = 0;
    for (int i = 0; i < 8; ++i) val = (val << 8) | buf[i];
    *out = (int64)val;
    return 0;
}


void write_block_be(FILE *f, int64 val) {
    unsigned char buf[8];
    uint64_t v = (uint64_t)val;
    for (int i = 7; i >= 0; --i) {
        buf[i] = v & 0xFFU;
        v >>= 8;
    }
    fwrite(buf, 1, 8, f);
}


int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage:\n  %s \"e\" keyfile infile outfile\n  %s \"d\" keyfile infile outfile\n", argv[0], argv[0]);
        return 1;
    }

    char mode = argv[1][0];
    if (!(mode == 'e' || mode == 'd')) {
        fprintf(stderr, "First argument must be 'e' for encrypt or 'd' for decrypt\n");
        return 1;
    }

    const char *keyfile = argv[2];
    const char *infile = argv[3];
    const char *outfile = argv[4];


    FILE *kf = fopen(keyfile, "rb");
    if (!kf) { perror("fopen keyfile"); return 1; }
    unsigned char kbuf[8];
    size_t kr = fread(kbuf, 1, 8, kf);
    fclose(kf);
    if (kr < 8) { fprintf(stderr, "Key file must contain at least 8 bytes (64-bit key)\n"); return 1; }
    int64 key64 = 0;
    for (int i = 0; i < 8; ++i) key64 = (key64 << 8) | kbuf[i];


    uint64_t round_keys[16];
    generate_round_keys(key64, round_keys);

    FILE *inf = fopen(infile, "rb");
    if (!inf) { perror("fopen infile"); return 1; }
    FILE *outf = fopen(outfile, "wb");
    if (!outf) { perror("fopen outfile"); fclose(inf); return 1; }


    clock_t t0 = clock();
    int64 block;
    while (read_block_be(inf, &block) == 0) {
        int encrypt_flag = (mode == 'e') ? 1 : 0;
        int64 outblock = des_block(block, round_keys, encrypt_flag);
        write_block_be(outf, outblock);
    }
    clock_t t1 = clock();

    fclose(inf);
    fclose(outf);

    double elapsed = (double)(t1 - t0) / (double)CLOCKS_PER_SEC;
    fprintf(stderr, "Execution time: %.9f seconds\n", elapsed);

    return 0;
}
