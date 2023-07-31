/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   des.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/11/30 14:56:48 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/31 22:37:27 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ssl.h"

void array_assignment_by_xor(uint8_t* dest, uint8_t const* src, size_t n) {
    for (size_t i = 0; i < n; i++) {
        dest[i] ^= src[i];
    }
}

static void hmac_sha256(uint8_t* key, size_t key_size, uint8_t* text,
    size_t text_size, uint8_t* hmac) {
    uint8_t modified_key[SHA256_BLOCK_SIZE];
    uint8_t o_key_pad[SHA256_BLOCK_SIZE];
    uint8_t i_key_pad[SHA256_BLOCK_SIZE];
    uint8_t sha256_output_tmp[SHA256_OUTPUT_SIZE];
    uint8_t key_text_cat[SHA256_BLOCK_SIZE + text_size];
    uint8_t key_hash_cat[SHA256_BLOCK_SIZE + SHA256_OUTPUT_SIZE];

    ft_memset(modified_key, 0, sizeof(modified_key));
    if (key_size > SHA256_BLOCK_SIZE) {
        sha256_hash(key, key_size, modified_key);
        key_size = SHA256_OUTPUT_SIZE;
    }
    else {
        ft_memcpy(modified_key, key, key_size);
    }
    for (size_t i = 0; i < SHA256_BLOCK_SIZE; i++) {
        o_key_pad[i] = modified_key[i] ^ 0x5c;
        i_key_pad[i] = modified_key[i] ^ 0x36;
    }
    ft_memcpy(key_text_cat, i_key_pad, sizeof(i_key_pad));
    ft_memcpy(key_text_cat + sizeof(i_key_pad), text, text_size);
    sha256_hash(key_text_cat, sizeof(key_text_cat), sha256_output_tmp);
    ft_memcpy(key_hash_cat, o_key_pad, sizeof(o_key_pad));
    ft_memcpy(key_hash_cat + sizeof(o_key_pad), sha256_output_tmp,
        sizeof(sha256_output_tmp));
    sha256_hash(key_hash_cat, sizeof(key_hash_cat), hmac);
}

static void pbkdf2(char const* pwd, size_t pwd_size, uint8_t const* salt,
    size_t salt_size, size_t iter_count, uint8_t* key, size_t key_len,
    void(*prf)(), size_t prf_output_size) {
    size_t l;
    size_t r;
    uint8_t t[prf_output_size];
    uint8_t u[prf_output_size];
    uint8_t tmp_salt[salt_size + sizeof(uint32_t)];

    if (key_len > UINT32_MAX * prf_output_size) {
        fprintf(stderr, "derived key too long");
        exit(0);
    }
    l = key_len / prf_output_size;
    l += key_len % prf_output_size ? 1 : 0;
    r = key_len - (l - 1) * prf_output_size;
    for (size_t i = 1; i <= l; i++) {
        ft_memcpy(tmp_salt, salt, salt_size);
        for (size_t j = 0; j < sizeof(uint32_t); j++) {
            tmp_salt[salt_size + j] = ((uint32_t)i >> (24 - j * CHAR_BIT))
                & 0xff;
        }
        prf(pwd, pwd_size, tmp_salt, sizeof(tmp_salt), t);
        ft_memcpy(u, t, sizeof(u));
        for (size_t j = 2; j <= iter_count; j++) {
            prf(pwd, pwd_size, u, sizeof(u), u);
            array_assignment_by_xor(t, u, sizeof(t));
        }
        ft_memcpy(key + (i - 1) * prf_output_size, t, i == l ? r : sizeof(t));
    }
}

void swap(uint8_t* a, uint8_t* b) {
    if (a != b) {
        *a ^= *b;
        *b ^= *a;
        *a ^= *b;
    }
}

char bin_hex_value(uint8_t x) {
    char table[] = "0123456789ABCDEF";

    return table[x];
}

uint8_t hex_char_value(char c) {
    char table[] = "0123456789ABCDEF";

    for (size_t i = 0; i < sizeof(table); i++)
    {
        if (c == table[i]) {
            return i;
        }
    }
    return sizeof(table);
}

