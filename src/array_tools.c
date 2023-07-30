/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_tools.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/04 14:20:48 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/29 23:55:26 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

int ft_strcmp(char const* str1, char const* str2)
{
    size_t i;

    i = 0;
    while (str1[i])
    {
        if (str1[i] != str2[i])
        {
            break;
        }
        ++i;
    }
    return str1[i] - str2[i];
}

size_t ft_strlen(char const* src) {
    size_t len;

    len = 0;
    while (src[len])
    {
        ++len;
    }
    return len;
}

void* ft_memset(void* b, int c, size_t len) {
    unsigned char* p;

    p = b;
    while (len--) {
        *p = (unsigned char)c;
        ++p;
    }
    return b;
}

void* ft_memcpy(void* dest, const void* src, size_t n) {
    for (size_t i = 0; i < n; i++)
    {
        ((char*)dest)[i] = ((const char*)src)[i];
    }
    return dest;
}

char* data_as_string(uint8_t* file_data, size_t file_size) {
    char* str;

    str = malloc(file_size * sizeof(*str) + 1);
    if (!str) {
        free(file_data);
        perror("ft_ssl: data_as_string malloc");
        exit(EXIT_FAILURE);
    }
    else {
        ft_memcpy(str, file_data, file_size);
        str[file_size * sizeof(*str)] = 0;
    }
    return str;
}