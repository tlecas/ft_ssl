/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   base64.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/24 10:50:14 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/24 16:06:43 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static char* base64_decode(uint8_t const* data, size_t data_size) {
    data = 0;
    data_size = 0;
    return 0;
}

static char* base64_encode(uint8_t const* data, size_t data_size) {
    char table[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t j;
    char* str;

    str = malloc((4 * ((data_size - 1) / 3 + 1)) + 1);
    if (!str) {
        free((uint8_t*)data);
        perror("ft_ssl");
        exit(EXIT_FAILURE);
    }
    j = 0;
    for (size_t i = 0; i < data_size; i += 3, j += 4) {
        str[j] = table[data[i] >> 2];
        if (i + 1 >= data_size) {
            str[j + 1] = table[data[i] << 4 & 0x3f];
            str[j + 2] = '=';
            str[j + 3] = '=';
            str[j + 4] = 0;
            break;
        }
        str[j + 1] = table[(data[i] << 4 & 0x3f) | data[i + 1] >> 4];
        if (i + 2 >= data_size) {
            str[j + 2] = table[data[i + 1] << 2 & 0x3f];
            str[j + 3] = '=';
            str[j + 4] = 0;
            break;
        }
        str[j + 2] = table[(data[i + 1] << 2 & 0x3f) | data[i + 2] >> 6];
        str[j + 3] = table[data[i + 2] & 0x3f];
        str[j + 4] = 0;
    }
    return str;
}

static int parse_base64_flags(int argc, char const* argv[],
    t_base64_flags* flags) {
    int arg_inc;
    int tmp;

    for (arg_inc = 2; arg_inc < argc && argv[arg_inc][0] == '-'; arg_inc++) {
        tmp = arg_inc;
        for (size_t i = 1; argv[arg_inc][i]; i++)
        {
            switch (argv[arg_inc][i]) {
            case 'd':
                flags->d = true;
                break;
            case 'e':
                flags->e = true;
                break;
            case 'i':
                if (!(argv[arg_inc + 1])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->i = true;
                flags->i_str = argv[++tmp];
                break;
            case 'o':
                if (!(argv[arg_inc + 1])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->o = true;
                flags->o_str = argv[++tmp];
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

void base64(int argc, char const* argv[]) {
    int file_arg;
    t_base64_flags flags;
    uint8_t* file_data;
    size_t file_size;
    char* str;

    ft_memset(&flags, 0, sizeof(flags));
    if (!(file_arg = parse_base64_flags(argc, argv, &flags))) {
        return;
    }
    if (flags.i) {
        file_data = 0;
        file_size = read_file(flags.i_str, &file_data);
        if (file_data) {
            if (flags.d) {
                str = base64_decode(file_data, file_size);
            }
            else {
                str = base64_encode(file_data, file_size);
            }
            free(file_data);
            printf("%s\n", str);
            free(str);
        }
    }
}