static void key_block_rotate(uint8_t* block, uint8_t amount) {
    uint8_t tmp_block[4];

    ft_memset(tmp_block, 0, sizeof(tmp_block));
    for (size_t i = 0; i < (sizeof(tmp_block) - 1); i++) {
        tmp_block[i] = block[i] << amount | block[(i + 1) % 4] >> (8 - amount);
    }
    tmp_block[3] = block[3] << amount | ((block[0] >> (4 - amount)) & 0xf0);
    ft_memcpy(block, tmp_block, sizeof(tmp_block));
}

static void s_boxes(uint8_t* block) {
    uint8_t table[8][4][16] = {
    { { 14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7 },
        { 0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8 },
        { 4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0 },
        { 15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13 } },
    { { 15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10 },
        { 3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5 },
        { 0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15 },
        { 13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9 } },
    { { 10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8 },
        { 13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1 },
        { 13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7 },
        { 1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12 } },
    { { 7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15 },
        { 13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9 },
        { 10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4 },
        { 3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14 } },
    { { 2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9 },
        { 14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6 },
        { 4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14 },
        { 11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3 } },
    { { 12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11 },
        { 10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8 },
        { 9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6 },
        { 4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13 } },
    { { 4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1 },
        { 13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6 },
        { 1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2 },
        { 6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12 } },
    { { 13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7 },
        { 1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2 },
        { 7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8 },
        { 2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11 } }
    };
    uint8_t tmp_block[4];

    tmp_block[0] = table[0][(block[0] & 1 << 7) >> 6 | (block[0] & 1 << 2) >> 2]
        [(block[0] & 0b1111 << 3) >> 3] << 4 |
        table[1][(block[0] & 1 << 1) | (block[1] & 1 << 4) >> 4]
        [(block[0] & 1) << 3 | (block[1] & 0b111 << 5) >> 5];
    tmp_block[1] = table[2][(block[1] & 1 << 3) >> 2 | (block[2] & 1 << 6) >> 6]
        [(block[1] & 0b111) << 1 | (block[2] & 1 << 7) >> 7] << 4 |
        table[3][(block[2] & 1 << 5) >> 4 | (block[2] & 1)]
        [(block[2] & 0b1111 << 1) >> 1];
    tmp_block[2] = table[4][(block[3] & 1 << 7) >> 6 | (block[3] & 1 << 2) >> 2]
        [(block[3] & 0b1111 << 3) >> 3] << 4 |
        table[5][(block[3] & 1 << 1) | (block[4] & 1 << 4) >> 4]
        [(block[3] & 1) << 3 | (block[4] & 0b111 << 5) >> 5];
    tmp_block[3] = table[6][(block[4] & 1 << 3) >> 2 | (block[5] & 1 << 6) >> 6]
        [(block[4] & 0b111) << 1 | (block[5] & 1 << 7) >> 7] << 4 |
        table[7][(block[5] & 1 << 5) >> 4 | (block[5] & 1)]
        [(block[5] & 0b1111 << 1) >> 1];
    ft_memcpy(block, tmp_block, sizeof(tmp_block));
}

static void permute(uint8_t* block, uint8_t* table, size_t table_size) {
    uint8_t tmp_block[table_size];

    ft_memset(tmp_block, 0, table_size);
    for (size_t i = 0; i < table_size * CHAR_BIT; i++) {
        if (table[i]) {
            tmp_block[i / CHAR_BIT] |= (block[(table[i] - 1) / CHAR_BIT] &
                (1 << (7 - (table[i] - 1) % CHAR_BIT))) >>
                (7 - (table[i] - 1) % CHAR_BIT) << (7 - i % CHAR_BIT);
        }
    }
    ft_memcpy(block, tmp_block, table_size);
}

static void permutated_choice_two(uint8_t* block) {
    uint8_t table[48] = { 14, 17, 11, 24, 1, 5, 3, 28,
        15, 6, 21, 10, 23, 19, 12, 4,
        26, 8, 16, 7, 27, 20, 13, 2,
        45, 56, 35, 41, 51, 59, 34, 44,
        55, 49, 37, 52, 48, 53, 43, 60,
        38, 57, 50, 46, 54, 40, 33, 36 };

    permute(block, table, 6);
}

