/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ssl.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tlecas <tlecas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/28 12:57:00 by tlecas            #+#    #+#             */
/*   Updated: 2023/07/31 20:42:46 by tlecas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_SSL_H
#define FT_SSL_H

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdint.h>
#include <limits.h>

#define READ_BUF_SIZE 4096
#define WRITE_BUF_SIZE 65536
#define SHA256_BLOCK_SIZE 64
#define SHA256_OUTPUT_SIZE 32
#define DES_BLOCK_SIZE 8
#define DES_ROUNDS 16
#define KEY_SIZE 8
#define SUB_KEY_SIZE 6
#define SALT_SIZE 8
#define SUBKEY_SIZE 6
#define PBKDF2_DEFAULT_ITERATIONS 10000
#define MAGIC_VALUE_SIZE 8

typedef enum e_bool
{
    false,
    true
} t_bool;

typedef struct s_flags
{
    const char* str;
    t_bool p;
    t_bool q;
    t_bool r;
    t_bool s;
} t_flags;

typedef struct s_base64_flags
{
    const char* i_str;
    const char* o_str;
    t_bool d;
    t_bool e;
    t_bool i;
    t_bool o;
} t_base64_flags;

typedef struct s_des_flags
{
    const char* i_str;
    const char* o_str;
    const char* k_str;
    const char* p_str;
    const char* s_str;
    const char* v_str;
    t_bool a;
    t_bool d;
    t_bool e;
    t_bool i;
    t_bool k;
    t_bool o;
    t_bool p;
    t_bool s;
    t_bool v;
} t_des_flags;

typedef struct s_hash
{
    uint8_t* hash;
    size_t hash_len;
} t_hash;

void md5(int, char const**);

void sha256(int, char const**);
void sha256_hash(uint8_t const*, size_t, uint8_t*);

void base64(int, char const**);
char* base64_encode(uint8_t const*, size_t);
size_t base64_decode(uint8_t const**, size_t, uint8_t**);

void des(int, char const**);
void des_ecb(int, char const**);
void des_cbc(int, char const**);

size_t read_file(char const*, uint8_t**);
size_t read_data(int, uint8_t**);

void write_file(char const*, uint8_t const*, size_t);
void write_data(int, uint8_t const*, size_t);

int parse_hash_flags(int, char const**, t_flags*);
void print_hash(char const*, char const*, uint8_t const*, size_t, t_flags,
    char const*);

void print_usage(void);
void print_invalid_command(const char*);
void print_invalid_parameter(const char*);
void print_invalid_flag(char const);
void print_invalid_s_flag_usage(void);
void print_invalid_salt_flag_usage(void);
void print_invalid_password_flag_usage(void);
void print_invalid_key_flag_usage(void);
void print_invalid_vector_flag_usage(void);
void print_invalid_filename_flag_usage(const char);
void print_invalid_input(void);

char* data_as_string(uint8_t*, size_t);
void* ft_memcpy(void*, const void*, size_t);
void* ft_memset(void*, int, size_t);
size_t ft_strlen(char const*);
int ft_strcmp(char const*, char const*);

uint32_t uint32_right_rotate(uint32_t, uint32_t);
uint32_t uint32_left_rotate(uint32_t, uint32_t);
uint32_t uint32_byte_swap(uint32_t);
uint64_t uint64_byte_swap(uint64_t);

#endif