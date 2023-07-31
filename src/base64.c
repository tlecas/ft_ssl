/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   base64.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/24 10:50:14 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/31 02:34:06 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static void filter_data(uint8_t const** data, size_t* data_size) {
    uint8_t* filtered_data;
    size_t j;

    j = 0;
    filtered_data = malloc(*data_size);
    if (!filtered_data) {
        perror("ft_ssl: filter_data malloc");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < *data_size; i++) {
        if (((*data)[i] >= 'A' && (*data)[i] <= 'Z') ||
            ((*data)[i] >= 'a' && (*data)[i] <= 'z') ||
            ((*data)[i] >= '0' && (*data)[i] <= '9') ||
            (*data)[i] == '+' || (*data)[i] == '/') {
            filtered_data[j] = (*data)[i];
            ++j;
        }
    }
    free((uint8_t*)*data);
    *data = filtered_data;
    *data_size = j;
}

size_t base64_decode(uint8_t const** data, size_t data_size,
    uint8_t** output) {
    static const char decoding[] = { 62,-1,-1,-1,63,52,53,54,55,56,57,58,59,60,
        61,-1,-1,-1,-2,-1,-1,-1,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,
        19,20,21,22,23,24,25,-1,-1,-1,-1,-1,-1,26,27,28,29,30,31,32,33,34,35,36,
        37,38,39,40,41,42,43,44,45,46,47,48,49,50,51 };
    size_t j;
    size_t output_size;

    filter_data(data, &data_size);
    output_size = data_size * 3 % 4 ? data_size * 3 / 4 + 1 : data_size * 3 / 4;
    *output = malloc(output_size);
    if (!(*output)) {
        perror("ft_ssl: base64_decode malloc");
        exit(EXIT_FAILURE);
    }
    j = 0;
    for (size_t i = 0; i < data_size; i += 4, j += 3) {
        if (i + 1 >= data_size) {
            print_invalid_input();
            exit(0);
        }
        (*output)[j] = decoding[(*data)[i] - '+'] << 2 |
            decoding[(*data)[i + 1] - '+'] >> 4;
        if (i + 2 >= data_size) {
            break;
        }
        (*output)[j + 1] = decoding[(*data)[i + 1] - '+'] << 4 |
            decoding[(*data)[i + 2] - '+'] >> 2;
        if (i + 3 >= data_size) {
            break;
        }
        (*output)[j + 2] = decoding[(*data)[i + 2] - '+'] << 6 |
            decoding[(*data)[i + 3] - '+'];
    }
    return output_size;
}

char* base64_encode(uint8_t const* data, size_t data_size) {
    const char table[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t j;
    char* str;

    str = malloc(4 * ((data_size - 1) / 3 + 1)
        + (4 * ((data_size - 1) / 3 + 1) - 1) / 64 + 2);
    if (!str) {
        perror("ft_ssl: base64_encode malloc");
        exit(EXIT_FAILURE);
    }
    j = 0;
    for (size_t i = 0; i < data_size; i += 3, j += 4) {
        if (!(i % 48) && j) {
            str[j++] = '\n';
        }
        str[j] = table[data[i] >> 2];
        if (i + 1 >= data_size) {
            str[j + 1] = table[data[i] << 4 & 0x3f];
            str[j + 2] = '=';
            str[j + 3] = '=';
            str[j + 4] = '\n';
            str[j + 5] = 0;
            break;
        }
        str[j + 1] = table[(data[i] << 4 & 0x3f) | data[i + 1] >> 4];
        if (i + 2 >= data_size) {
            str[j + 2] = table[data[i + 1] << 2 & 0x3f];
            str[j + 3] = '=';
            str[j + 4] = '\n';
            str[j + 5] = 0;
            break;
        }
        str[j + 2] = table[(data[i + 1] << 2 & 0x3f) | data[i + 2] >> 6];
        str[j + 3] = table[data[i + 2] & 0x3f];
        str[j + 4] = '\n';
        str[j + 5] = 0;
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
    if (argv[arg_inc]) {
        print_invalid_parameter(argv[arg_inc]);
        return 0;
    }
    return arg_inc;
}

void base64(int argc, char const* argv[]) {
    t_base64_flags flags;
    uint8_t* file_data;
    size_t file_size;
    char* str;
    uint8_t* output;
    size_t output_size;

    ft_memset(&flags, 0, sizeof(flags));
    if (!parse_base64_flags(argc, argv, &flags)) {
        return;
    }
    if (flags.i) {
        file_data = 0;
        file_size = read_file(flags.i_str, &file_data);
    }
    else {
        file_data = 0;
        file_size = read_data(0, &file_data);
    }
    if (file_data) {
        if (flags.d) {
            output_size = base64_decode((uint8_t const**)&file_data, file_size, &output);
            if (flags.o) {
                write_file(flags.o_str, output, output_size);
            }
            else {
                write_data(STDOUT_FILENO, output, output_size);
            }
            free(output);
        }
        else {
            str = base64_encode(file_data, file_size);
            if (flags.o) {
                write_file(flags.o_str, (uint8_t*)str, ft_strlen(str));
            }
            else {
                printf("%s", str);
            }
            free(str);
        }
        free(file_data);
    }
}