static void permutated_choice_one(uint8_t* block) {
    uint8_t table[64] = { 57, 49, 41, 33, 25, 17, 9, 1,
        58, 50, 42, 34, 26, 18, 10, 2,
        59, 51, 43, 35, 27, 19, 11, 3,
        60, 52, 44, 36, 0, 0, 0, 0,
        63, 55, 47, 39, 31, 23, 15, 7,
        62, 54, 46, 38, 30, 22, 14, 6,
        61, 53, 45, 37, 29, 21, 13, 5,
        28, 20, 12, 4, 0, 0, 0, 0 };

    permute(block, table, 8);
}

static void permutation(uint8_t* block) {
    uint8_t table[32] = { 16, 7, 20, 21, 29, 12, 28, 17,
        1, 15, 23, 26, 5, 18, 31, 10,
        2, 8, 24, 14, 32, 27, 3, 9,
        19, 13, 30, 6, 22, 11, 4, 25 };

    permute(block, table, 4);
}

static void expansion(uint8_t* block) {
    uint8_t table[48] = { 32, 1, 2, 3, 4, 5,
        4, 5, 6, 7, 8, 9,
        8, 9, 10, 11, 12, 13,
        12, 13, 14, 15, 16, 17,
        16, 17, 18, 19, 20, 21,
        20, 21, 22, 23, 24, 25,
        24, 25, 26, 27, 28, 29,
        28, 29, 30, 31, 32, 1 };

    permute(block, table, 6);
}

static void final_permutation(uint8_t* block) {
    uint8_t table[64] = { 40, 8, 48, 16, 56, 24, 64, 32,
        39, 7, 47, 15, 55, 23, 63, 31,
        38, 6, 46, 14, 54, 22, 62, 30,
        37, 5, 45, 13, 53, 21, 61, 29,
        36, 4, 44, 12, 52, 20, 60, 28,
        35, 3, 43, 11, 51, 19, 59, 27,
        34, 2, 42, 10, 50, 18, 58, 26,
        33, 1, 41, 9, 49, 17, 57, 25 };

    permute(block, table, 8);
}

static void initial_permutation(uint8_t* block) {
    uint8_t table[64] = { 58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17, 9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7 };

    permute(block, table, 8);
}

static void feistel(uint8_t* half_block, uint8_t const* subkey) {
    expansion(half_block);
    for (size_t i = 0; i < SUBKEY_SIZE; i++) {
        half_block[i] ^= subkey[i];
    }
    s_boxes(half_block);
    permutation(half_block);
}

static void des_cipher(uint8_t* processed_data,
    uint8_t const subkeys[DES_ROUNDS][SUBKEY_SIZE]) {
    uint8_t tmp_data[6];

    initial_permutation(processed_data);
    for (size_t r = 0; r < DES_ROUNDS; r++) {
        ft_memcpy(tmp_data,
            processed_data + DES_BLOCK_SIZE / 2, DES_BLOCK_SIZE / 2);
        feistel(tmp_data, subkeys[r]);
        for (size_t j = 0; j < DES_BLOCK_SIZE / 2; j++) {
            processed_data[j] ^= tmp_data[j];
        }
        if (r < DES_ROUNDS - 1) {
            ft_memcpy(tmp_data, processed_data, DES_BLOCK_SIZE / 2);
            ft_memcpy(processed_data, processed_data + DES_BLOCK_SIZE / 2,
                DES_BLOCK_SIZE / 2);
            ft_memcpy(processed_data + DES_BLOCK_SIZE / 2,
                tmp_data, DES_BLOCK_SIZE / 2);
        }
    }
    final_permutation(processed_data);
}

static size_t check_pkcs5_padding(uint8_t* data, size_t block_size) {
    uint8_t padding_size;

    padding_size = *data;
    if (padding_size > block_size) {
        fprintf(stderr, "Padding of decoded data is incorrect.\n");
        exit(0);
    }
    for (size_t i = 1; i < padding_size; i++) {
        if (*(data - i) != padding_size) {
            fprintf(stderr, "Padding of decoded data is incorrect.\n");
            exit(0);
        }
    }
    return padding_size;
}

