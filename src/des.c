/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   des.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/30 14:56:48 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/30 17:05:22 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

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