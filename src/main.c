/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/28 12:51:31 by tlecas            #+#    #+#             */
/*   Updated: 2021/12/10 13:08:08 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

static int parse_command(char const* command) {
    static const char* lookuptable[] = { "md5", "sha256", "base64", "des",
        "des-ecb", "des-cbc" };

    for (size_t i = 0; i < sizeof(lookuptable) / sizeof(char*); i++) {
        if (ft_strcmp(lookuptable[i], command) == 0) {
            return i;
        }
    }
    return (-1);
}

int main(int argc, char const* argv[]) {
    int command;
    static void (* const pf[])(int, char const**) = { md5, sha256, base64, des,
        des_ecb, des_cbc };

    if (argc <= 1) {
        print_usage();
    }
    else if ((command = parse_command(argv[1])) == -1 ||
        (size_t)command >= sizeof(pf) / sizeof(void*)) {
        print_invalid_command(argv[1]);
    }
    else {
        (*pf[command])(argc, argv);
    }
    return 0;
}