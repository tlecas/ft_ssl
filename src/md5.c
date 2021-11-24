/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   md5.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/15 13:45:59 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/18 16:03:58 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static void md5_hash(uint8_t const* data, size_t data_size, uint8_t* hash)
{
    uint32_t s[64] = { 7, 12, 17, 22,  7, 12, 17, 22,
        7, 12, 17, 22,  7, 12, 17, 22,
        5,  9, 14, 20,  5,  9, 14, 20,
        5,  9, 14, 20,  5,  9, 14, 20,
        4, 11, 16, 23,  4, 11, 16, 23,
        4, 11, 16, 23,  4, 11, 16, 23,
        6, 10, 15, 21,  6, 10, 15, 21,
        6, 10, 15, 21,  6, 10, 15, 21 };
    uint32_t K[64] = { 0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
        0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
        0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
        0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
        0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
        0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
        0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
        0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
        0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
        0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
        0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
        0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
        0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
        0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
        0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
        0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391 };
    uint32_t a0;
    uint32_t b0;
    uint32_t c0;
    uint32_t d0;
    uint32_t A;
    uint32_t B;
    uint32_t C;
    uint32_t D;
    uint32_t F;
    uint32_t g;
    uint32_t message[16 * ((data_size * 8 + 65) / 512 + 1)];
    size_t i;

    a0 = 0x67452301;
    b0 = 0xefcdab89;
    c0 = 0x98badcfe;
    d0 = 0x10325476;
    for (i = 0; i < data_size; i++) {
        ((uint8_t*)message)[i] = data[i];
    }
    ((uint8_t*)message)[i++] = 0x80;
    for (; i % 64 != 56; i++) {
        ((uint8_t*)message)[i] = 0x00;
    }
    *(uint64_t*)&(((uint8_t*)message)[i]) = data_size * CHAR_BIT;
    for (size_t j = 0; j < (data_size * 8 + 65) / 512 + 1; j++) {
        A = a0;
        B = b0;
        C = c0;
        D = d0;
        for (i = 0; i < 64; i++) {
            if (i < 16) {
                F = (B & C) | ((~B) & D);
                g = i;
            }
            else if (i < 32) {
                F = (D & B) | ((~D) & C);
                g = (5 * i + 1) % 16;
            }
            else if (i < 48) {
                F = B ^ C ^ D;
                g = (3 * i + 5) % 16;
            }
            else {
                F = C ^ (B | (~D));
                g = (7 * i) % 16;
            }
            F = F + A + K[i] + message[g + 16 * j];
            A = D;
            D = C;
            C = B;
            B = B + uint32_left_rotate(F, s[i]);
        }
        a0 += A;
        b0 += B;
        c0 += C;
        d0 += D;
    }
    ((uint32_t*)hash)[0] = a0;
    ((uint32_t*)hash)[1] = b0;
    ((uint32_t*)hash)[2] = c0;
    ((uint32_t*)hash)[3] = d0;
}

void md5(int argc, char const* argv[]) {
    int file_arg;
    t_flags flags;
    uint8_t* file_data;
    size_t file_size;
    uint8_t hash[16];
    char* str;

    ft_memset(&flags, 0, sizeof(flags));
    if (!(file_arg = parse_hash_flags(argc, argv, &flags))) {
        return;
    }
    if (flags.p || file_arg >= argc) {
        file_data = 0;
        file_size = read_data(0, &file_data);
        if (file_data) {
            md5_hash(file_data, file_size, hash);
            if (flags.p) {
                str = data_as_string(file_data, file_size);
                free(file_data);
                print_hash(str, 0, hash, sizeof(hash), flags, "MD5");
                free(str);
            }
            else {
                print_hash(0, "stdin", hash, sizeof(hash), flags, "MD5");
                free(file_data);
            }
        }
    }
    if (flags.s) {
        md5_hash((uint8_t*)flags.str, ft_strlen(flags.str), hash);
        print_hash(flags.str, 0, hash, sizeof(hash), flags, "MD5");
    }
    for (; file_arg < argc; file_arg++) {
        file_data = 0;
        file_size = read_file(argv[file_arg], &file_data);
        if (file_data) {
            md5_hash(file_data, file_size, hash);
            free(file_data);
            print_hash(0, argv[file_arg], hash, sizeof(hash), flags, "MD5");
        }
    }
}