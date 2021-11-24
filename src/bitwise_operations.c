/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitwise_operations.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/18 15:49:13 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/18 15:50:41 by tlecas           ###   ########.fr       */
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