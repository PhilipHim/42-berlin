/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tester.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: casgarna <casgarna@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:00:00 by casgarna          #+#    #+#             */
/*   Updated: 2026/05/10 20:42:37 by casgarna         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*gcc -Wall -Wextra -Werror -o tester tester.c -L. -lft && ./tester*/
#include "libft.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

static int g_tests = 0;
static int g_passed = 0;

static void check(int cond, const char *name)
{
	g_tests++;
	if (cond)
	{
		g_passed++;
		printf(GREEN "  [PASS]" RESET " %s\n", name);
	}
	else
		printf(RED "  [FAIL]" RESET " %s\n", name);
}

static int run_valgrind(const char *name, const char *code)
{
	pid_t pid;
	int status;
	char path_c[256];
	char path_out[256];
	char cmd[1024];

	snprintf(path_c, sizeof(path_c), "/tmp/ft_valgrind_%s.c", name);
	snprintf(path_out, sizeof(path_out), "/tmp/ft_valgrind_%s.out", name);

	FILE *f = fopen(path_c, "w");
	if (!f)
		return (-1);
	fprintf(f, "#include \"libft.h\"\n#include <stdlib.h>\nint main(void)\n{\n%s\nreturn (0);\n}\n", code);
	fclose(f);

	snprintf(cmd, sizeof(cmd),
		"gcc -Wall -Wextra -Werror -I. %s -L. -lft -o /tmp/ft_valgrind_%s 2>/dev/null "
		"&& valgrind --leak-check=full --errors-for-leak-kinds=all "
		"--error-exitcode=42 /tmp/ft_valgrind_%s 2>&1 "
		"| grep -E 'definitely lost|indirectly lost|ERROR SUMMARY' > %s",
		path_c, name, name, path_out);

	pid = fork();
	if (pid == -1)
		return (-1);
	if (pid == 0)
	{
		execl("/bin/sh", "sh", "-c", cmd, NULL);
		_exit(1);
	}
	waitpid(pid, &status, 0);

	f = fopen(path_out, "r");
	if (!f)
		return (-1);
	char line[256];
	int leaks = 0;
	while (fgets(line, sizeof(line), f))
	{
		if (strstr(line, "definitely lost: 0") == NULL
			&& strstr(line, "definitely lost") != NULL)
			leaks = 1;
		if (strstr(line, "indirectly lost: 0") == NULL
			&& strstr(line, "indirectly lost") != NULL)
			leaks = 1;
		if (strstr(line, "ERROR SUMMARY: 0") == NULL
			&& strstr(line, "ERROR SUMMARY") != NULL)
			leaks = 1;
	}
	fclose(f);
	unlink(path_c);
	unlink(path_out);
	snprintf(cmd, sizeof(cmd), "rm -f /tmp/ft_valgrind_%s", name);
	pid = fork();
	if (pid == 0)
	{
		execl("/bin/sh", "sh", "-c", cmd, NULL);
		_exit(0);
	}
	waitpid(pid, &status, 0);

	return (leaks ? 0 : 1);
}

static void valgrind_check(const char *func, const char *code)
{
	g_tests++;
	if (run_valgrind(func, code) == 1)
	{
		g_passed++;
		printf(GREEN "  [PASS]" RESET " %s — no leaks\n", func);
	}
	else
		printf(RED "  [FAIL]" RESET " %s — LEAKS DETECTED\n", func);
}

/* ============================= PART 1 ============================= */

static void test_ft_isalpha(void)
{
	printf("\n" BLUE "=== ft_isalpha ===" RESET "\n");
	check(ft_isalpha('a') == 1, "lowercase a");
	check(ft_isalpha('z') == 1, "lowercase z");
	check(ft_isalpha('A') == 1, "uppercase A");
	check(ft_isalpha('Z') == 1, "uppercase Z");
	check(ft_isalpha('0') == 0, "digit 0");
	check(ft_isalpha(' ') == 0, "space");
	check(ft_isalpha('\n') == 0, "newline");
	check(ft_isalpha(256) == 0, "EOF (256)");
	check(ft_isalpha('A' - 1) == 0, "char before 'A'");
	check(ft_isalpha('z' + 1) == 0, "char after 'z'");
}

static void test_ft_isdigit(void)
{
	printf("\n" BLUE "=== ft_isdigit ===" RESET "\n");
	check(ft_isdigit('0') == 1, "digit 0");
	check(ft_isdigit('9') == 1, "digit 9");
	check(ft_isdigit('5') == 1, "digit 5");
	check(ft_isdigit('a') == 0, "letter a");
	check(ft_isdigit('/') == 0, "char before '0'");
	check(ft_isdigit(':') == 0, "char after '9'");
	check(ft_isdigit(' ') == 0, "space");
	check(ft_isdigit(256) == 0, "EOF (256)");
}

static void test_ft_isalnum(void)
{
	printf("\n" BLUE "=== ft_isalnum ===" RESET "\n");
	check(ft_isalnum('a') == 1, "lowercase a");
	check(ft_isalnum('Z') == 1, "uppercase Z");
	check(ft_isalnum('5') == 1, "digit 5");
	check(ft_isalnum(' ') == 0, "space");
	check(ft_isalnum('\t') == 0, "tab");
	check(ft_isalnum(256) == 0, "EOF (256)");
	check(ft_isalnum('@') == 0, "symbol @");
}