static void pkcs5_padding(size_t data_size, uint8_t* data, size_t block_size) {
    if (data_size % block_size) {
        for (size_t i = data_size; i % block_size; i++) {
            data[i] = block_size - data_size % block_size;
        }
    }
    else {
        for (size_t i = 0; i < block_size; i++) {
            data[data_size + i] = block_size;
        }
    }
}

static void generate_subkeys(uint8_t const* key,
    uint8_t subkeys[DES_ROUNDS][SUB_KEY_SIZE]) {
    uint8_t tmp_key[KEY_SIZE];
    uint8_t tmp_subkey[KEY_SIZE];
    uint8_t rotation_amount[16] = { 1, 1, 2, 2, 2, 2, 2, 2,
        1, 2, 2, 2, 2, 2, 2, 1 };

    ft_memcpy(tmp_key, key, sizeof(tmp_key));
    permutated_choice_one(tmp_key);
    for (size_t i = 0; i < DES_ROUNDS; i++) {
        key_block_rotate(tmp_key, rotation_amount[i]);
        key_block_rotate(tmp_key + 4, rotation_amount[i]);
        ft_memcpy(tmp_subkey, tmp_key, sizeof(tmp_key));
        permutated_choice_two(tmp_subkey);
        ft_memcpy(subkeys[i], tmp_subkey, SUBKEY_SIZE);
    }
}

static size_t des_cbc_mode(uint8_t const* input_data, size_t input_data_size,
    uint8_t** output_data, uint8_t const* key, uint8_t* iv,
    t_des_flags flags) {
    uint8_t subkeys[DES_ROUNDS][SUB_KEY_SIZE];
    size_t output_data_size;
    uint8_t tmp_iv[DES_BLOCK_SIZE];

    generate_subkeys(key, subkeys);
    if (!flags.d) {
        output_data_size = input_data_size + DES_BLOCK_SIZE
            - (input_data_size % DES_BLOCK_SIZE);
        *output_data = malloc(output_data_size);
        if (!(*output_data)) {
            perror("ft_ssl: des_cbc_mode output_data malloc");
            exit(EXIT_FAILURE);
        }
        ft_memcpy(*output_data, input_data, input_data_size);
        pkcs5_padding(input_data_size, *output_data, DES_BLOCK_SIZE);
    }
    else {
        for (size_t i = 0; i < DES_ROUNDS / 2; i++) {
            for (size_t j = 0; j < SUB_KEY_SIZE; j++)
            {
                swap(&(subkeys[i][j]), &(subkeys[DES_ROUNDS - i - 1][j]));
            }
        }
        output_data_size = input_data_size;
        *output_data = malloc(output_data_size);
        ft_memcpy(*output_data, input_data, input_data_size);
    }
    if (!flags.d) {
        for (size_t i = 0; i < output_data_size / DES_BLOCK_SIZE; i++) {
            for (size_t j = 0; j < DES_BLOCK_SIZE; j++)
            {
                (*output_data)[i * DES_BLOCK_SIZE + j] ^= iv[j];
            }
            des_cipher((*output_data) + i * DES_BLOCK_SIZE, subkeys);
            for (size_t j = 0; j < DES_BLOCK_SIZE; j++)
            {
                iv[j] = (*output_data)[i * DES_BLOCK_SIZE + j];
            }
        }
    }
    if (flags.d) {
        for (size_t i = 0; i < output_data_size / DES_BLOCK_SIZE; i++) {
            for (size_t j = 0; j < DES_BLOCK_SIZE; j++)
            {
                tmp_iv[j] = iv[j];
                iv[j] = (*output_data)[i * DES_BLOCK_SIZE + j];
            }
            des_cipher((*output_data) + i * DES_BLOCK_SIZE, subkeys);
            for (size_t j = 0; j < DES_BLOCK_SIZE; j++)
            {
                (*output_data)[i * DES_BLOCK_SIZE + j] ^= tmp_iv[j];
            }
        }
        output_data_size -= check_pkcs5_padding((*output_data)
            + output_data_size - 1,
            DES_BLOCK_SIZE);
    }
    return output_data_size;
}

