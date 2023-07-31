/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/25 17:08:34 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/31 18:41:17 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

void write_data(int fd, uint8_t const* data, size_t data_size) {
    uint8_t const* tmp;

    tmp = data;
    while (data_size >= WRITE_BUF_SIZE) {
        if (write(fd, tmp, WRITE_BUF_SIZE) == -1) {
            free((void*)data);
            perror("ft_ssl: write_data first write call");
            exit(EXIT_FAILURE);
        }
        tmp += WRITE_BUF_SIZE;
        data_size -= WRITE_BUF_SIZE;
    }
    if (write(fd, tmp, data_size) == -1) {
        free((void*)data);
        perror("ft_ssl: write_data second write call");
        exit(EXIT_FAILURE);
    }
}

void write_file(char const* file_name, uint8_t const* data, size_t data_size) {
    int fd;

    fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR |
        S_IRGRP | S_IROTH);
    if (fd == -1) {
        fprintf(stderr, "ft_ssl: %s: ", file_name);
        perror(NULL);
    }
    else {
        write_data(fd, data, data_size);
        if (close(fd) == -1) {
            fprintf(stderr, "ft_ssl: %s: ", file_name);
            perror(NULL);
        }
    }
}