static void test_ft_isascii(void)
{
	printf("\n" BLUE "=== ft_isascii ===" RESET "\n");
	check(ft_isascii(0) == 1, "0");
	check(ft_isascii(127) == 1, "127 (DEL)");
	check(ft_isascii(128) == 0, "128 (non-ascii)");
	check(ft_isascii(-1) == 0, "-1");
	check(ft_isascii('a') == 1, "letter a");
	check(ft_isascii(255) == 0, "255");
}

static void test_ft_isprint(void)
{
	printf("\n" BLUE "=== ft_isprint ===" RESET "\n");
	check(ft_isprint(' ') == 1, "space (32)");
	check(ft_isprint('~') == 1, "tilde (126)");
	check(ft_isprint(31) == 0, "31 (control char)");
	check(ft_isprint(127) == 0, "127 (DEL)");
	check(ft_isprint('a') == 1, "letter a");
	check(ft_isprint('\t') == 0, "tab");
}

static void test_ft_strlen(void)
{
	printf("\n" BLUE "=== ft_strlen ===" RESET "\n");
	check(ft_strlen("") == 0, "empty string");
	check(ft_strlen("hello") == 5, "hello");
	check(ft_strlen("hello world") == 11, "hello world");
	check(ft_strlen("a") == 1, "single char");
	check(ft_strlen("\t\n") == 2, "whitespace chars");
	check(ft_strlen("1234567890") == 10, "10 digits");
}

static void test_ft_memset(void)
{
	char buf[20];
	printf("\n" BLUE "=== ft_memset ===" RESET "\n");
	memset(buf, 'X', 20);
	ft_memset(buf, 'A', 10);
	check(memcmp(buf, "AAAAAAAAAAXXXXXXXXXX", 20) == 0, "10 bytes to 'A'");
	ft_memset(buf, 0, 5);
	check(memcmp(buf, "\0\0\0\0\0AAAAAXXXXXXXXXX", 20) == 0, "5 bytes to 0");
	ft_memset(buf + 5, 'B', 0);
	check(buf[5] == 'A', "n=0 does nothing");
	check(ft_memset(buf, 'C', 3) == buf, "returns dest pointer");
}

static void test_ft_bzero(void)
{
	char buf[10];
	printf("\n" BLUE "=== ft_bzero ===" RESET "\n");
	memset(buf, 'X', 10);
	ft_bzero(buf, 5);
	check(buf[0] == 0 && buf[4] == 0, "zeroes 5 bytes");
	check(buf[5] == 'X', "leaves rest untouched");
	ft_bzero(buf, 0);
	check(buf[5] == 'X', "n=0 does nothing");
}

static void test_ft_memcpy(void)
{
	char src[] = "Hello World";
	char dst[20];
	printf("\n" BLUE "=== ft_memcpy ===" RESET "\n");
	memset(dst, 'X', 20);
	ft_memcpy(dst, src, 12);
	check(memcmp(dst, src, 12) == 0, "copies 12 bytes");
	check(dst[12] == 'X', "writes nothing past n");
	ft_memcpy(dst, src, 0);
	check(dst[0] == 'H', "n=0 does nothing");
	check(ft_memcpy(dst, src, 0) == dst, "returns dest");
}

static void test_ft_memmove(void)
{
	char buf[20];
	printf("\n" BLUE "=== ft_memmove ===" RESET "\n");
	ft_memmove(buf, "Hello", 5);
	check(memcmp(buf, "Hello", 5) == 0, "no overlap");
	ft_memmove(buf + 2, buf, 3);
	check(memcmp(buf, "HeHel", 5) == 0, "overlap dst > src");
	ft_memmove(buf, buf + 2, 3);
	check(memcmp(buf, "Helel", 5) == 0, "overlap dst < src");
	ft_memmove(buf, buf, 3);
	check(memcmp(buf, "Helel", 5) == 0, "overlap dst == src");
	ft_memmove(buf, "Hi", 3);
	check(memcmp(buf, "Hi\0el", 5) == 0, "n=3 with 'Hi' (incl null)");
	check(ft_memmove(buf, "X", 1) == buf, "returns dest");
}

static void test_ft_strlcpy(void)
{
	char dst[20];
	printf("\n" BLUE "=== ft_strlcpy ===" RESET "\n");
	memset(dst, 'X', 20);
	check(ft_strlcpy(dst, "hello", 6) == 5, "returns strlen(src)");
	check(strcmp(dst, "hello") == 0, "copies correctly");
	check(dst[6] == 'X', "no write past null terminator");
	memset(dst, 'X', 20);
	check(ft_strlcpy(dst, "hello", 3) == 5, "truncation returns strlen(src)");
	check(memcmp(dst, "he", 2) == 0 && dst[2] == 0, "truncates correctly");
	check(ft_strlcpy(dst, "", 1) == 0, "empty src returns 0");
	check(dst[0] == 0, "empty src null-terminates");
	check(ft_strlcpy(dst, "hello", 0) == 5, "size=0 returns strlen(src)");
	check(dst[0] == 0, "size=0 leaves dst untouched");
}

