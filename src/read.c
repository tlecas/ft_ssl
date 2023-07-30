/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/18 15:58:26 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/30 00:03:52 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

size_t read_data(int fd, uint8_t** data_read)
{
    char buf[READ_BUF_SIZE];
    uint8_t* tmp;
    ssize_t bytes_read;
    size_t total_bytes_read;

    tmp = 0;
    total_bytes_read = 0;
    while ((bytes_read = read(fd, buf, READ_BUF_SIZE)) > 0) {
        if (bytes_read == -1) {
            perror("ft_ssl: read_data read");
            break;
        }
        tmp = *data_read;
        *data_read = malloc(bytes_read + total_bytes_read);
        if (!*data_read) {
            perror("ft_ssl: read_data malloc");
            if (tmp) {
                free(tmp);
            }
            exit(EXIT_FAILURE);
        }
        if (tmp) {
            ft_memcpy(*data_read, tmp, total_bytes_read);
            free(tmp);
        }
        ft_memcpy(*data_read + total_bytes_read, buf, bytes_read);
        total_bytes_read += bytes_read;
    }
    return total_bytes_read;
}

size_t read_file(char const* file_name, uint8_t** data_read)
{
    int fd;
    size_t bytes_read;

    fd = open(file_name, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "ft_ssl: %s: ", file_name);
        perror(NULL);
        return 0;
    }
    else {
        bytes_read = read_data(fd, data_read);
        if (close(fd) == -1) {
            fprintf(stderr, "ft_ssl: %s: ", file_name);
            perror(NULL);
        }
        return bytes_read;
    }
}