static size_t des_ecb_mode(uint8_t const* input_data, size_t input_data_size,
    uint8_t** output_data, uint8_t const* key, t_des_flags flags) {
    uint8_t subkeys[DES_ROUNDS][SUB_KEY_SIZE];
    size_t output_data_size;

    generate_subkeys(key, subkeys);
    if (!flags.d) {
        output_data_size = input_data_size + DES_BLOCK_SIZE
            - (input_data_size % DES_BLOCK_SIZE);
        *output_data = malloc(output_data_size);
        if (!(*output_data)) {
            perror("ft_ssl: des_ecb_mode output_data malloc");
            exit(EXIT_FAILURE);
        }
        ft_memcpy(*output_data, input_data, input_data_size);
        pkcs5_padding(input_data_size, *output_data, DES_BLOCK_SIZE);
    }
    else {
        for (size_t i = 0; i < DES_ROUNDS / 2; i++) {
            for (size_t j = 0; j < SUB_KEY_SIZE; j++)
            {
                swap(&(subkeys[i][j]), &(subkeys[DES_ROUNDS - i - 1][j]));
            }
        }
        output_data_size = input_data_size;
        *output_data = malloc(output_data_size);
        ft_memcpy(*output_data, input_data, input_data_size);
    }
    for (size_t i = 0; i < output_data_size / DES_BLOCK_SIZE; i++) {
        des_cipher((*output_data) + i * DES_BLOCK_SIZE, subkeys);
    }
    if (flags.d) {
        output_data_size -= check_pkcs5_padding((*output_data) + output_data_size - 1,
            DES_BLOCK_SIZE);
    }
    return output_data_size;
}

