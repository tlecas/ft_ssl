/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hash.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/18 15:57:10 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/24 15:28:02 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

void print_hash(char const* str, char const* file_name, uint8_t const* hash,
    size_t hash_size, t_flags flags, char const* hashtype)
{
    if (flags.q == false && flags.r == false) {
        printf("%s ", hashtype);
        if (str) {
            printf("(\"%s\") = ", str);
        }
        else if (file_name) {
            printf("(%s) = ", file_name);
        }
    }
    for (size_t i = 0; i < hash_size; i++)
    {
        printf("%02x", hash[i]);
    }
    if (flags.q == false && flags.r == true) {
        if (str) {
            printf("  \"%s\"", str);
        }
        else if (file_name) {
            printf("  %s", file_name);
        }
    }
    printf("\n");
}

int parse_hash_flags(int argc, char const* argv[], t_flags* flags) {
    int arg_inc;
    int tmp;

    for (arg_inc = 2; arg_inc < argc && argv[arg_inc][0] == '-'; arg_inc++) {
        tmp = arg_inc;
        for (size_t i = 1; argv[arg_inc][i]; i++)
        {
            switch (argv[arg_inc][i]) {
            case 'p':
                flags->p = true;
                break;
            case 'q':
                flags->q = true;
                break;
            case 'r':
                flags->r = true;
                break;
            case 's':
                if (!(argv[arg_inc + 1])) {
                    print_invalid_s_flag_usage();
                    return 0;
                }
                flags->s = true;
                flags->str = argv[++tmp];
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