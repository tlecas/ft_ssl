/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/04 14:20:48 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/17 15:05:54 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

uint64_t uint64_byte_swap(uint64_t val) {
    val = ((val << 8) & 0xff00ff00ff00ff00) | ((val >> 8) & 0xff00ff00ff00ff);
    val = ((val << 16) & 0xffff0000ffff0000) | ((val >> 16) & 0xffff0000ffff);
    return (val << 32) | (val >> 32);
}

uint32_t uint32_byte_swap(uint32_t val) {
    val = ((val << 8) & 0xff00ff00) | ((val >> 8) & 0xff00ff);
    return (val << 16) | (val >> 16);
}

uint32_t uint32_left_rotate(uint32_t number, uint32_t amount) {
    return (number << amount) | (number >> (32 - amount));
}

uint32_t uint32_right_rotate(uint32_t number, uint32_t amount) {
    return (number >> amount) | (number << (32 - amount));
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

int ft_strcmp(char const* str1, char const* str2)
{
    for (size_t i = 0; str1[i]; i++)
    {
        if (str1[i] != str2[i])
        {
            return str1[i] - str2[i];
        }
    }
    return 0;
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

char* ft_strcat(char* dest, char const* src) {
    return ft_strcpy(&dest[ft_strlen(dest)], src);
}

char* ft_strcpy(char* dest, char const* src)
{
    size_t i;

    i = 0;
    while (src[i])
    {
        dest[i] = src[i];
        ++i;
    }
    dest[i] = src[i];
    return dest;
}

void* ft_memcpy(void* dest, const void* src, size_t n) {
    for (size_t i = 0; i < n; i++)
    {
        ((char*)dest)[i] = ((const char*)src)[i];
    }
    return dest;
}