static int parse_des_flags(int argc, char const* argv[],
    t_des_flags* flags) {
    int arg_inc;
    int tmp;

    for (arg_inc = 2; arg_inc < argc && argv[arg_inc][0] == '-'; arg_inc++) {
        tmp = arg_inc;
        for (size_t i = 1; argv[arg_inc][i]; i++)
        {
            switch (argv[arg_inc][i]) {
            case 'a':
                flags->a = true;
                break;
            case 'd':
                flags->d = true;
                break;
            case 'e':
                flags->e = true;
                break;
            case 'i':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->i = true;
                flags->i_str = argv[tmp];
                break;
            case 'k':
                if (!(argv[++tmp])) {
                    print_invalid_key_flag_usage();
                    return 0;
                }
                flags->k = true;
                flags->k_str = argv[tmp];
                break;
            case 'o':
                if (!(argv[++tmp])) {
                    print_invalid_filename_flag_usage(argv[arg_inc][i]);
                    return 0;
                }
                flags->o = true;
                flags->o_str = argv[tmp];
                break;
            case 'p':
                if (!(argv[++tmp])) {
                    print_invalid_password_flag_usage();
                    return 0;
                }
                flags->p = true;
                flags->p_str = argv[tmp];
                break;
            case 's':
                if (!(argv[++tmp])) {
                    print_invalid_salt_flag_usage();
                    return 0;
                }
                flags->s = true;
                flags->s_str = argv[tmp];
                break;
            case 'v':
                if (!(argv[++tmp])) {
                    print_invalid_vector_flag_usage();
                    return 0;
                }
                flags->v = true;
                flags->v_str = argv[tmp];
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

static void hex_argument_padding(const char* arg, uint8_t* padded_arg,
    size_t padded_arg_size) {
    size_t i;

    i = 0;
    ft_memset(padded_arg, 0, padded_arg_size);
    ft_memcpy(padded_arg, arg, ft_strlen(arg) <= padded_arg_size ?
        ft_strlen(arg) : padded_arg_size);
    while (i < ft_strlen(arg) && i < padded_arg_size) {
        if (padded_arg[i] >= 'a' && padded_arg[i] <= 'f') {
            padded_arg[i] -= 'a' - 'A';
        }
        if ((padded_arg[i] < 'A' | padded_arg[i] > 'F') &
            (padded_arg[i] < '0' | padded_arg[i] > '9')) {
            fprintf(stderr, "Invalid hex value: '%c' in hex string \"%s\"\n",
                padded_arg[i], arg);
            exit(0);
        }
        i++;
    }
    while (i < padded_arg_size) {
        padded_arg[i++] = '0';
    }
}

static void hex_str_to_binary(uint8_t* hex_str, uint8_t* bin, size_t bin_size) {
    for (size_t i = 0; i < bin_size; i++) {
        bin[i] = (hex_char_value(hex_str[i * 2]) << 4) |
            (hex_char_value(hex_str[i * 2 + 1]));
    }

}

static void key_from_password(uint8_t key[8], uint8_t* salt, t_des_flags flags,
    const char* pwd, uint8_t** file_data, size_t* file_size) {
    int fd;
    uint8_t salt_str[SALT_SIZE * 2];
    uint8_t* tmp;


    if (flags.s) {
        hex_argument_padding(flags.s_str, salt_str, sizeof(salt_str));
        hex_str_to_binary(salt_str, salt, sizeof(salt));
    }
    else if (flags.d) {
        if ((*file_data)[0] == 'S' && (*file_data)[1] == 'a' &&
            (*file_data)[2] == 'l' && (*file_data)[3] == 't' &&
            (*file_data)[4] == 'e' && (*file_data)[5] == 'd' &&
            (*file_data)[6] == '_' && (*file_data)[7] == '_') {
            ft_memcpy(salt, (*file_data) + MAGIC_VALUE_SIZE, SALT_SIZE);
            *file_size = (*file_size) - MAGIC_VALUE_SIZE - SALT_SIZE;
            tmp = malloc(*file_size);
            if (!tmp) {
                perror("ft_ssl: des malloc");
                exit(EXIT_FAILURE);
            }
            ft_memcpy(tmp, (*file_data) + MAGIC_VALUE_SIZE + SALT_SIZE,
                *file_size);
            free(*file_data);
            *file_data = tmp;
        }
    }
    else {
        if ((fd = open("/dev/urandom", O_RDONLY)) == -1) {
            fprintf(stderr, "ft_ssl: /dev/urandom: ");
            perror(NULL);
            exit(0);
        }
        if (read(fd, salt, sizeof(salt)) == -1) {
            perror("ft_ssl: key_from_password read");
            exit(0);
        }
        if (close(fd) == -1) {
            fprintf(stderr, "ft_ssl: /dev/urandom: ");
            perror(NULL);
            exit(0);
        }
    }
    pbkdf2(pwd, ft_strlen(pwd), salt, sizeof(salt), PBKDF2_DEFAULT_ITERATIONS,
        key, KEY_SIZE, hmac_sha256, SHA256_OUTPUT_SIZE);
}

static void iv_as_argument(uint8_t iv[DES_BLOCK_SIZE], t_des_flags flags) {
    uint8_t iv_str[DES_BLOCK_SIZE * 2];

    hex_argument_padding(flags.v_str, iv_str, sizeof(iv_str));
    hex_str_to_binary(iv_str, iv, DES_BLOCK_SIZE);
}

static void key_as_argument(uint8_t key[KEY_SIZE], t_des_flags flags) {
    uint8_t key_str[KEY_SIZE * 2];

    hex_argument_padding(flags.k_str, key_str, sizeof(key_str));
    hex_str_to_binary(key_str, key, KEY_SIZE);
}

void des_cbc(int argc, char const* argv[]) {
    uint8_t key[KEY_SIZE];
    uint8_t iv[DES_BLOCK_SIZE];
    t_des_flags flags;
    uint8_t* file_data;
    size_t file_size;
    uint8_t* output;
    size_t  output_size;
    uint8_t* tmp;
    char* str;
    uint8_t salt[SALT_SIZE];


    ft_memset(&flags, 0, sizeof(flags));
    if (!parse_des_flags(argc, argv, &flags)) {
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
        if (flags.a && flags.d) {
            file_size = base64_decode((uint8_t const**)&file_data, file_size,
                &tmp);
            free(file_data);
            file_data = tmp;
        }
    }
    else {
        return;
    }
    if (flags.k) {
        key_as_argument(key, flags);
    }
    else if (flags.p) {
        key_from_password(key, salt, flags, flags.p_str, &file_data,
            &file_size);
    }
    else {
        key_from_password(key, salt, flags,
            getpass("Enter des-cbc encryption password:"), &file_data,
            &file_size);
    }
    if (flags.v) {
        iv_as_argument(iv, flags);
    }
    if (file_data) {
        output_size = des_cbc_mode(file_data, file_size, &output, key, iv,
            flags);
        if (!(flags.s) && !(flags.d) && !(flags.k)) {
            tmp = malloc(output_size + MAGIC_VALUE_SIZE + SALT_SIZE);
            if (!tmp) {
                perror("ft_ssl: des-cbc malloc");
                exit(EXIT_FAILURE);
            }
            ft_memcpy(tmp, "Salted__", MAGIC_VALUE_SIZE);
            ft_memcpy(tmp + MAGIC_VALUE_SIZE, salt, SALT_SIZE);
            ft_memcpy(tmp + MAGIC_VALUE_SIZE + SALT_SIZE, output, output_size);
            output_size += (MAGIC_VALUE_SIZE + SALT_SIZE);
            free(output);
            output = tmp;
        }
        free(file_data);
        if (flags.a && !(flags.d)) {
            str = base64_encode(output, output_size);
            if (flags.o) {
                write_file(flags.o_str, (uint8_t*)str, ft_strlen(str));
            }
            else {
                printf("%s", str);
            }
            free(str);
        }
        else if (flags.o) {
            write_file(flags.o_str, output, output_size);
        }
        else {
            write_data(STDOUT_FILENO, output, output_size);
        }
        free(output);
    }
}

void des_ecb(int argc, char const* argv[]) {
    uint8_t key[KEY_SIZE];
    t_des_flags flags;
    uint8_t* file_data;
    size_t file_size;
    uint8_t* output;
    size_t  output_size;
    uint8_t* tmp;
    char* str;
    uint8_t salt[SALT_SIZE];


    ft_memset(&flags, 0, sizeof(flags));
    if (!parse_des_flags(argc, argv, &flags)) {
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
        if (flags.a && flags.d) {
            file_size = base64_decode((uint8_t const**)&file_data, file_size,
                &tmp);
            free(file_data);
            file_data = tmp;
        }
    }
    else {
        return;
    }
    if (flags.k) {
        key_as_argument(key, flags);
    }
    else if (flags.p) {
        key_from_password(key, salt, flags, flags.p_str, &file_data,
            &file_size);
    }
    else {
        key_from_password(key, salt, flags,
            getpass("Enter des-cbc encryption password:"), &file_data,
            &file_size);
    }
    if (file_data) {
        output_size = des_ecb_mode(file_data, file_size, &output, key, flags);
        if (!(flags.s) && !(flags.d) && !(flags.k)) {
            tmp = malloc(output_size + MAGIC_VALUE_SIZE + SALT_SIZE);
            if (!tmp) {
                perror("ft_ssl: des malloc");
                exit(EXIT_FAILURE);
            }
            ft_memcpy(tmp, "Salted__", MAGIC_VALUE_SIZE);
            ft_memcpy(tmp + MAGIC_VALUE_SIZE, salt, SALT_SIZE);
            ft_memcpy(tmp + MAGIC_VALUE_SIZE + SALT_SIZE, output, output_size);
            output_size += (MAGIC_VALUE_SIZE + SALT_SIZE);
            free(output);
            output = tmp;
        }
        free(file_data);
        if (flags.a && !(flags.d)) {
            str = base64_encode(output, output_size);
            if (flags.o) {
                write_file(flags.o_str, (uint8_t*)str, ft_strlen(str));
            }
            else {
                printf("%s", str);
            }
            free(str);
        }
        else if (flags.o) {
            write_file(flags.o_str, output, output_size);
        }
        else {
            write_data(STDOUT_FILENO, output, output_size);
        }
        free(output);
    }
}

void des(int argc, char const* argv[]) {
    des_ecb(argc, argv);
}