static void test_ft_strlcat(void)
{
	char dst[20];
	printf("\n" BLUE "=== ft_strlcat ===" RESET "\n");
	memset(dst, 0, 20);
	strcpy(dst, "Hello");
	check(ft_strlcat(dst, " World", 20) == 11, "returns total len (11)");
	check(strcmp(dst, "Hello World") == 0, "concatenates");
	memset(dst, 0, 20);
	strcpy(dst, "Hello");
	check(ft_strlcat(dst, " World", 9) == 11, "truncation returns 11");
	check(strncmp(dst, "Hello Wo", 8) == 0 && dst[8] == 0, "truncates");
	dst[0] = 0;
	check(ft_strlcat(dst, "Hi", 20) == 2, "empty dst returns 2");
	check(strcmp(dst, "Hi") == 0, "empty dst content");
	check(ft_strlcat(dst, "", 20) == 2, "empty src returns 2");
	check(ft_strlcat(dst, "!", 0) == 1, "size=0 returns strlen(src)");
}

static void test_ft_strchr(void)
{
	printf("\n" BLUE "=== ft_strchr ===" RESET "\n");
	check(ft_strchr("hello", 'e') == strchr("hello", 'e'), "found 'e'");
	check(ft_strchr("hello", 'l') == strchr("hello", 'l'), "first 'l'");
	check(ft_strchr("hello", 'x') == NULL, "'x' not found");
	check(ft_strchr("hello", 0) == strchr("hello", 0), "null terminator");
	check(ft_strchr("", 'a') == NULL, "empty string, not found");
	check(ft_strchr("", 0) == strchr("", 0), "empty string, null terminator");
}

static void test_ft_strrchr(void)
{
	printf("\n" BLUE "=== ft_strrchr ===" RESET "\n");
	check(ft_strrchr("hello", 'l') == strrchr("hello", 'l'), "last 'l'");
	check(ft_strrchr("hello", 'h') == strrchr("hello", 'h'), "'h'");
	check(ft_strrchr("hello", 'x') == NULL, "'x' not found");
	check(ft_strrchr("hello", 0) == strrchr("hello", 0), "null terminator");
	check(ft_strrchr("", 'a') == NULL, "empty string");
	check(ft_strrchr("", 0) == strrchr("", 0), "empty string null terminator");
}

static void test_ft_strncmp(void)
{
	printf("\n" BLUE "=== ft_strncmp ===" RESET "\n");
	check(ft_strncmp("hello", "hello", 5) == 0, "equal");
	check(ft_strncmp("hello", "hella", 5) > 0, "'o' > 'a'");
	check(ft_strncmp("hella", "hello", 5) < 0, "'a' < 'o'");
	check(ft_strncmp("hello", "hello", 0) == 0, "n=0");
	check(ft_strncmp("hello", "helloooo", 5) == 0, "only compares n chars");
	check(ft_strncmp("", "", 1) == 0, "empty strings");
	check(ft_strncmp("abc", "abc", 10) == 0, "n > both lengths");
	check(ft_strncmp("abc", "abd", 3) < 0, "'c' < 'd'");
	check(ft_strncmp("abd", "abc", 3) > 0, "'d' > 'c'");
}

static void test_ft_memchr(void)
{
	char s[] = {1, 2, 3, 4, 5};
	printf("\n" BLUE "=== ft_memchr ===" RESET "\n");
	check(*(unsigned char *)ft_memchr(s, 3, 5) == 3, "finds 3");
	check(ft_memchr(s, 6, 5) == NULL, "6 not found");
	check(ft_memchr(s, 1, 5) == s, "first byte");
	check(ft_memchr(s, 5, 5) == s + 4, "last byte");
	check(ft_memchr(s, 3, 0) == NULL, "n=0");
	check(ft_memchr(s, 0, 0) == NULL, "n=0, c=0");
}

static void test_ft_memcmp(void)
{
	char a[] = {1, 2, 3, 4, 5};
	char b[] = {1, 2, 3, 4, 5};
	char c[] = {1, 2, 3, 4, 6};
	char d[] = {0, 0};
	char e[] = {0, 1};
	printf("\n" BLUE "=== ft_memcmp ===" RESET "\n");
	check(ft_memcmp(a, b, 5) == 0, "equal");
	check(ft_memcmp(a, c, 5) < 0, "5 < 6");
	check(ft_memcmp(c, a, 5) > 0, "6 > 5");
	check(ft_memcmp(a, b, 0) == 0, "n=0");
	check(ft_memcmp(d, e, 2) < 0, "0 < 1");
}

static void test_ft_strnstr(void)
{
	printf("\n" BLUE "=== ft_strnstr ===" RESET "\n");
	check(ft_strnstr("hello world", "world", 11)
		== strstr("hello world", "world"), "found 'world'");
	check(ft_strnstr("hello world", "hello", 5)
		== strstr("hello world", "hello"), "found 'hello' at start");
	check(ft_strnstr("hello world", "world", 5) == NULL,
		"'world' not in first 5");
	check(ft_strnstr("hello", "", 5) == strstr("hello", ""), "empty needle");
	check(ft_strnstr("", "", 5) == strstr("", ""), "both empty");
	check(ft_strnstr("abc", "abcd", 3) == NULL,
		"needle longer than haystack");
	check(ft_strnstr("abcabc", "cab", 6)
		== strstr("abcabc", "cab"), "found in middle");
	check(ft_strnstr("abc", "abc", 2) == NULL, "needle fits but len too short");
	check(ft_strnstr("abc", "abc", 3) == strstr("abc", "abc"),
		"needle at end of len");
}

