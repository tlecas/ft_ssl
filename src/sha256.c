/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sha256.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/15 14:37:56 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/18 16:07:23 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"ft_ssl.h"

static void sha256_hash(uint8_t const* data, size_t data_size, uint8_t* hash)
{
    uint32_t k[64] = { 0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
        0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
        0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2 };
    uint32_t h0;
    uint32_t h1;
    uint32_t h2;
    uint32_t h3;
    uint32_t h4;
    uint32_t h5;
    uint32_t h6;
    uint32_t h7;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t message[16 * ((data_size * 8 + 65) / 512 + 1)];
    uint32_t w[64];
    uint32_t s0;
    uint32_t s1;
    uint32_t S0;
    uint32_t S1;
    uint32_t ch;
    uint32_t maj;
    uint32_t temp1;
    uint32_t temp2;
    size_t i;

    h0 = 0x6a09e667;
    h1 = 0xbb67ae85;
    h2 = 0x3c6ef372;
    h3 = 0xa54ff53a;
    h4 = 0x510e527f;
    h5 = 0x9b05688c;
    h6 = 0x1f83d9ab;
    h7 = 0x5be0cd19;
    for (i = 0; i < data_size; i++) {
        ((uint8_t*)message)[i] = data[i];
    }
    ((uint8_t*)message)[i++] = 0x80;
    for (; i % 64 != 56; i++) {
        ((uint8_t*)message)[i] = 0x00;
    }
    *(uint64_t*)&(((uint8_t*)message)[i]) =
        uint64_byte_swap(data_size * CHAR_BIT);
    for (i = 0; i < 16 * ((data_size * 8 + 65) / 512 + 1); i++)
    {
        message[i] = uint32_byte_swap(message[i]);
    }
    for (size_t j = 0; j < (data_size * 8 + 65) / 512 + 1; j++) {
        for (i = 0; i < 16; i++)
        {
            w[i] = message[i + 16 * j];
        }
        for (; i < 64; i++)
        {
            s0 = uint32_right_rotate(w[i - 15], 7) ^
                uint32_right_rotate(w[i - 15], 18) ^ (w[i - 15] >> 3);
            s1 = uint32_right_rotate(w[i - 2], 17) ^
                uint32_right_rotate(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        a = h0;
        b = h1;
        c = h2;
        d = h3;
        e = h4;
        f = h5;
        g = h6;
        h = h7;
        for (i = 0; i < 64; i++) {
            S1 = uint32_right_rotate(e, 6) ^ uint32_right_rotate(e, 11) ^
                uint32_right_rotate(e, 25);
            ch = (e & f) ^ ((~e) & g);
            temp1 = h + S1 + ch + k[i] + w[i];
            S0 = uint32_right_rotate(a, 2) ^ uint32_right_rotate(a, 13) ^
                uint32_right_rotate(a, 22);
            maj = (a & b) ^ (a & c) ^ (b & c);
            temp2 = S0 + maj;
            h = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
        h5 += f;
        h6 += g;
        h7 += h;
    }
    ((uint32_t*)hash)[0] = uint32_byte_swap(h0);
    ((uint32_t*)hash)[1] = uint32_byte_swap(h1);
    ((uint32_t*)hash)[2] = uint32_byte_swap(h2);
    ((uint32_t*)hash)[3] = uint32_byte_swap(h3);
    ((uint32_t*)hash)[4] = uint32_byte_swap(h4);
    ((uint32_t*)hash)[5] = uint32_byte_swap(h5);
    ((uint32_t*)hash)[6] = uint32_byte_swap(h6);
    ((uint32_t*)hash)[7] = uint32_byte_swap(h7);
}

void sha256(int argc, char const* argv[]) {
    int file_arg;
    t_flags flags;
    uint8_t* file_data;
    size_t file_size;
    uint8_t hash[32];
    char* str;

    ft_memset(&flags, 0, sizeof(flags));
    if (!(file_arg = parse_hash_flags(argc, argv, &flags))) {
        return;
    }
    if (flags.p || file_arg >= argc) {
        file_data = 0;
        file_size = read_data(0, &file_data);
        if (file_data) {
            sha256_hash(file_data, file_size, hash);
            if (flags.p) {
                str = data_as_string(file_data, file_size);
                free(file_data);
                print_hash(str, 0, hash, sizeof(hash), flags, "SHA256");
                free(str);
            }
            else {
                print_hash(0, "stdin", hash, sizeof(hash), flags, "SHA256");
                free(file_data);
            }
        }
    }
    if (flags.s) {
        sha256_hash((uint8_t*)flags.str, ft_strlen(flags.str), hash);
        print_hash(flags.str, 0, hash, sizeof(hash), flags, "SHA256");
    }
    for (; file_arg < argc; file_arg++) {
        file_data = 0;
        file_size = read_file(argv[file_arg], &file_data);
        if (file_data) {
            sha256_hash(file_data, file_size, hash);
            free(file_data);
            print_hash(0, argv[file_arg], hash, sizeof(hash), flags, "SHA256");
        }
    }
}