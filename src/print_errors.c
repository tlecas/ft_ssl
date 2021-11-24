/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/18 15:53:02 by tlecas            #+#    #+#             */
/*   Updated: 2021/11/18 15:59:45 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

void print_invalid_s_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: String expected after '-s' flag.\n");
}

void print_invalid_flag(char const* str) {
    fprintf(stderr, "ft_ssl: Error: '%s' is an invalid flag.\n", str);
}

void print_invalid_command(const char* str) {
    fprintf(stderr, "ft_ssl: Error: '%s' is an invalid command.\n", str);
}

void print_usage(void) {
    fprintf(stdout, "usage: ft_ssl command [flags] [file/string]\n");
}