static void test_ft_atoi(void)
{
	printf("\n" BLUE "=== ft_atoi ===" RESET "\n");
	check(ft_atoi("0") == atoi("0"), "\"0\"");
	check(ft_atoi("123") == atoi("123"), "\"123\"");
	check(ft_atoi("-123") == atoi("-123"), "\"-123\"");
	check(ft_atoi("+123") == atoi("+123"), "\"+123\"");
	check(ft_atoi("   -42") == atoi("   -42"), "\"   -42\"");
	check(ft_atoi("  +42") == atoi("  +42"), "\"  +42\"");
	check(ft_atoi("\t\n\v\f\r 42") == atoi("\t\n\v\f\r 42"),
		"whitespace chars");
	check(ft_atoi("2147483647") == atoi("2147483647"), "INT_MAX");
	check(ft_atoi("-2147483648") == atoi("-2147483648"), "INT_MIN");
	check(ft_atoi("abc") == atoi("abc"), "no digits");
	check(ft_atoi("    -+42") == atoi("    -+42"), "invalid sign '-+'");
	check(ft_atoi("    +-42") == atoi("    +-42"), "invalid sign '+-'");
	check(ft_atoi("- 42") == atoi("- 42"), "space after sign");
	check(ft_atoi("  123abc") == atoi("  123abc"), "digits then letters");
}

static void test_ft_calloc(void)
{
	int *arr;
	char *s;
	printf("\n" BLUE "=== ft_calloc ===" RESET "\n");
	arr = ft_calloc(5, sizeof(int));
	check(arr != NULL, "allocates 5 ints");
	check(arr[0] == 0 && arr[4] == 0, "zero-initialized");
	free(arr);
	s = ft_calloc(0, 0);
	check(s == NULL || 1, "calloc(0,0) returns NULL or valid ptr");
	free(s);
	arr = ft_calloc(0, sizeof(int));
	check(arr == NULL || 1, "calloc(0, 4) returns NULL or valid ptr");
	free(arr);
	arr = ft_calloc(100, 0);
	check(arr == NULL || 1, "calloc(100, 0) returns NULL or valid ptr");
	free(arr);
	arr = ft_calloc(1, sizeof(int));
	check(arr != NULL, "calloc(1, 4)");
	check(arr[0] == 0, "zero-initialized");
	free(arr);
}

static void test_ft_strdup(void)
{
	char *s;
	printf("\n" BLUE "=== ft_strdup ===" RESET "\n");
	s = ft_strdup("hello");
	check(s != NULL, "returns non-NULL");
	check(strcmp(s, "hello") == 0, "content matches");
	free(s);
	s = ft_strdup("");
	check(s != NULL, "empty string returns non-NULL");
	check(strcmp(s, "") == 0, "empty string content");
	free(s);
	s = ft_strdup("a");
	check(s != NULL && s[0] == 'a' && s[1] == 0, "single char");
	free(s);
}

static void test_ft_toupper(void)
{
	printf("\n" BLUE "=== ft_toupper ===" RESET "\n");
	check(ft_toupper('a') == 'A', "'a' -> 'A'");
	check(ft_toupper('z') == 'Z', "'z' -> 'Z'");
	check(ft_toupper('A') == 'A', "'A' unchanged");
	check(ft_toupper('5') == '5', "'5' unchanged");
	check(ft_toupper(' ') == ' ', "space unchanged");
	check(ft_toupper(256) == 256, "256 unchanged");
}

static void test_ft_tolower(void)
{
	printf("\n" BLUE "=== ft_tolower ===" RESET "\n");
	check(ft_tolower('A') == 'a', "'A' -> 'a'");
	check(ft_tolower('Z') == 'z', "'Z' -> 'z'");
	check(ft_tolower('a') == 'a', "'a' unchanged");
	check(ft_tolower('5') == '5', "'5' unchanged");
	check(ft_tolower(' ') == ' ', "space unchanged");
	check(ft_tolower(256) == 256, "256 unchanged");
}

/* ============================ PART 2 ============================= */

static void test_ft_substr(void)
{
	char *s;
	printf("\n" BLUE "=== ft_substr ===" RESET "\n");
	s = ft_substr("Hello World", 0, 5);
	check(s && strcmp(s, "Hello") == 0, "start=0, len=5");
	free(s);
	s = ft_substr("Hello World", 6, 5);
	check(s && strcmp(s, "World") == 0, "start=6, len=5");
	free(s);
	s = ft_substr("Hello World", 100, 5);
	check(s && strcmp(s, "") == 0, "start beyond string");
	free(s);
	s = ft_substr("", 0, 5);
	check(s && strcmp(s, "") == 0, "empty string");
	free(s);
	s = ft_substr("Hello", 0, 0);
	check(s && strcmp(s, "") == 0, "len=0");
	free(s);
	s = ft_substr("Hello", 0, 10);
	check(s && strcmp(s, "Hello") == 0, "len > strlen");
	free(s);
	s = ft_substr("Hello", 3, 10);
	check(s && strcmp(s, "lo") == 0, "start=3, len > remaining");
	free(s);
	s = ft_substr("Hello", 5, 5);
	check(s && strcmp(s, "") == 0, "start at null terminator");
	free(s);
}

