/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/18 15:53:02 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/30 05:12:13 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

void print_invalid_input(void) {
    fprintf(stderr, "ft_ssl: Error: invalid input\n");
}

void print_invalid_filename_flag_usage(const char c) {
    fprintf(stderr, "ft_ssl: Error: Filename expected after '%c' flag.\n", c);
}

void print_invalid_vector_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: Initialization vector expected after '-v' flag.\n");
}

void print_invalid_key_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: Key in hex expected after '-k' flag.\n");
}

void print_invalid_password_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: Password in ascii expected after '-p' flag.\n");
}

void print_invalid_salt_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: Salt in hex expected after '-s' flag.\n");
}

void print_invalid_s_flag_usage(void) {
    fprintf(stderr, "ft_ssl: Error: String expected after '-s' flag.\n");
}

void print_invalid_flag(char const c) {
    fprintf(stderr, "ft_ssl: Error: '%c' is an invalid flag.\n", c);
}

void print_invalid_parameter(const char* str) {
    fprintf(stderr, "ft_ssl: Error: \"%s\" is an invalid parameter.\n", str);
}

void print_invalid_command(const char* str) {
    fprintf(stderr, "ft_ssl: Error: \"%s\" is an invalid command.\n", str);
}

void print_usage(void) {
    fprintf(stdout, "usage: ft_ssl command [flags] [file/string]\n");
}