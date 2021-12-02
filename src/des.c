/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   des.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/30 14:56:48 by tlecas            #+#    #+#             */
/*   Updated: 2021/12/02 17:03:12 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static void permute(uint8_t* block, uint8_t* table, size_t table_size) {
    uint8_t tmp_block[table_size];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < table_size * CHAR_BIT; i++) {
        tmp_block[i / CHAR_BIT] += (block[table[i] / CHAR_BIT] &
            (1 << (i % CHAR_BIT - 1))) >> (i % CHAR_BIT - 1);
    }
    ft_memcpy(block, tmp_block, sizeof(tmp_block));
}

static void permutated_choice_two(uint8_t* block) {
    uint8_t table[48] = { 14, 17, 11, 24, 1, 5, 3, 28,
        15, 6, 21, 10, 23, 19, 12, 4,
        26, 8, 16, 7, 27, 20, 13, 2,
        41, 52, 31, 37, 47, 55, 30, 40,
        51, 45, 33, 48, 44, 49, 39, 56,
        34, 53, 46, 42, 50, 36, 29, 32 };

    permute(block, table, sizeof(table));
}


static void permutated_choice_one(uint8_t* block) {
    uint8_t table[56] = { 57, 49, 41, 33, 25, 17, 9, 1,
        58, 50, 42, 34, 26, 18, 10, 2,
        59, 51, 43, 35, 27, 19, 11, 3,
        60, 52, 44, 36, 63, 55, 47, 39,
        31, 23, 15, 7, 62, 54, 46, 38,
        30, 22, 14, 6, 61, 53, 45, 37,
        29, 21, 13, 5, 28, 20, 12, 4 };

    permute(block, table, sizeof(table));
}

static void permutation(uint8_t* block) {
    uint8_t table[32] = { 16, 7, 20, 21, 29, 12, 28, 17,
        1, 15, 23, 26, 5, 18, 31, 10,
        2, 8, 24, 14, 32, 27, 3, 9,
        19, 13, 30, 6, 22, 11, 4, 25 };

    permute(block, table, sizeof(table));
}

static void expansion(uint8_t* block) {
    uint8_t table[48] = { 32, 1, 2, 3, 4, 5,
        4, 5, 6, 7, 8, 9,
        8, 9, 10, 11, 12, 13,
        12, 13, 14, 15, 16, 17,
        16, 17, 18, 19, 20, 21,
        20, 21, 22, 23, 24, 25,
        24, 25, 26, 27, 28, 29,
        28, 29, 30, 31, 31, 1 };

    permute(block, table, sizeof(table));
}

static void final_permutation(uint8_t* block) {
    uint8_t table[64] = { 40, 8, 48, 16, 56, 24, 64, 32,
        39, 7, 47, 15, 55, 23, 63, 31,
        38, 6, 46, 14, 54, 22, 62, 30,
        37, 5, 45, 13, 53, 21, 61, 29,
        36, 4, 44, 12, 52, 20, 60, 28,
        35, 3, 43, 11, 51, 19, 59, 27,
        34, 2, 42, 10, 50, 18, 58, 26,
        33, 1, 41, 9, 49, 17, 57, 25 };

    permute(block, table, sizeof(table));
}

static void initial_permutation(uint8_t* block) {
    uint8_t table[64] = { 58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17, 9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7 };

    permute(block, table, sizeof(table));
}

/*static void final_permutation(uint8_t* block) {
    uint8_t tmp_block[8];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < sizeof(tmp_block); i++) {
        for (size_t j = 0; j < 8; j++) {
            if (j % 2) {
                tmp_block[i] += (block[sizeof(tmp_block) / 2 + j / 2] &
                    (1 << ((8 - i) - 1))) >> ((8 - i) - 1) << (7 - j);
            }
            else {
                tmp_block[i] += (block[j / 2] &
                    (1 << ((8 - i) - 1))) >> ((8 - i) - 1) << (7 - j);
            }
        }
    }
    ft_memcpy(block, tmp_block, sizeof(tmp_block));
}*/

/*static void initial_permutation(uint8_t* block) {
    uint8_t tmp_block[8];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < sizeof(tmp_block); i++) {
        for (size_t j = 0; j < 8; j++) {
            if (i * 2 < sizeof(uint64_t)) {
                tmp_block[i] += (block[sizeof(tmp_block) - 1 - j] &
                    (1 << (((i + 1) * 2) - 1))) >> (((i + 1) * 2) - 1) << (7 - j);
            }
            else {
                tmp_block[i] += (block[sizeof(tmp_block) - 1 - j] &
                    (1 << (((i + 1) * 2) - 2))) >> (((i + 1) * 2) - 2) << (7 - j);
            }
        }
    }
    ft_memcpy(block, tmp_block, sizeof(tmp_block));
}*/

/*static char* des_decode(uint8_t const** data, size_t data_size) {

}*/

/*static char* des_encode(uint8_t const* data, size_t data_size) {

}*/

static int parse_des_flags(int argc, char const* argv[],
    t_des_flags* flags) {
    int arg_inc;
    int tmp;

    for (arg_inc = 2; arg_inc < argc && argv[arg_inc][0] == '-'; arg_inc++) {
        tmp = arg_inc;
        for (size_t i = 1; argv[arg_inc][i]; i++)
        {
            switch (argv[arg_inc][i]) {
            case 'a':
                flags->a = true;
                break;
            case 'd':
                flags->d = true;
                break;
            case 'e':
                flags->e = true;
                break;
            case 'i':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->i = true;
                flags->i_str = argv[tmp];
                break;
            case 'k':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->k = true;
                flags->k_str = argv[tmp];
                break;
            case 'o':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->o = true;
                flags->o_str = argv[tmp];
                break;
            case 'p':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->p = true;
                flags->p_str = argv[tmp];
                break;
            case 's':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->s = true;
                flags->s_str = argv[tmp];
                break;
            case 'v':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->v = true;
                flags->v_str = argv[tmp];
                break;
            default:
                print_invalid_flag(argv[arg_inc][i]);
                return 0;
            }
        }
        arg_inc = tmp;
    }
    return arg_inc;
}

void des(int argc, char const* argv[]) {
    t_des_flags flags;

    ft_memset(&flags, 0, sizeof(flags));
    if (!parse_des_flags(argc, argv, &flags)) {
        return;
    }
}