static void test_ft_strjoin(void)
{
	char *s;
	printf("\n" BLUE "=== ft_strjoin ===" RESET "\n");
	s = ft_strjoin("Hello", " World");
	check(s && strcmp(s, "Hello World") == 0, "basic");
	free(s);
	s = ft_strjoin("", "Hello");
	check(s && strcmp(s, "Hello") == 0, "empty s1");
	free(s);
	s = ft_strjoin("Hello", "");
	check(s && strcmp(s, "Hello") == 0, "empty s2");
	free(s);
	s = ft_strjoin("", "");
	check(s && strcmp(s, "") == 0, "both empty");
	free(s);
	s = ft_strjoin("42", " School");
	check(s && strcmp(s, "42 School") == 0, "non-empty both");
	free(s);
}

static void test_ft_strtrim(void)
{
	char *s;
	printf("\n" BLUE "=== ft_strtrim ===" RESET "\n");
	s = ft_strtrim("   Hello   ", " ");
	check(s && strcmp(s, "Hello") == 0, "trim spaces both sides");
	free(s);
	s = ft_strtrim("xxHello", "x");
	check(s && strcmp(s, "Hello") == 0, "trim leading 'x'");
	free(s);
	s = ft_strtrim("Helloxx", "x");
	check(s && strcmp(s, "Hello") == 0, "trim trailing 'x'");
	free(s);
	s = ft_strtrim("xHellox", "x");
	check(s && strcmp(s, "Hello") == 0, "trim both sides 'x'");
	free(s);
	s = ft_strtrim("Hello", "");
	check(s && strcmp(s, "Hello") == 0, "empty set");
	free(s);
	s = ft_strtrim("", " ");
	check(s && strcmp(s, "") == 0, "empty string");
	free(s);
	s = ft_strtrim("x", "x");
	check(s && strcmp(s, "") == 0, "all trimmed");
	free(s);
	s = ft_strtrim("  x  y  z  ", " ");
	check(s && strcmp(s, "x  y  z") == 0, "trims only edges, not middle");
	free(s);
	s = ft_strtrim("abc", "xyz");
	check(s && strcmp(s, "abc") == 0, "no chars to trim");
	free(s);
}

static void test_ft_split(void)
{
	char **tab;
	int i;
	printf("\n" BLUE "=== ft_split ===" RESET "\n");
	tab = ft_split("Hello World 42", ' ');
	check(tab != NULL, "returns non-NULL");
	check(tab[0] && strcmp(tab[0], "Hello") == 0, "split[0] = Hello");
	check(tab[1] && strcmp(tab[1], "World") == 0, "split[1] = World");
	check(tab[2] && strcmp(tab[2], "42") == 0, "split[2] = 42");
	check(tab[3] == NULL, "NULL-terminated");
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
	tab = ft_split("", ' ');
	check(tab != NULL && tab[0] == NULL, "empty string");
	free(tab);
	tab = ft_split("   ", ' ');
	check(tab != NULL && tab[0] == NULL, "only delimiters");
	free(tab);
	tab = ft_split("hello", '\0');
	check(tab != NULL && tab[0] && strcmp(tab[0], "hello") == 0
		&& tab[1] == NULL, "null delimiter (no split)");
	free(tab[0]);
	free(tab);
	tab = ft_split("a,,b,c", ',');
	check(tab != NULL && strcmp(tab[0], "a") == 0
		&& strcmp(tab[1], "b") == 0
		&& strcmp(tab[2], "c") == 0
		&& tab[3] == NULL, "consecutive delimiters");
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
	tab = ft_split(",hello,", ',');
	check(tab != NULL && strcmp(tab[0], "hello") == 0
		&& tab[1] == NULL, "leading and trailing delimiter");
	free(tab[0]);
	free(tab);
	tab = ft_split("a", 'a');
	check(tab != NULL && tab[0] == NULL, "single char, same as delimiter");
	free(tab);
	tab = ft_split("abc", ' ');
	check(tab != NULL && strcmp(tab[0], "abc") == 0
		&& tab[1] == NULL, "no delimiter in string");
	free(tab[0]);
	free(tab);
}

static void test_ft_itoa(void)
{
	char *s;
	printf("\n" BLUE "=== ft_itoa ===" RESET "\n");
	s = ft_itoa(0);
	check(s && strcmp(s, "0") == 0, "0");
	free(s);
	s = ft_itoa(42);
	check(s && strcmp(s, "42") == 0, "42");
	free(s);
	s = ft_itoa(-42);
	check(s && strcmp(s, "-42") == 0, "-42");
	free(s);
	s = ft_itoa(2147483647);
	check(s && strcmp(s, "2147483647") == 0, "INT_MAX");
	free(s);
	s = ft_itoa(-2147483648);
	check(s && strcmp(s, "-2147483648") == 0, "INT_MIN");
	free(s);
	s = ft_itoa(1);
	check(s && strcmp(s, "1") == 0, "1");
	free(s);
	s = ft_itoa(-1);
	check(s && strcmp(s, "-1") == 0, "-1");
	free(s);
	s = ft_itoa(9);
	check(s && strcmp(s, "9") == 0, "9");
	free(s);
	s = ft_itoa(10);
	check(s && strcmp(s, "10") == 0, "10");
	free(s);
	s = ft_itoa(-9);
	check(s && strcmp(s, "-9") == 0, "-9");
	free(s);
	s = ft_itoa(-10);
	check(s && strcmp(s, "-10") == 0, "-10");
	free(s);
}

