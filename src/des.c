/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   des.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/30 14:56:48 by tlecas            #+#    #+#             */
/*   Updated: 2021/12/02 15:34:49 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static void permutated_choice_two(uint8_t* block) {

}


static void permutated_choice_one(uint8_t* block) {

}

static void permutation(uint8_t* block) {
    uint8_t tmp_block[4];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < sizeof(tmp_block); i++) {
        /* code */
    }

}

static void expansion(uint8_t* block) {

}

static void initial_permutation(uint8_t* block) {
    int table[64] = { 58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17, 9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7 };
    uint8_t tmp_block[8];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < sizeof(table); i++)
    {
        tmp_block[i / 8] += block;
    }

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