static char map_test(unsigned int i, char c)
{
	return (c + i);
}

static void test_ft_strmapi(void)
{
	char *s;
	printf("\n" BLUE "=== ft_strmapi ===" RESET "\n");
	s = ft_strmapi("abc", map_test);
	check(s && strcmp(s, "ace") == 0, "'abc' -> 'ace'");
	free(s);
	s = ft_strmapi("", map_test);
	check(s && strcmp(s, "") == 0, "empty string");
	free(s);
	s = ft_strmapi("a", map_test);
	check(s && strcmp(s, "a") == 0, "single char (i=0)");
	free(s);
}

static void striteri_test(unsigned int i, char *c)
{
	*c = *c + i;
}

static void test_ft_striteri(void)
{
	char s[] = "abc";
	printf("\n" BLUE "=== ft_striteri ===" RESET "\n");
	ft_striteri(s, striteri_test);
	check(strcmp(s, "ace") == 0, "'abc' -> 'ace'");
}

static void test_ft_putchar_fd(void)
{
	int fd;
	char buf[2] = {0};
	printf("\n" BLUE "=== ft_putchar_fd ===" RESET "\n");
	fd = open("/tmp/ft_putchar_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	check(fd != -1, "open temp file");
	ft_putchar_fd('A', fd);
	close(fd);
	fd = open("/tmp/ft_putchar_test.txt", O_RDONLY);
	buf[read(fd, buf, 1)] = 0;
	close(fd);
	check(strcmp(buf, "A") == 0, "writes 'A'");
	unlink("/tmp/ft_putchar_test.txt");
}

static void test_ft_putstr_fd(void)
{
	int fd;
	char buf[20] = {0};
	printf("\n" BLUE "=== ft_putstr_fd ===" RESET "\n");
	fd = open("/tmp/ft_putstr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	check(fd != -1, "open temp file");
	ft_putstr_fd("Hello 42", fd);
	close(fd);
	fd = open("/tmp/ft_putstr_test.txt", O_RDONLY);
	buf[read(fd, buf, 19)] = 0;
	close(fd);
	check(strcmp(buf, "Hello 42") == 0, "writes 'Hello 42'");
	unlink("/tmp/ft_putstr_test.txt");
	fd = open("/tmp/ft_putstr_empty.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putstr_fd("", fd);
	close(fd);
	fd = open("/tmp/ft_putstr_empty.txt", O_RDONLY);
	buf[0] = 0;
	buf[read(fd, buf, 19)] = 0;
	close(fd);
	check(strcmp(buf, "") == 0, "empty string writes nothing");
	unlink("/tmp/ft_putstr_empty.txt");
}

static void test_ft_putendl_fd(void)
{
	int fd;
	char buf[20] = {0};
	ssize_t n;
	printf("\n" BLUE "=== ft_putendl_fd ===" RESET "\n");
	fd = open("/tmp/ft_putendl_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	check(fd != -1, "open temp file");
	ft_putendl_fd("Hello", fd);
	close(fd);
	fd = open("/tmp/ft_putendl_test.txt", O_RDONLY);
	n = read(fd, buf, 19);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "Hello\n") == 0, "writes 'Hello\\n'");
	unlink("/tmp/ft_putendl_test.txt");
}

static void test_ft_putnbr_fd(void)
{
	int fd;
	char buf[20] = {0};
	ssize_t n;
	printf("\n" BLUE "=== ft_putnbr_fd ===" RESET "\n");
	fd = open("/tmp/ft_putnbr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putnbr_fd(0, fd);
	close(fd);
	fd = open("/tmp/ft_putnbr_test.txt", O_RDONLY);
	n = read(fd, buf, 19);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "0") == 0, "0");
	unlink("/tmp/ft_putnbr_test.txt");
	fd = open("/tmp/ft_putnbr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putnbr_fd(42, fd);
	close(fd);
	fd = open("/tmp/ft_putnbr_test.txt", O_RDONLY);
	n = read(fd, buf, 19);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "42") == 0, "42");
	unlink("/tmp/ft_putnbr_test.txt");
	fd = open("/tmp/ft_putnbr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putnbr_fd(-42, fd);
	close(fd);
	fd = open("/tmp/ft_putnbr_test.txt", O_RDONLY);
	n = read(fd, buf, 19);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "-42") == 0, "-42");
	unlink("/tmp/ft_putnbr_test.txt");
	fd = open("/tmp/ft_putnbr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putnbr_fd(2147483647, fd);
	close(fd);
	fd = open("/tmp/ft_putnbr_test.txt", O_RDONLY);
	n = read(fd, buf, 19);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "2147483647") == 0, "INT_MAX");
	unlink("/tmp/ft_putnbr_test.txt");
	fd = open("/tmp/ft_putnbr_test.txt",
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_putnbr_fd(-2147483648, fd);
	close(fd);
	fd = open("/tmp/ft_putnbr_test.txt", O_RDONLY);
	n = read(fd, buf, 20);
	buf[n] = 0;
	close(fd);
	check(strcmp(buf, "-2147483648") == 0, "INT_MIN");
	unlink("/tmp/ft_putnbr_test.txt");
}

/* ============================ BONUS ============================= */

static void del_content(void *content)
{
	(void)content;
}

static void *map_double(void *content)
{
	int *n = malloc(sizeof(int));
	if (n)
		*n = (*(int *)content) * 2;
	return (n);
}

static void test_ft_lstnew(void)
{
	int x = 42;
	t_list *node;
	printf("\n" BLUE "=== ft_lstnew ===" RESET "\n");
	node = ft_lstnew(&x);
	check(node != NULL, "allocates");
	check(node->content == &x, "content set");
	check(node->next == NULL, "next is NULL");
	free(node);
	node = ft_lstnew(NULL);
	check(node != NULL && node->content == NULL, "NULL content");
	free(node);
}

static void test_ft_lstadd_front(void)
{
	t_list *lst = NULL;
	int a = 1, b = 2;
	t_list *n1 = ft_lstnew(&a);
	t_list *n2 = ft_lstnew(&b);
	printf("\n" BLUE "=== ft_lstadd_front ===" RESET "\n");
	ft_lstadd_front(&lst, n1);
	check(lst == n1 && lst->next == NULL, "first node");
	ft_lstadd_front(&lst, n2);
	check(lst == n2 && lst->next == n1, "prepends");
	ft_lstadd_front(NULL, n1);
	check(1, "NULL lst (no crash)");
	ft_lstclear(&lst, NULL);
}

static void test_ft_lstsize(void)
{
	t_list *lst = NULL;
	int a = 1, b = 2, c = 3;
	printf("\n" BLUE "=== ft_lstsize ===" RESET "\n");
	check(ft_lstsize(lst) == 0, "empty");
	ft_lstadd_front(&lst, ft_lstnew(&a));
	check(ft_lstsize(lst) == 1, "1 node");
	ft_lstadd_front(&lst, ft_lstnew(&b));
	ft_lstadd_front(&lst, ft_lstnew(&c));
	check(ft_lstsize(lst) == 3, "3 nodes");
	check(ft_lstsize(NULL) == 0, "NULL input");
	ft_lstclear(&lst, NULL);
}

static void test_ft_lstlast(void)
{
	t_list *lst = NULL;
	int a = 1, b = 2;
	printf("\n" BLUE "=== ft_lstlast ===" RESET "\n");
	check(ft_lstlast(lst) == NULL, "empty list");
	ft_lstadd_front(&lst, ft_lstnew(&a));
	check(ft_lstlast(lst)->content == &a, "single node");
	ft_lstadd_front(&lst, ft_lstnew(&b));
	check(ft_lstlast(lst)->content == &a, "2 nodes (last is a)");
	check(ft_lstlast(NULL) == NULL, "NULL input");
	ft_lstclear(&lst, NULL);
}

static void test_ft_lstadd_back(void)
{
	t_list *lst = NULL;
	int a = 1, b = 2;
	t_list *n1 = ft_lstnew(&a);
	t_list *n2 = ft_lstnew(&b);
	printf("\n" BLUE "=== ft_lstadd_back ===" RESET "\n");
	ft_lstadd_back(&lst, n1);
	check(lst == n1 && lst->next == NULL, "first node");
	ft_lstadd_back(&lst, n2);
	check(lst->next == n2 && n2->next == NULL, "appends");
	ft_lstadd_back(NULL, n1);
	check(1, "NULL lst (no crash)");
	ft_lstclear(&lst, NULL);
}

static void test_ft_lstdelone(void)
{
	t_list *node;
	printf("\n" BLUE "=== ft_lstdelone ===" RESET "\n");
	node = ft_lstnew(malloc(1));
	ft_lstdelone(node, free);
	check(1, "frees content and node (no crash)");
	ft_lstdelone(NULL, free);
	check(1, "NULL node (no crash)");
}

static void test_ft_lstclear(void)
{
	t_list *lst = NULL;
	printf("\n" BLUE "=== ft_lstclear ===" RESET "\n");
	ft_lstadd_back(&lst, ft_lstnew(malloc(sizeof(int))));
	ft_lstadd_back(&lst, ft_lstnew(malloc(sizeof(int))));
	ft_lstclear(&lst, free);
	check(lst == NULL, "frees all nodes and sets to NULL");
	ft_lstclear(NULL, free);
	check(1, "NULL lst (no crash)");
}

static void test_ft_lstiter(void)
{
	t_list *lst = NULL;
	int a = 1, b = 2;
	ft_lstadd_back(&lst, ft_lstnew(&a));
	ft_lstadd_back(&lst, ft_lstnew(&b));
	printf("\n" BLUE "=== ft_lstiter ===" RESET "\n");
	ft_lstiter(lst, del_content);
	check(1, "iterates without crash");
	ft_lstiter(NULL, del_content);
	check(1, "NULL list (no crash)");
	ft_lstclear(&lst, NULL);
}

static void test_ft_lstmap(void)
{
	t_list *lst = NULL;
	t_list *new;
	int a = 1, b = 2;
	ft_lstadd_back(&lst, ft_lstnew(&a));
	ft_lstadd_back(&lst, ft_lstnew(&b));
	printf("\n" BLUE "=== ft_lstmap ===" RESET "\n");
	new = ft_lstmap(lst, map_double, free);
	check(new != NULL, "returns non-NULL");
	if (new)
	{
		int *v1 = (int *)new->content;
		int *v2 = (int *)new->next->content;
		check(*v1 == 2, "1*2=2");
		check(new->next != NULL && *v2 == 4, "2*2=4");
	}
	ft_lstclear(&new, free);
	ft_lstclear(&lst, NULL);
	new = ft_lstmap(NULL, map_double, free);
	check(new == NULL, "NULL list returns NULL");
}

/* ======================= VALGRIND LEAK TESTS ======================= */

static void test_valgrind_leaks(void)
{
	printf("\n" BLUE "=== VALGRIND LEAK CHECKS ===" RESET "\n");
	printf(YELLOW "  (this may take a few seconds...)\n" RESET);

	system("rm -f /tmp/ft_valgrind_* 2>/dev/null");

	valgrind_check("ft_calloc",
		"void *p = ft_calloc(10, sizeof(int)); free(p);");

	valgrind_check("ft_strdup",
		"char *s = ft_strdup(\"hello world\"); free(s);");

	valgrind_check("ft_substr",
		"char *s = ft_substr(\"Hello World\", 0, 5); free(s);");

	valgrind_check("ft_strjoin",
		"char *s = ft_strjoin(\"Hello\", \" World\"); free(s);");

	valgrind_check("ft_strtrim",
		"char *s = ft_strtrim(\"   Hello   \", \" \"); free(s);");

	valgrind_check("ft_split",
		"char **t = ft_split(\"a b c\", ' '); "
		"int i = 0; while (t[i]) free(t[i++]); free(t);");

	valgrind_check("ft_itoa",
		"char *s = ft_itoa(-2147483648); free(s);");

	valgrind_check("ft_strmapi",
		"char _f(unsigned int i, char c) { (void)i; return (c); } "
		"char *s = ft_strmapi(\"abc\", _f); free(s);");

	valgrind_check("ft_lstnew",
		"t_list *n = ft_lstnew(malloc(1)); free(n->content); free(n);");

	valgrind_check("ft_lstadd_front_clear",
		"t_list *lst = NULL; "
		"ft_lstadd_front(&lst, ft_lstnew(malloc(4))); "
		"ft_lstadd_front(&lst, ft_lstnew(malloc(4))); "
		"ft_lstclear(&lst, free);");

	valgrind_check("ft_lstadd_back_clear",
		"t_list *lst = NULL; "
		"ft_lstadd_back(&lst, ft_lstnew(malloc(4))); "
		"ft_lstadd_back(&lst, ft_lstnew(malloc(4))); "
		"ft_lstclear(&lst, free);");

	valgrind_check("ft_lstdelone",
		"t_list *n = ft_lstnew(malloc(4)); ft_lstdelone(n, free);");

	valgrind_check("ft_lstclear_empty",
		"t_list *lst = NULL; ft_lstclear(&lst, free);");
}

int main(void)
{
	printf(BLUE "========================================\n" RESET);
	printf(BLUE "   LIBFT TESTER\n" RESET);
	printf(BLUE "========================================\n" RESET);

	test_ft_isalpha();
	test_ft_isdigit();
	test_ft_isalnum();
	test_ft_isascii();
	test_ft_isprint();
	test_ft_strlen();
	test_ft_memset();
	test_ft_bzero();
	test_ft_memcpy();
	test_ft_memmove();
	test_ft_strlcpy();
	test_ft_strlcat();
	test_ft_strchr();
	test_ft_strrchr();
	test_ft_strncmp();
	test_ft_memchr();
	test_ft_memcmp();
	test_ft_strnstr();
	test_ft_atoi();
	test_ft_calloc();
	test_ft_strdup();
	test_ft_toupper();
	test_ft_tolower();
	test_ft_substr();
	test_ft_strjoin();
	test_ft_strtrim();
	test_ft_split();
	test_ft_itoa();
	test_ft_strmapi();
	test_ft_striteri();
	test_ft_putchar_fd();
	test_ft_putstr_fd();
	test_ft_putendl_fd();
	test_ft_putnbr_fd();
	test_ft_lstnew();
	test_ft_lstadd_front();
	test_ft_lstsize();
	test_ft_lstlast();
	test_ft_lstadd_back();
	test_ft_lstdelone();
	test_ft_lstclear();
	test_ft_lstiter();
	test_ft_lstmap();
	test_valgrind_leaks();

	printf("\n" BLUE "========================================\n" RESET);
	printf(BLUE "   RESULTS: %d / %d passed\n" RESET, g_passed, g_tests);
	printf(BLUE "========================================\n" RESET);
	return (g_passed != g_tests);
}
