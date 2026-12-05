#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <limits.h>
#include <bsd/string.h>
#include "libft.h"


/* Helper Functions -----------------------------------------------------------------------------------------*/


void print_with_nulls(const char *buf, size_t total_size)
{
	for (size_t i = 0; i < total_size; i++)
	{
		if (buf[i] == '\0')
		{
			printf("\\0");
		}
		else
		{
			printf("%c", buf[i]);
		}
	}
	printf("\n");
}
/* Functions used to test striteri and strmapi */
char ft_toupper_even(unsigned int pos, char c)
{
	if (pos % 2 == 0)
	{
		if ((c >= 97) && (c <= 122))
		{
			c = c - 32;
		}
	}
	return (c);
}

void ft_toupper_even_pointer(unsigned int pos, char *c)
{
	if (pos % 2 == 0)
	{
		if ((*c >= 97) && (*c <= 122))
		{
			*c = *c - 32;
		}
	}
}

/* Functions used to test ft_lstiter and ft_lstmap */

void ft_toupper_void(void *ptr)
{
	char *string = ptr;
	int ite = 0;

	while (string[ite] != '\0')
	{
		if ((string[ite] >= 97) && (string[ite] <= 122))
		{
			string[ite] = string[ite] - 32;
		}
		ite++;
	}
}

void *ft_toupper_dup_void(void *ptr)
{
	char *source = ptr;
	char *dup;
	size_t ite = 0;

	dup = calloc(strlen(source) + 1, sizeof(char));
	while (source[ite] != '\0')
	{
		dup[ite] = source[ite];
		if ((dup[ite] >= 97) && (dup[ite] <= 122))
		{
			dup[ite] = dup[ite] - 32;
		}
		ite++;
	}
	return (dup);
}




/* pass as argument Content is a char* */
char *str_to_str(void *content)
{
    return ((char *)content);
}

/* pass as argument if content is an int */
char *int_to_str(void *content)
{
    static char buf[12];
    int         n;
    long        l;
    int         i;

    n = *(int *)content;
    l = n;
    if (l < 0)
        l = -l;
    i = 11;
    buf[i] = '\0';
    if (l == 0)
        buf[--i] = '0';
    while (l > 0)
    {
        buf[--i] = '0' + (l % 10);
        l /= 10;
    }
    if (n < 0)
        buf[--i] = '-';
    return (&buf[i]);
}

static void print_content(void *content, char *(*to_str)(void *))
{
    char *s;

    s = NULL;
    if (content && to_str)
        s = to_str(content);
    ft_putstr_fd("[ ", 1);
    if (s)
        ft_putstr_fd(s, 1);
    else
        ft_putstr_fd("(null)", 1);
    ft_putstr_fd(" ]", 1);
}

void ft_lstprint(t_list *lst, char *(*to_str)(void *))
{
    while (lst)
    {
        print_content(lst->content, to_str);
        ft_putstr_fd(" -> ", 1);
        lst = lst->next;
    }
    ft_putendl_fd("NULL", 1);
}

static void free_list(t_list *l)
{
    t_list *next;

    while (l)
    {
        next = l->next;
        free(l);
        l = next;
    }
}

static void free_list_and_contents(t_list *l)
{
    t_list *next;

    while (l)
    {
        next = l->next;
        free(l->content);
        free(l);
        l = next;
    }
}

/*  del functions  */
static void del_free(void *p)
{
    free(p);
}

static void del_nothing(void *p)
{
    (void)p;
}

/* This del function is a fake,
it records pointers and puts them in an array to check them later
instead of deleting them */

#define RECORD_MAX 16
static void     *recorded_pointers[RECORD_MAX];
static size_t   number_of_calls_to_del = 0;

static void del_fake_record(void *ptr)
{
    if (number_of_calls_to_del < RECORD_MAX)
        recorded_pointers[number_of_calls_to_del] = ptr;
    number_of_calls_to_del++;
}

static void *del_fake_record_map(void *ptr)
{
    if (number_of_calls_to_del < RECORD_MAX)
        recorded_pointers[number_of_calls_to_del] = ptr;
    number_of_calls_to_del++;
	return (ptr);
}

/* Start of actual Tests -----------------------------------------------------------------------------------------*/


void	test_strlen(size_t (*testfunc)(const char*))
{
	char str1[]= "hello, how are you doing? 42words forty-two; fifty+and+one";
	char str2[] = "T";
	char str3[] = "*Numbers8should*be_chec83839ked 376829N";
	char str4[] = "";

	// printf("Our string is: %s\n", str1);
	// printf("Its length should be %zu, and this function tells me it is: %zu\n\n", strlen(str1), testfunc(str1));
	assert(testfunc(str1) == strlen(str1));

	// printf("Our string is: %s\n", str2);
	// printf("Its length should be %zu, and this function tells me it is: %zu\n\n", strlen(str2), testfunc(str2));
	assert(testfunc(str2) == strlen(str2));

	// printf("Our string is: %s\n", str3);
	// printf("Its length should be %zu, and this function tells me it is: %zu\n\n", strlen(str3), testfunc(str3));
	assert(testfunc(str3) == strlen(str3));

	// printf("Our string is: %s\n", str4);
	// printf("Its length should be %zu, and this function tells me it is: %zu\n", strlen(str4), testfunc(str4));
	assert(testfunc(str4) == strlen(str4));
}

void	test_memset(void *(*testfunc)(void *, int, size_t))
{
	int num;
	int ft_num;
	int *int_ptr;
	int *ft_int_ptr;
	char *string;
	char *ft_string;
	unsigned char *unsigned_string;
	unsigned char *unsigned_string_copy;
	char buffer[64];
	char ft_buffer[64];
 
	num = 12;
	ft_num = 23893488;
	string = strdup("Hello, how are you doing?");
	ft_string = strdup("Hello, how are you doing?");
	unsigned_string = (unsigned char *)strdup("Goodbye, I don't want to see you again!");

	memset(&num, 0, sizeof(num));
	testfunc(&ft_num, 0, sizeof(num));
	assert(memcmp(&num, &ft_num, sizeof(num)) == 0);

	num = 12;
	ft_num = 23893488;

	int_ptr = &num;
	ft_int_ptr = &ft_num;

	memset(int_ptr, 0, sizeof(*int_ptr));
	testfunc(ft_int_ptr, 0, sizeof(*ft_int_ptr));
	assert(memcmp(int_ptr, ft_int_ptr, sizeof(*int_ptr)) == 0);

	memset(string, 33, 8);
	testfunc(ft_string, 33, 8);
	// printf("%s\n", string);
	// printf("%s\n", ft_string);
	assert(memcmp(string, ft_string, strlen(string)) == 0);

	memset(unsigned_string, 33, 13);
	unsigned_string_copy = (unsigned char *)strdup((char *)unsigned_string);
	testfunc(unsigned_string, 55, 0);
	// printf("%s\n", unsigned_string);
	// printf("%s\n", unsigned_string_copy);
	assert(memcmp(unsigned_string, unsigned_string_copy, strlen((char *)unsigned_string)) == 0);

	memset(buffer, 313, sizeof(buffer));
	testfunc(ft_buffer, 313, sizeof(buffer));
	// printf("%c %c\n%c %c\n%c %c\n", buffer[0], ft_buffer[0], buffer[1], ft_buffer[1], buffer[2], ft_buffer[2]);
	assert(memcmp(buffer, ft_buffer, sizeof(buffer)) == 0);
	free(string);
	free(ft_string);
	free(unsigned_string);
	free(unsigned_string_copy);
}

void	test_bzero(void *(*testfunc)(void *, size_t))
{
	// size_t ite;
	int num;
	int ft_num;
	int *int_ptr;
	int *ft_int_ptr;
	char *string;
	char *ft_string;
	unsigned char *unsigned_string;
	unsigned char *unsigned_string_copy;
 
	num = 12;
	ft_num = 23893488;
	string = strdup("Hello, how are you doing?");
	ft_string = strdup("Hello, how are you doing?");
	unsigned_string = (unsigned char *)strdup("Goodbye, I don't want to see you again!");
	unsigned_string_copy = (unsigned char *)strdup((char *)unsigned_string);

	bzero(&num, sizeof(num));
	testfunc(&ft_num, sizeof(num));
	assert(memcmp(&num, &ft_num, sizeof(num)) == 0);

	num = 12;
	ft_num = 23893488;

	int_ptr = &num;
	ft_int_ptr = &ft_num;

	bzero(int_ptr, sizeof(*int_ptr));
	testfunc(ft_int_ptr, sizeof(*ft_int_ptr));
	assert(memcmp(int_ptr, ft_int_ptr, sizeof(*int_ptr)) == 0);

	bzero(string, 8);
	testfunc(ft_string, 8);
	// for (ite = 0; ite < 8; ite++)
	// 	printf("%d", string[ite]);
	// for (ite = 8; ite < strlen("Hello, how are you doing?"); ite++)
	// 	printf("%c", string[ite]);
	// printf("\n");
	// for (ite = 0; ite < 8; ite++)
	// 	printf("%d", ft_string[ite]);
	// for (ite = 8; ite < strlen("Hello, how are you doing?"); ite++)
	// 	printf("%c", ft_string[ite]);
	// printf("\n");
	assert(memcmp(string, ft_string, strlen("Hello, how are you doing?")) == 0);

	bzero(unsigned_string, 13);
	bzero(unsigned_string_copy, 13);
	testfunc(unsigned_string_copy, 0);
	// for (ite = 0; ite < 13; ite++)
	// 	printf("%d", unsigned_string[ite]);
	// for (ite = 13; ite < strlen("Goodbye, I don't want to see you again!"); ite++)
	// 	printf("%c", unsigned_string[ite]);
	// printf("\n");
	// for (ite = 0; ite < 13; ite++)
	// 	printf("%d", unsigned_string_copy[ite]);
	// for (ite = 13; ite < strlen("Goodbye, I don't want to see you again!"); ite++)
	// 	printf("%c", unsigned_string_copy[ite]);
	// printf("\n");
	assert(memcmp(unsigned_string, unsigned_string_copy, strlen("Goodbye, I don't want to see you again!")) == 0);
	free(string);
	free(ft_string);
	free(unsigned_string);
	free(unsigned_string_copy);
}

void	test_memcpy(void *(*testfunc)(void *restrict, const void *restrict, size_t))
{
	unsigned char src[64];
	/*Here, I am making the destination buffer 16 bytes bigger than it needs to be,
	because those extra bytes will help me check if my function doesn't accidentally writes too far in memory*/
	unsigned char extended_dest[8 + 64 + 8];
	/*My destination I will write therefore needs to start 8 bytes after the "guard clauses"*/
	unsigned char *dest = extended_dest + 8;
	unsigned char expected[64];
	void *returned_ptr;
	int ite;

	/*Putting a bunch of "random" bits in my source, because random stuff is notable, and I can compare it*/
	for (ite = 0; ite < 64; ite++)
	{
		src[ite] = (unsigned char)(ite * 7);
	}
	/*using the real memcpy to have a thing to test against*/
	memcpy(expected, src, 64);

	/*Filling the whole destination with bits set to 1*/
	memset(extended_dest, -1, sizeof(extended_dest));

	/*Actually doing the thing*/
	returned_ptr = testfunc(dest, src, 64);

	/* Just checking I returned the actual destination pointer*/
	assert(returned_ptr == dest);

	/* Now for the true test, the data should be correct*/
	// for (ite = 0; ite < 64; ite++)
		// printf("expected: %hhd, dest: %hhd\n", expected[ite], dest[ite]);
	assert(memcmp(expected, dest, 64) == 0);

	/*Here I'm making use of my larger extended_dest to check that nothing was written
	before or after the amount of stated amount of bytes */
	for (ite = 0; ite < 8; ite++)
	{
		// printf("front: %hhd\n", extended_dest[ite]);
		// printf("back: %hhd\n", extended_dest[8 + 64 + ite]);
		assert((char)extended_dest[ite] == -1);
		assert((char)extended_dest[8 + 64 + ite] == -1);
	}

	/*Finally, just making sure my source wasn't modified*/
	assert(memcmp(src, expected, 64) == 0);

	/* Nevermind, I should test this so I don't forget to make sure I actually cast to unsigned char*/
	int test_int_src[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
	int test_int_dest[10];
	int test_int_expected[10];

	// for (ite = 0; ite < 10; ite++)
		// printf("src: %hhd\n", test_int_src[ite]);

	// printf("%zu\n",sizeof(test_int_expected));
	memset(test_int_dest, -1, sizeof(test_int_dest));
	memset(test_int_expected, -1, sizeof(test_int_expected));
	// for (ite = 0; ite < 10; ite++)
		// printf("expected: %hhd, dest: %hhd\n", test_int_expected[ite], test_int_dest[ite]);

	memcpy(test_int_expected, test_int_src, sizeof(test_int_expected));
	testfunc(test_int_dest, test_int_src, sizeof(test_int_expected));
	// for (ite = 0; ite < 10; ite++)
		// printf("expected: %hhd, dest: %hhd\n", test_int_expected[ite], test_int_dest[ite]);

	assert(memcmp(test_int_expected, test_int_dest, sizeof(test_int_expected)) == 0);

	/* Okay well, I should also test for if the memory area overlap,
	because that's the only difference between memcpy and memmove*/

	// char overlapping_buffer[] = "abcdefghijklmnopqrstuvwxyz";
	// testfunc(overlapping_buffer + 6, overlapping_buffer + 6, 8);
	// for (ite = 0; ite < 26; ite++)
	// 	printf("%c", overlapping_buffer[ite]);
	// printf("\n");

}

void	test_memmove(void *(*testfunc)(void *, const void *, size_t))
{
	unsigned char src[64];
	/*Here, I am making the destination buffer 16 bytes bigger than it needs to be,
	because those extra bytes will help me check if my function doesn't accidentally writes too far in memory*/
	unsigned char extended_dest[8 + 64 + 8];
	/*My destination I will write therefore needs to start 8 bytes after the "guard clauses"*/
	unsigned char *dest = extended_dest + 8;
	unsigned char expected[64];
	void *returned_ptr;
	int ite;

	/*Putting a bunch of "random" bits in my source, because random stuff is notable, and I can compare it*/
	for (ite = 0; ite < 64; ite++)
	{
		src[ite] = (unsigned char)(ite * 7);
	}
	/*using the real memmove to have a thing to test against*/
	memmove(expected, src, 64);

	/*Filling the whole destination with bits set to 1*/
	memset(extended_dest, -1, sizeof(extended_dest));

	/*Actually doing the thing*/
	returned_ptr = testfunc(dest, src, 64);

	/* Just checking I returned the actual destination pointer*/
	assert(returned_ptr == dest);

	/* Now for the true test, the data should be correct*/
	// for (ite = 0; ite < 64; ite++)
		// printf("expected: %hhd, dest: %hhd\n", expected[ite], dest[ite]);
	assert(memcmp(expected, dest, 64) == 0);

	/*Here I'm making use of my larger extended_dest to check that nothing was written
	before or after the amount of stated amount of bytes */
	for (ite = 0; ite < 8; ite++)
	{
		// printf("front: %hhd\n", extended_dest[ite]);
		// printf("back: %hhd\n", extended_dest[8 + 64 + ite]);
		assert((char)extended_dest[ite] == -1);
		assert((char)extended_dest[8 + 64 + ite] == -1);
	}

	/*Finally, just making sure my source wasn't modified*/
	assert(memcmp(src, expected, 64) == 0);

	/* Nevermind, I should test this so I don't forget to make sure I actually cast to unsigned char*/
	int test_int_src[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
	int test_int_dest[10];
	int test_int_expected[10];

	// for (ite = 0; ite < 10; ite++)
		// printf("src: %hhd\n", test_int_src[ite]);

	// printf("%zu\n",sizeof(test_int_expected));
	memset(test_int_dest, -1, sizeof(test_int_dest));
	memset(test_int_expected, -1, sizeof(test_int_expected));
	// for (ite = 0; ite < 10; ite++)
		// printf("expected: %hhd, dest: %hhd\n", test_int_expected[ite], test_int_dest[ite]);

	memmove(test_int_expected, test_int_src, sizeof(test_int_expected));
	testfunc(test_int_dest, test_int_src, sizeof(test_int_expected));
	// for (ite = 0; ite < 10; ite++)
		// printf("expected: %hhd, dest: %hhd\n", test_int_expected[ite], test_int_dest[ite]);

	assert(memcmp(test_int_expected, test_int_dest, sizeof(test_int_expected)) == 0);

	/* Okay well, I should also test for if the memory area overlap,
	because that's the only difference between memcpy and memmove*/

	// char overlapping_buffer[] = "abcdefghijklmnopqrstuvwxyz";
	// testfunc(overlapping_buffer + 6, overlapping_buffer + 6, 8);
	// for (ite = 0; ite < 26; ite++)
	// 	printf("%c", overlapping_buffer[ite]);
	// printf("\n");
}

void	test_strlcpy(size_t (*testfunc)(char*, const char*, size_t))
{
	size_t returned_value;
	size_t ft_returned_value;
	char source[] = "abcdefghijklmnopqrstuvwxyzhhhhh";
    char destination[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char ft_destination[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char *buffer_dest = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source = strdup("abcdefghijklmnopqrstuvwxyzhhhhh");
	char *buffer_dest2 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source2 = strdup("abcdefghijklmnopqrstuvwxyzhhhhh");
	char *buffer_dest3 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source3 = strdup("abcdef");
	char *buffer_dest4 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source4 = strdup("abcdef");
	char *buffer_dest5 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source5 = strdup("123456789");
	char *buffer_dest6 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source6 = strdup("123456789");
	char *buffer_dest7 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source7 = strdup("123456789");
	char *buffer_dest8 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source8 = strdup("123456789");
	char *buffer_dest9 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source9 = strdup("abcdef");
	char *buffer_dest10 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source10 = strdup("abcdef");
	char *buffer_dest11 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source11 = strdup("");
	char *buffer_dest12 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source12 = strdup("");
	char *buffer_dest13 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source13 = strdup("");
	char *buffer_dest14 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source14 = strdup("");

	// printf("Testing without memory allocation;\n");

    testfunc(ft_destination, source, 24);
	strlcpy(destination, source, 24);
	// printf("Source string: %s\n", source);
    // printf("Destination string with our function: (24 bytes) %s\n", ft_destination);
	// printf("Destination string with the real strlcpy: (24 bytes) %s\n", destination);
	assert(strcmp(ft_destination, destination) == 0);

	returned_value = strlcpy(buffer_dest, buffer_source, strlen(buffer_dest));
	// print_with_nulls(buffer_dest, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest2, buffer_source2, strlen(buffer_dest2));
	// print_with_nulls(buffer_dest2, 32);
	// printf("%zu/\n", returned_value);

	assert(memcmp(buffer_dest, buffer_dest2, sizeof(*buffer_dest)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest4, buffer_source4, strlen(buffer_dest4));
	// print_with_nulls(buffer_dest4, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest3, buffer_source3, strlen(buffer_dest3));
	// print_with_nulls(buffer_dest3, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest4, buffer_dest3, sizeof(*buffer_dest4)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest5, buffer_source5, strlen(buffer_source5) + 1);
	// print_with_nulls(buffer_dest5, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest6, buffer_source6, strlen(buffer_source6) + 1);
	// print_with_nulls(buffer_dest6, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest5, buffer_dest6, sizeof(*buffer_dest5)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest7, buffer_source7, strlen(buffer_source7));
	// print_with_nulls(buffer_dest7, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest8, buffer_source8, strlen(buffer_source8));
	// print_with_nulls(buffer_dest8, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest7, buffer_dest8, sizeof(*buffer_dest7)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest9, buffer_source9, 0);
	// print_with_nulls(buffer_dest9, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest10, buffer_source10, 0);
	// print_with_nulls(buffer_dest10, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest9, buffer_dest10, sizeof(*buffer_dest9)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest9, buffer_source9, 1);
	// print_with_nulls(buffer_dest9, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest10, buffer_source10, 1);
	// print_with_nulls(buffer_dest10, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest9, buffer_dest10, sizeof(*buffer_dest9)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest11, buffer_source11, 0);
	// print_with_nulls(buffer_dest11, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest12, buffer_source12, 0);
	// print_with_nulls(buffer_dest12, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest11, buffer_dest12, sizeof(*buffer_dest11)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest11, buffer_source11, 1);
	// print_with_nulls(buffer_dest11, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest12, buffer_source12, 1);
	// print_with_nulls(buffer_dest12, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest11, buffer_dest12, sizeof(*buffer_dest11)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcpy(buffer_dest13, buffer_source13, 10);
	// print_with_nulls(buffer_dest13, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest14, buffer_source14, 10);
	// print_with_nulls(buffer_dest14, 32);
	// printf("%zu\n", returned_value);

	assert(memcmp(buffer_dest13, buffer_dest14, sizeof(*buffer_dest13)) == 0);
	assert(returned_value == ft_returned_value);

	// returned_value = strlcpy(buffer_dest14, NULL, 0);
	// print_with_nulls(NULL, 32);
	// printf("%zu\n", returned_value);
	// ft_returned_value = testfunc(NULL, buffer_source14, 0);
	// print_with_nulls(NULL, 32);
	// printf("%zu\n", returned_value);

	char *strings_to_free[] = {buffer_source, buffer_dest, buffer_source2, buffer_dest2,
		buffer_source3, buffer_dest3, buffer_source4, buffer_dest4, buffer_source5, buffer_dest5,
		buffer_source6, buffer_dest6, buffer_source7, buffer_dest7, buffer_source8, buffer_dest8,
		buffer_source9, buffer_dest9, buffer_source10, buffer_dest10, buffer_source11, buffer_dest11,
		buffer_source12, buffer_dest12, buffer_source13, buffer_dest13, buffer_source14, buffer_dest14};

	// printf( "%zu\n", strlen(*strings_to_free));
	for (size_t ite = 0; ite < 28; ite++)
	{
		free(strings_to_free[ite]);
	}
}

void	test_strlcat(size_t (*testfunc)(char*, const char*, size_t))
{
	size_t returned_value;
	size_t ft_returned_value;
	char source[] = "abcdefghijklmnopqrstuvwxyzhhhhh";
    char destination[60];
	char ft_destination[60];
	char *buffer_dest = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source = strdup("abcdefghijklmnopqrstuvwxyzhhhhh");
	char *buffer_dest2 = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	char *buffer_source2 = strdup("abcdefghijklmnopqrstuvwxyzhhhhh");
	char buffer_dest3[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source3[50] = "abcdef";
	char buffer_dest4[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source4[50] = "abcdef";
	char buffer_dest5[36] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source5[10] = "123456789";
	char buffer_dest6[36] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source6[10] = "123456789";
	char buffer_dest7[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source7[50] = "123456789";
	char buffer_dest8[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source8[50] = "123456789";
	char buffer_dest9[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source9[50] = "";
	char buffer_dest10[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char buffer_source10[50] = "";
	char buffer_dest11[50] = "";
	char buffer_source11[50] = "123456789";
	char buffer_dest12[50] = "";
	char buffer_source12[50] = "123456789";
	char buffer_dest13[50] = "";
	char buffer_source13[50] = "";
	char buffer_dest14[50] = "";
	char buffer_source14[50] = "";

	char source2[] = "Au revoir messieurs dames\0";

	destination[0] = '\0';
	ft_destination[0] = '\0';

	// printf("Testing without memory allocation, empty destination, 15 bytes;\n");

    testfunc(ft_destination, source, 15);
	strlcat(destination, source, 15);
	// printf("Source string: %s\n", source);
    // printf("Destination string with our function: %s\n", ft_destination);
	// printf("Destination string with the real strlcat: %s\n", destination);
	assert(strcmp(ft_destination, destination) == 0);

	// printf("\nTesting without memory allocation, destination with a string in it, 15 bytes;\n");

    testfunc(ft_destination, source2, 15);
	strlcat(destination, source2, 15);
	// printf("Source string: %s\n", source2);
    // printf("Destination string with our function: %s\n", ft_destination);
	// printf("Destination string with the real strlcat: %s\n", destination);
	assert(strcmp(ft_destination, destination) == 0);

	// printf("Source string: %s\n", buffer_source);
	// printf("Dest string: %s\n", buffer_dest);
	// printf("uh?:%zu\n", sizeof(buffer_dest));
	returned_value = strlcat(buffer_dest, buffer_source, strlen(buffer_dest) + 1);
	// print_with_nulls(buffer_dest, 32);
	// printf("%zu\n", returned_value);
	// printf("Source string2: %s\n", buffer_source2);
	// printf("Dest string: %s\n", buffer_dest);
	ft_returned_value = testfunc(buffer_dest2, buffer_source2, strlen(buffer_dest2) + 1);
	// print_with_nulls(buffer_dest2, 32);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest, buffer_dest2, sizeof(*buffer_dest)) == 0);
	assert(returned_value == ft_returned_value);


	/*Testing with a off-by one error, not giving it enough space for the terminator*/

	returned_value = strlcat(buffer_dest4, buffer_source4, strlen(buffer_dest4) + strlen(buffer_source4));
	// print_with_nulls(buffer_dest4, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest3, buffer_source3, strlen(buffer_dest3) + strlen(buffer_source3));
	// print_with_nulls(buffer_dest3, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest4, buffer_dest3, sizeof(*buffer_dest4)) == 0);
	assert(returned_value == ft_returned_value);

	/*Testing with an exact buffer fit, confirming that everything works*/

	returned_value = strlcat(buffer_dest5, buffer_source5, (strlen(buffer_dest5) + strlen(buffer_source5) + 1));
	// print_with_nulls(buffer_dest5, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest6, buffer_source6, (strlen(buffer_dest6) + strlen(buffer_source6) + 1));
	// print_with_nulls(buffer_dest6, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest5, buffer_dest6, sizeof(*buffer_dest5)) == 0);
	assert(returned_value == ft_returned_value);

	/*Testing with size is 0*/

	returned_value = strlcat(buffer_dest7, buffer_source7, 0);
	// print_with_nulls(buffer_dest7, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest8, buffer_source8, 0);
	// print_with_nulls(buffer_dest8, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest7, buffer_dest8, sizeof(*buffer_dest7)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcat(buffer_dest9, buffer_source9, 0);
	// print_with_nulls(buffer_dest9, 32);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest10, buffer_source10, 0);
	// print_with_nulls(buffer_dest10, 32);
	// printf("%zu\n", ft_returned_value);

	/* Testing when dst is "", when src is "", and when both are empty */

	assert(memcmp(buffer_dest9, buffer_dest10, sizeof(*buffer_dest9)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcat(buffer_dest9, buffer_source9, (strlen(buffer_dest9) + strlen(buffer_source9) + 1));
	// print_with_nulls(buffer_dest9, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest10, buffer_source10, (strlen(buffer_dest10) + strlen(buffer_source10) + 1));
	// print_with_nulls(buffer_dest10, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest9, buffer_dest10, sizeof(*buffer_dest11)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcat(buffer_dest11, buffer_source11, (strlen(buffer_dest11) + strlen(buffer_source11) + 1));
	// print_with_nulls(buffer_dest11, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest12, buffer_source12, (strlen(buffer_dest12) + strlen(buffer_source12) + 1));
	// print_with_nulls(buffer_dest12, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	assert(memcmp(buffer_dest13, buffer_dest14, sizeof(*buffer_dest13)) == 0);
	assert(returned_value == ft_returned_value);

	returned_value = strlcat(buffer_dest13, buffer_source13, (strlen(buffer_dest13) + strlen(buffer_source13) + 1));
	// print_with_nulls(buffer_dest13, returned_value);
	// printf("%zu\n", returned_value);
	ft_returned_value = testfunc(buffer_dest14, buffer_source14, (strlen(buffer_dest14) + strlen(buffer_source14) + 1));
	// print_with_nulls(buffer_dest14, ft_returned_value);
	// printf("%zu\n", ft_returned_value);

	char *strings_to_free[] = {buffer_source, buffer_dest, buffer_source2, buffer_dest2};

	// printf( "%zu\n", strlen(*strings_to_free));
	for (size_t ite = 0; ite < 4; ite++)
	{
		free(strings_to_free[ite]);
	}
}

void	test_strchr(char* (*testfunc)(const char*, int), char* (*realfunc)(const char*, int))
{
	char haystack1[] = "Bonsoir messieurs dames";
	char needle1 = 'o';
    char destination[60];
	char ft_destination[60];

	destination[0] = '\0';
	ft_destination[0] = '\0';

	// printf("\nTesting finding the needle;\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", (char)needle1);
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(haystack1, needle1));
	// printf("Pointer to the location of the needle with the real strchr: %s\n", realfunc(haystack1, needle1));
	assert(testfunc(haystack1, needle1) == realfunc(haystack1, needle1));

	// printf("\nTesting not finding the needle;\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 'h');
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(haystack1, 'h'));
	// printf("Pointer to the location of the needle with the real realfunc: %s\n", realfunc(haystack1, 'h'));
	assert(testfunc(haystack1, 'h') == realfunc(haystack1, 'h'));

	// printf("\nTesting with an empty needle;\n\n");
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", destination[0]);
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(haystack1, destination[0]));
	// printf("Pointer to the location of the needle with the real realfunc: %s\n", realfunc(haystack1, destination[0]));
	assert(testfunc(haystack1, destination[0]) == realfunc(haystack1, destination[0]));

	// printf("\nTesting with an empty haystack (I don't think that can count as an haystack);\n\n");    

	// printf("Haysack: %s\n", ft_destination);
	// printf("Needle: %c\n", needle1);
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(ft_destination, needle1));
	// printf("Pointer to the location of the needle with the real realfunc: %s\n", realfunc(ft_destination, needle1));
	assert(testfunc(ft_destination, needle1) == realfunc(ft_destination, needle1));

	// printf("\nTesting with an empty needle, and an empty haystack (what are we doing here, exactly?);\n\n");    

	// printf("Haysack: %s\n", destination);
	// printf("Needle: %c\n", ft_destination[0]);
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(destination, ft_destination[0]));
	// printf("Pointer to the location of the needle with the real realfunc: %s\n", realfunc(destination, ft_destination[0]));
	assert(testfunc(destination, ft_destination[0]) == realfunc(destination, ft_destination[0]));

	// printf("\nTesting with an int that's outside normal boundary ranges);\n\n");    
	
	// printf("Haysack: %s\n", destination);
	// printf("Needle: %c\n", 0xFF);
    // printf("Pointer to the location of the needle with our function: %s\n", testfunc(destination, 0xFF));
	// printf("Pointer to the location of the needle with the real realfunc: %s\n", realfunc(destination, 0xFF));
	assert(testfunc(destination, 0xFF) == realfunc(destination, 0xFF));

}

void	test_strncmp(int (*testfunc)(const char *, const char *, size_t))
{
	// printf("Note that the standard only guarantees that the result should be positive, negative, or 0\n depending on the comparison between s1 and s2, not that we should have a result \nprecisely corresponding to the difference between the two ascii values.\n\n");

	// printf("Testing with ft_strcmp('ABC', 'ABC', 2), the result should be %i, and our result is %i\n", strncmp("ABC", "ABC", 2), testfunc("ABC", "ABC", 2));
	assert(testfunc("ABC", "ABC", 2) == 0);

	// printf("Testing with ft_strcmp('ABC', 'AB', 2), the result should be %i, and our result is %i\n", strncmp("ABC", "AB", 2), testfunc("ABC", "AB", 2));
	assert(testfunc("ABC", "AB", 2) == 0);

	// printf("Testing with ft_strcmp('ABA', 'ABZ', 2), the result should be %i, and our result is %i\n", strncmp("ABA", "ABZ", 2), testfunc("ABA", "ABZ", 2));
	assert(testfunc("ABA", "ABZ", 2) == 0);

	// printf("Testing with ft_strcmp('\\201', 'A', 2), the result should be %i, and our result is %i\n", strncmp("\201B", "AB", 2), testfunc("\201B", "AB", 2));
	assert(testfunc("\201B", "AB", 2) > 0);

	// printf("Testing with ft_strcmp('AAA', 'ZZZ', 0), the result should be %i, and our result is %i\n", strncmp("AAA", "ZZZ", 0), testfunc("AAA", "ZZZ", 0));
	assert(testfunc("AAA", "ZZZ", 0) == 0);

	// printf("Testing with ft_strcmp('', '', 6), the result should be %i, and our result is %i\n", strncmp("", "", 6), testfunc("", "", 0));
	assert(testfunc("", "", 6) == 0);

	// printf("Testing with ft_strcmp('', 'G', 6), the result should be %i, and our result is %i\n", strncmp("", "G", 1), testfunc("", "G", 1));
	assert(testfunc("", "G", 6) < 0);
}

void	test_memchr(void* (*testfunc)(const void*, int, size_t), void* (*realfunc)(const void*, int, size_t))
{
	char haystack1[] = "Bonsoir messieurs dames";
	char needle1 = 'o';
    char destination[60];
	char ft_destination[60];

	destination[0] = '\0';
	ft_destination[0] = '\0';

	// printf("\nTesting finding the needle;\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", (char)needle1);
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, needle1, strlen(haystack1)));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(haystack1, needle1, strlen(haystack1)));
	assert(testfunc(haystack1, needle1, strlen(haystack1)) == realfunc(haystack1, needle1, strlen(haystack1)));

	// printf("\nTesting not finding the needle;\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 'h');
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, 'h', strlen(haystack1)));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)testfunc(haystack1, 'h', strlen(haystack1)));
	assert(testfunc(haystack1, 'h', strlen(haystack1)) == realfunc(haystack1, 'h', strlen(haystack1)));

	// printf("\nTesting with an empty needle;\n\n");
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", destination[0]);
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, destination[0], 1));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(haystack1, destination[0], 1));
	assert(testfunc(haystack1, destination[0], 1) == realfunc(haystack1, destination[0], 1));

	// printf("\nTesting with an empty haystack (I don't think that can count as an haystack);\n\n");    

	// printf("Haysack: %s\n", ft_destination);
	// printf("Needle: %c\n", needle1);
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(ft_destination, needle1, 1));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(ft_destination, needle1, 1));
	assert(testfunc(ft_destination, needle1, 1) == realfunc(ft_destination, needle1, 1));

	// printf("\nTesting with an empty needle, and an empty haystack (what are we doing here, exactly?);\n\n");    

	// printf("Haysack: %s\n", destination);
	// printf("Needle: %c\n", ft_destination[0]);
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(destination, ft_destination[0], 1));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(destination, ft_destination[0], 1));
	assert(testfunc(destination, ft_destination[0], 1) == realfunc(destination, ft_destination[0], 1));

	// printf("\nTesting with an int that's outside normal boundary ranges);\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 0xFF);
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, 0xFF, strlen(haystack1)));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(haystack1, 0xFF, strlen(haystack1)));
	assert(testfunc(haystack1, 0xFF, strlen(haystack1)) == realfunc(haystack1, 0xFF, strlen(haystack1)));

	// printf("\nTesting with a needle that's right past the given number of bytes to traverse);\n\n");    
	
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 'm');
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, 'm', 8));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)realfunc(haystack1, 'm', 8));
	assert(testfunc(haystack1, 'm', 8) == realfunc(haystack1, 'm', 8));
}

void	test_memcmp(int (*testfunc)(const void *, const void *, size_t))
{
	// printf("Note that the standard only guarantees that the result should be positive, negative, or 0\n depending on the comparison between s1 and s2, not that we should have a result \nprecisely corresponding to the difference between the two ascii values.\n\n");

	// printf("Testing with ft_memcmp('ABC', 'ABC', 2), the result should be %i, and our result is %i\n", memcmp("ABC", "ABC", 2), testfunc("ABC", "ABC", 2));
	assert(testfunc("ABC", "ABC", 2) == 0);

	// printf("Testing with ft_memcmp('ABC', 'AB', 2), the result should be %i, and our result is %i\n", memcmp("ABC", "AB", 2), testfunc("ABC", "AB", 2));
	assert(testfunc("ABC", "AB", 2) == 0);

	// printf("Testing with ft_memcmp('ABA', 'ABZ', 2), the result should be %i, and our result is %i\n", memcmp("ABA", "ABZ", 2), testfunc("ABA", "ABZ", 2));
	assert(testfunc("ABA", "ABZ", 2) == 0);

	// printf("Testing with ft_memcmp('\\201', 'A', 2), the result should be %i, and our result is %i\n", memcmp("\201B", "AB", 2), testfunc("\201B", "AB", 2));
	assert(testfunc("\201B", "AB", 2) > 0);

	// printf("Testing with ft_memcmp('AAA', 'ZZZ', 0), the result should be %i, and our result is %i\n", memcmp("AAA", "ZZZ", 0), testfunc("AAA", "ZZZ", 0));
	assert(testfunc("AAA", "ZZZ", 0) == 0);

	// printf("Testing with ft_memcmp('', '', 6), the result should be %i, and our result is %i\n", memcmp("", "", 6), testfunc("", "", 0));
	assert(testfunc("", "", 6) == 0);

	// printf("Testing with ft_memcmp('', 'G', 6), the result should be %i, and our result is %i\n", memcmp("", "G", 1), testfunc("", "G", 1));
	assert(testfunc("", "G", 6) < 0);
}

void	test_strnstr(char* (*testfunc)(const char*, const char*, size_t))
{
	char haystack1[] = "Bonsoir messieurs dames";
	char needle1[] = "sieur";
    char destination[60];
	char ft_destination[60];

	destination[0] = '\0';
	ft_destination[0] = '\0';

	// printf("\nTesting finding the needle;\n\n");    
	// 
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %s\n", needle1);
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(haystack1, needle1, strlen(haystack1)));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(haystack1, needle1, strlen(haystack1)));
	assert(testfunc(haystack1, needle1, strlen(haystack1)) == strnstr(haystack1, needle1, strlen(haystack1)));

	// printf("\nTesting not finding the needle;\n\n");    
	// 
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %s\n", "houba houba");
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(haystack1, "houba houba", strlen(haystack1)));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(haystack1, "houba houba", strlen(haystack1)));
	assert(testfunc(haystack1, "houba houba", strlen(haystack1)) == strnstr(haystack1, "houba houba", strlen(haystack1)));

	// printf("\nTesting with an empty needle;\n\n");    
	// 
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %s\n", destination);
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(haystack1, destination, 1));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(haystack1, destination, 1));
	assert(testfunc(haystack1, destination, 1) == strnstr(haystack1, destination, 1));

	// printf("\nTesting with an empty haytack (I don't think that can count as an haystack);\n\n");    
// 
	// printf("Haysack: %s\n", ft_destination);
	// printf("Needle: %s\n", needle1);
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(ft_destination, needle1, 1));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(ft_destination, needle1, 1));
	assert(testfunc(ft_destination, needle1, 1) == strnstr(ft_destination, needle1, 1));

	// printf("\nTesting with an empty needle, and an empty haystack (what are we doing here, exactly?);\n\n");    
	// 
	// printf("Haysack: %s\n", destination);
	// printf("Needle: %s\n", ft_destination);
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(destination, ft_destination, 1));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(destination, ft_destination, 1));
	assert(testfunc(destination, ft_destination, 1) == strnstr(destination, ft_destination, 1));

	// printf("\nTesting with a needle that's right past the given number of bytes to traverse);\n\n");    
// 
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 'm');
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, "m", 8));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)strnstr(haystack1, "m", 8));
	assert(testfunc(haystack1, "m", 8) == strnstr(haystack1, "m", 8));

	// printf("\nTesting with a zero bytes read);\n\n");    
// 
	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %c\n", 'm');
    // printf("Pointer to the location of the needle with our function: %s\n", (char *)testfunc(haystack1, "m", 0));
	// printf("Pointer to the location of the needle with the real memchr: %s\n", (char *)strnstr(haystack1, "m", 0));
	assert(testfunc(haystack1, "m", 0) == strnstr(haystack1, "m", 0));

	// printf("\nTesting with a needle going past the amount of bytes given (the function must not return the haystack if it's cut off) );\n\n");    

	// printf("Haysack: %s\n", haystack1);
	// printf("Needle: %s\n", needle1);
    // printf("Pointer to the start of the location of the needle with our function: %s\n", testfunc(haystack1, needle1, 15));
	// printf("Pointer to the start of the location of the needle with the real strnstr: %s\n", strnstr(haystack1, needle1, 15));
	assert(testfunc(haystack1, needle1, 15) == strnstr(haystack1, needle1, 15));
}

void	test_atoi(int (*testfunc)(const char*))
{
	char num_in_ascii0[] = " +1234ab567";
	// char num_in_ascii0_special_chars[] = " +1234ab567";

	char num_in_ascii1[] = "		\n		\n \n\n\n++-2202oooe";
	// char num_in_ascii1_special_chars[] = "		\\n		\\n \\n\\n\\n++-2202oooe";

	char num_in_ascii2[] = "				\n\n\n\n2147483647oooe";
	// char num_in_ascii2_special_chars[] = "				\\n\\n\\n\\n2147483647oooe";

	char num_in_ascii3[] = "				\n\n\n\n-2147483648oooe";
	// char num_in_ascii3_special_chars[] = "				\\n\\n\\n\\n-2147483648oooe";

	char num_in_ascii4[] = "	\v \f\n \r\t\v-8\vooe";
	// char num_in_ascii4_special_chars[] = "	\\v \\f\\n \\r\\t\\v-8\\vooe";

	// char num_in_ascii5[] = "	\t	\r\t	\v\f	\n\n\n\n-2147483648893#ooe\r\td";
	// char num_in_ascii5_special_chars[] = "	\\t	\\r\\t	\\v\\f	\\n\\n\\n\\n-2147483648#ooe\\r\\td";


	// printf("\nTesting provided exemple;\n\n");
	// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii0_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii0));
	// printf("Expected result: %i\n", atoi(num_in_ascii0));
	assert(testfunc(num_in_ascii0) == atoi(num_in_ascii0));

	// printf("\nTesting basic behavior;\n\n");
	// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii1_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii1));
	// printf("Expected result: %i\n", atoi(num_in_ascii1));
	assert(testfunc(num_in_ascii1) == atoi(num_in_ascii1));

	// printf("\nTesting max positive int;\n\n");    
	// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii2_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii2));
	// printf("Expected result: %i\n", atoi(num_in_ascii2));
	assert(testfunc(num_in_ascii2) == atoi(num_in_ascii2));

	// printf("\nTesting int positive int;\n\n");
	// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii3_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii3));
	// printf("Expected result: %i\n", atoi(num_in_ascii3));
	assert(testfunc(num_in_ascii3) == atoi(num_in_ascii3));

	// printf("\nTesting all kinds of whitespaces;\n\n");
	// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii4_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii4));
	// printf("Expected result: %i\n", atoi(num_in_ascii4));
	assert(testfunc(num_in_ascii4) == atoi(num_in_ascii4));

	// printf("\nTesting overflowing int for curiosity;\n\n");
// 
	// printf("Our number in chars: \"%s\"\n", num_in_ascii5_special_chars);
    // printf("Result with our function: %i\n", testfunc(num_in_ascii5));
	// printf("Expected result: undefined, so it can be anything\n");

}

void	test_calloc(void *(*testfunc)(size_t, size_t))
{
	int *ptr;
	int *ptr2;
	int ite;

	ptr = malloc(400 * sizeof(int));
	for (ite = 0; ite < 400; ite++)
	{
		ptr[ite] = ite;
	}
	free(ptr);

	ptr = testfunc(400, sizeof(int));
	ptr2 = calloc(400, sizeof(int));
	assert(memcmp(ptr, ptr2, 400 * sizeof(int)) == 0);
	free(ptr);
	free(ptr2);

	ptr = testfunc(0, 12);
	ptr2 = testfunc(12, 0);
	assert(ptr == NULL);
	assert(ptr2 == NULL);
	free(ptr);
	free(ptr2);

	ptr = testfunc(3, SIZE_MAX);
	ptr2 = testfunc(SIZE_MAX, 400);
	assert(ptr == NULL);
	assert(ptr2 == NULL);
	free(ptr);
	free(ptr2);
}

void	test_strdup(char* (*testfunc)(char*))
{
	char src1[]= "hello, how are you doing? 42words forty-two; fifty+and+one";
	char src2[]= "";
	char *null_ptr = NULL; 
	
	// printf("Our original string is: %s\n", src1);
	char *dup1 = testfunc(src1);
	// printf("Our duplicated string is: %s\n", dup1);
	assert(strcmp(src1, dup1) == 0);
	free(dup1);

	// printf("Our original string is: %s\n", src2);
	char *dup2 = testfunc(src2);
	// printf("Our duplicated string is: %s\n", dup2);
	assert(strcmp(src2, dup2) == 0);
	free(dup2);

	// printf("Testing NULL pointer:\n");
	char *dup3 = testfunc(null_ptr);
	assert(dup3 == NULL);
	// printf("NULL pointer working!\n");
	free(dup3);
}

void	test_substr(char* (*testfunc)(const char*, unsigned int, size_t))
{
	char src1[] = "Hello";
	char src2[]= "hello, how are you doing? 42words forty-two; fifty+and+one";
	char src3[]= "";
	char *null_ptr = NULL; 
	
	char *dup1 = testfunc(src1, 6, 5);
	assert(strcmp(dup1, "") == 0);
	free(dup1);
	
	dup1 = testfunc(src1, 1, SIZE_MAX);
	assert(strcmp(dup1, "ello") == 0);
	free(dup1);

	dup1 = testfunc(src1, 6, 0);
	assert(strcmp(dup1, "") == 0);
	free(dup1);
	
	char *dup2 = testfunc(src2, 7, 3);
	assert(strcmp(dup2, "how") == 0);
	free(dup2);

	dup2 = testfunc(src2 , 0, 58);
	assert(strcmp(dup2, "hello, how are you doing? 42words forty-two; fifty+and+one") == 0);
	free(dup2);

	char *dup3 = testfunc(src3, 1, 1000000);
	assert(strcmp(dup3, "") == 0);
	free(dup3);

	dup3 = testfunc(null_ptr, 0, 8);
	assert(dup3 == NULL);
	free(dup3);
}

void	test_strjoin(char *(*testfunc)(const char*, const char*))
{
	char *result;
	char source[] = "abcdefghijklmnopqrstuvwxyzhhhhh";
	char *str_test = strdup("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	
	result = testfunc(source, str_test);
	// printf("string 1: %s\n", source);
	// printf("string 2: %s\n", str_test);
	// printf("%s\n", result);
	assert(strcmp(result, "abcdefghijklmnopqrstuvwxyzhhhhhABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0);

	// printf("\nTesting that the string that's returned isn't the same memory address as the first two\n");
	assert(result != source && result != str_test);
	free(result);

	result = testfunc("", str_test);
	// printf("string 1: %s\n", "");
	// printf("string 2: %s\n", str_test);
	// printf("%s\n", result);
	assert(strcmp(result, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0);
	free(result);

	result = testfunc(source, "");
	// printf("string 1: %s\n", source);
	// printf("string 2: %s\n", "");
	// printf("%s\n", result);
	assert(strcmp(result, "abcdefghijklmnopqrstuvwxyzhhhhh") == 0);
	free(result);

	result = testfunc("", "");
	// printf("string 1: %s\n", "");
	// printf("string 2: %s\n", "");
	// printf("%s\n", result);
	assert(strcmp(result, "") == 0);
	free(result);

	free(str_test);
}

void	test_strtrim(char *(*tesftunc)(const char *, const char *))
{
	char string[] = "#Hello#/truc/6machin6";
	char charset[] = "#/6*";

	char *trimmed;
	trimmed = tesftunc(string, charset);
	// printf("Our original string: %s\n", string);
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "Hello#/truc/6machin");
	assert(strcmp(trimmed, "Hello#/truc/6machin") == 0);
	free(trimmed);

	trimmed = tesftunc(string, "");
	// printf("Our original string: %s\n", string);
	// printf("Our separators: %s\n", "");
	// printf("Our string: \n %s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "#Hello#/truc/6machin6");
	assert(strcmp(trimmed, "#Hello#/truc/6machin6") == 0);
	free(trimmed);

	trimmed = tesftunc("", charset);
	// printf("Our original string: %s\n", "");
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "");
	assert(strcmp(trimmed, "") == 0);
	free(trimmed);

	trimmed = tesftunc("##*#/66/6", charset);
	// printf("Our original string: %s\n", "##*#/66/6");
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "");
	assert(strcmp(trimmed, "") == 0);
	free(trimmed);

	trimmed = tesftunc("Hiiiiiii!##*#/66/6", charset);
	// printf("Our original string: %s\n", "##*#/66/6");
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "Hiiiiiii!");
	assert(strcmp(trimmed, "Hiiiiiii!") == 0);
	free(trimmed);

	trimmed = tesftunc("##*#/66/6Nooooooo!", charset);
	// printf("Our original string: %s\n", "##*#/66/6");
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "Nooooooo!");
	assert(strcmp(trimmed, "Nooooooo!") == 0);
	free(trimmed);

	trimmed = tesftunc("Sorry, what's going on?", charset);
	// printf("Our original string: %s\n", "Sorry, what's going on?");
	// printf("Our separators: %s\n", charset);
	// printf("Our string: \n%s\n", trimmed);
	// printf("Should be identical to: \n%s\n", "Sorry, what's going on?");
	assert(strcmp(trimmed, "Sorry, what's going on?") == 0);
	free(trimmed);
}

void	test_split(char **(*tesftunc)(const char *, char))
{
	char string[] = "#Hello#/truc/6machin6";
	char string2[] = "#Hello#      ";
	char string3[] = "ooooooooooooooo";
	char string4[] = "#Hello#/truc/6machin6";
	char string5[] = "";

	int ite = 0;
	char **split;
	char **array_of_arrays = malloc(8 * 4);
	array_of_arrays[0] = "#Hello#";
	array_of_arrays[1] = "truc";
	array_of_arrays[2] = "6machin6";
	array_of_arrays[3] = "Hello";
	split = tesftunc(string, '/');
	// printf("Our original string: %s\n", string);
	// printf("Our separator: %c\n", '/');
	while (split[ite])
	{
		// printf("Our string: \n%s\n", split[ite]);
		// printf("Should be identical to: \n%s\n", array_of_arrays[ite]);
		assert(strcmp(array_of_arrays[ite], split[ite]) == 0);
		free(split[ite]);
		ite++;
	}
	free(split);

	ite = 0;
	split = tesftunc(string2, ' ');
	// printf("Our original string: %s\n", string2);
	// printf("Our separator: %s\n", "a space");
	while (split[ite])
	{
		// printf("Our string: \n%s\n", split[ite]);
		// printf("Should be identical to: \n%s\n", array_of_arrays[ite]);
		assert(strcmp(array_of_arrays[ite], split[ite]) == 0);
		free(split[ite]);
		ite++;
	}
	free(split);

	split = tesftunc(string3, 'o');
	// printf("\nOur original string: %s\n", string3);
	// printf("Our separator: %c\n", 'o');
	assert(split[ite] == NULL);
	free(split[ite]);
	free(split);

	ite = 0;
	// printf("Testing if our delimitor is \\0:\n");
	// printf("\nOur original string: %s\n", string4);
	// printf("Our separator: %c\n", '\0');
	split = tesftunc(string4, '\0');
	while (split[ite])
	{
		// printf("Our string4: \n%s\n", split[ite]);
		// printf("Should be identical to: \n%s\n\n", string4);

		assert(strcmp(string4, split[ite]) == 0);
		free(split[ite]);

		ite++;
	}
	free(split);

	// printf("Testing if our string is empty:\n");
	// printf("\nOur original string: %s\n", string5);
	// printf("Our separator: %c\n", 'o');
	split = tesftunc(string5, 'o');
	assert(split[0] == NULL);
	free(split[0]);
	free(split);

	split = tesftunc(string, ' ');
	// printf("\n\nTesting if our separators are not in the string:\n");
	// printf("\nOur original string: %s\n", string2);
	// printf("Our string: \n%s\n", split[0]);
	// printf("Should be identical to: \n%s\n", string);
	assert(strcmp(string, split[0]) == 0);
	free(split[0]);

	free(split);
	free(array_of_arrays);
}

void	test_itoa(char *(*testfunc)(int))
{
	// printf("test: %s\n", testfunc(0));
	assert(strcmp(testfunc(0), "0") == 0);
	assert(strcmp(testfunc(9), "9") == 0);
	assert(strcmp(testfunc(-9), "-9") == 0);
	assert(strcmp(testfunc(12345), "12345") == 0);
	assert(strcmp(testfunc(2147483647), "2147483647") == 0);
	assert(strcmp(testfunc(-2147483648), "-2147483648") == 0);
	// printf("test: %s\n", testfunc(-2147483648));
	assert(strcmp(testfunc(10), "10") == 0);
	assert(strcmp(testfunc(100), "100") == 0);
	assert(strcmp(testfunc(1000), "1000") == 0);
	// printf("test: %s\n", testfunc(1000));
	assert(strcmp(testfunc(-99), "-99") == 0);
	assert(strcmp(testfunc(-999), "-999") == 0);
	assert(strcmp(testfunc(-9999), "-9999") == 0);
	// printf("test: %s\n", testfunc(-9999));

}

void	test_strmapi(char *(*testfunc)(const char*, char (*f)(unsigned int, char)))
{
	char *str_mapi;

	str_mapi = testfunc("Hello, World!", ft_toupper_even);
	assert(strcmp(str_mapi, "HeLlO, WOrLd!") == 0);
	free(str_mapi);

	str_mapi = testfunc("", ft_toupper_even);
	assert(memcmp(str_mapi, "", 1) == 0);
	free(str_mapi);

	str_mapi = testfunc("Hello, World!", NULL);
	assert(str_mapi == NULL);
	free(str_mapi);

	str_mapi = testfunc(NULL, ft_toupper_even);
	assert(str_mapi == NULL);
	free(str_mapi);
}

void	test_striteri(void (*testfunc)(char*, void (*f)(unsigned int, char *)))
{
	char *str_iteri;
	str_iteri = strdup("Hello, World!");
	char *str_iteri2;
	str_iteri2 = strdup("");
	char *str_iteri3;
	str_iteri3 = strdup("Hello, World!");
	char *str_iteri4;
	str_iteri4 = NULL;

	testfunc(str_iteri, ft_toupper_even_pointer);
	assert(strcmp(str_iteri, "HeLlO, WOrLd!") == 0);

	testfunc(str_iteri, ft_toupper_even_pointer);
	assert(memcmp(str_iteri2, "", 1) == 0);

	testfunc(str_iteri3, NULL);

	testfunc(str_iteri4, ft_toupper_even_pointer);
	assert(str_iteri4 == NULL);

	free(str_iteri);
	free(str_iteri2);
	free(str_iteri3);

}

void	test_putchar_fd(void (*testfunc)(char, int))
{
	char path[] = "./putchar_fd_test_XXXXXX";
	char buffer[256];
	int uchar;
	int fd;
	ssize_t value_returned_by_read;

	// Testing writing every unsigned char value into my file.
	uchar = 0;
	fd = mkstemp(path);
	while (uchar <= 255)
	{
		testfunc((char)uchar, fd);
		uchar++;
	}
	lseek(fd, 0, SEEK_SET);
	value_returned_by_read = read(fd, buffer, sizeof(buffer));

	if (value_returned_by_read != 256)
		printf("Something went wrong with the amount of bytes read\n");
	uchar = 0;
	while (uchar <= 255)
	{
		// printf("Our char number %hhu in our file: %c\n", uchar, buffer[uchar]);
		if (buffer[uchar] != (char)uchar)
			printf("Something went wrong with our char number %hhu in our file: %c\n", uchar, buffer[uchar]);
		uchar++;
	}

	// Testing just writing a few characters at the start of my file, and seeing if the rest is still in there.
	lseek(fd, 0, SEEK_SET);
	testfunc('4', fd);
	testfunc('2', fd);
	testfunc('\n', fd);
	testfunc('\0', fd);
	testfunc('!', fd);

	lseek(fd, 0, SEEK_SET);
	value_returned_by_read = read(fd, buffer, 6);
	assert(value_returned_by_read == 6);
	assert(memcmp(buffer, "42\n\0!\005", 6) == 0);

    close(fd);
    unlink(path);
}

void	test_putstr_fd(void (*testfunc)(char *, int), char *input, char *expected, size_t expected_len)
{
	char path[] = "./putstr_fd_test_XXXXXX";
	char buffer[256];
	int fd;
	ssize_t value_returned_by_read;

	fd = mkstemp(path);
	testfunc(input, fd);

	lseek(fd, 0, SEEK_SET);
	value_returned_by_read = read(fd, buffer, expected_len);

	if (value_returned_by_read != (ssize_t)expected_len)
	{
		printf("Something went wrong with the amount of bytes read\n");
		assert(value_returned_by_read == (ssize_t)expected_len);
	}
	if (memcmp(buffer, expected, expected_len) != 0)
	{
		printf("Something went wrong with the string that got written!\n");
		assert(memcmp(buffer, expected, expected_len) == 0);
	}

    close(fd);
    unlink(path);
}

void	test_putnbr_fd(void (*testfunc)(int, int), int num)
{
	char path[] = "./putnbr_fd_test_XXXXXX";
	char expected[16];
	char buffer[32];
	int fd;
	int value_returned_by_snprintf;
	ssize_t value_returned_by_read;

	value_returned_by_snprintf = snprintf(expected, sizeof(expected), "%d", num);

	fd = mkstemp(path);
	testfunc(num, fd);
	lseek(fd, 0, SEEK_SET);
	value_returned_by_read = read(fd, buffer, sizeof(buffer));

	if (value_returned_by_read != value_returned_by_snprintf)
	{
		printf("value_returned_by_read: %zu value_returned_by_snprintf: %i\n", value_returned_by_read, value_returned_by_snprintf);
		printf("Something went wrong with the amount of bytes read\n");
		assert(value_returned_by_read == value_returned_by_snprintf);
	}
	if (memcmp(buffer, expected, value_returned_by_snprintf) != 0)
	{
		printf("Something went wrong with the string that got written!\n");
		assert(memcmp(buffer, expected, value_returned_by_snprintf) == 0);
	}

    close(fd);
    unlink(path);
}

void	test_ft_lstnew(t_list *(*testfunc)(void *))
{
	t_list	*s_linked_list;
	int		*current_content;
	int		index;

	current_content = malloc(sizeof(*current_content));
	if (!current_content)
		return ;
	// printf("\nPtr: %p\n", current_content);

	index = 0;
	*current_content = index;
	// printf("\nPointer to our content: %p\n\n", current_content);

    s_linked_list = testfunc(current_content);
    // printf("The returned structure:\n");

	int pos = 0;
	while (pos < 1)
	{
		// printf("Content: %d\n", *((int *)(s_linked_list[pos].content)));
		// printf("Position in linked list: %p\n", s_linked_list[pos].content);
		// printf("Valeur pointer vers la prochaine node: %p\n", s_linked_list[pos].next);
		assert(s_linked_list[pos].content == current_content);
		assert(*((int *)(s_linked_list[pos].content)) == 0);
		assert(s_linked_list[pos].next == NULL);

		free(s_linked_list[pos].content);
		pos++;
	}
	free(s_linked_list);
}

void	test_ft_lstadd_front(void (*testfunc)(t_list **, t_list *))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*s_linked_list_node_tmp;
	t_list	*head;


    s_linked_list_node1 = ft_lstnew("1");
	head = s_linked_list_node1;
	s_linked_list_node2 = ft_lstnew("2");


	/* Test with list with only one node */
    testfunc(&head, s_linked_list_node2);
	assert(head == s_linked_list_node2);
	assert(s_linked_list_node2->next == s_linked_list_node1);
	assert(s_linked_list_node1->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/* Test empty list */
	s_linked_list_node1 = ft_lstnew("1");
	head = NULL;

    testfunc(&head, s_linked_list_node1);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	
	
	/* Test with a longer list */
    s_linked_list_node1 = ft_lstnew("1");
	s_linked_list_node2 = ft_lstnew("2");
	s_linked_list_node3 = ft_lstnew("3");
	s_linked_list_node4 = ft_lstnew("4");
	s_linked_list_node5 = ft_lstnew("5");

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4; 

	testfunc(&head, s_linked_list_node5);
	assert(head == s_linked_list_node5);
	assert(s_linked_list_node5->next == s_linked_list_node1);
	assert(s_linked_list_node1->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == s_linked_list_node3);
	assert(s_linked_list_node3->next == s_linked_list_node4);
	assert(s_linked_list_node4->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/*Testing with calling the function multiple times in a row*/
	int num_array[3] = {1, 2, 3};
	head = NULL;

	testfunc(&head, ft_lstnew(&num_array[0]));
	testfunc(&head, ft_lstnew(&num_array[1]));
	testfunc(&head, ft_lstnew(&num_array[2]));

	s_linked_list_node_tmp = head;

	for (int ite = 2; ite >= 0; ite--)
	{
		assert(s_linked_list_node_tmp != NULL);
		assert(s_linked_list_node_tmp->content == &num_array[ite]);
		s_linked_list_node_tmp = s_linked_list_node_tmp->next;
	}
	assert(s_linked_list_node_tmp == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, int_to_str);
	free_list(head);

	/* Testing if new node to insert is a NULL pointer, the list should not be modified */
	s_linked_list_node1 = ft_lstnew("1");
	head = s_linked_list_node1;
	testfunc(&head, NULL);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/* Testing if the given pointer to the head of the list is NULL, it shouldn't return errors */
	s_linked_list_node1 = ft_lstnew("1");

	ft_lstadd_front(NULL, s_linked_list_node1);
	free_list(s_linked_list_node1);
	
}

void	test_ft_lstsize(unsigned int (*testfunc)(t_list *))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*head;
	unsigned int count;


	/* Test with NULL */
    count = testfunc(NULL);
	assert(count == 0);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(NULL, str_to_str);
	// printf("Its given size: %d\n", count);	
 
	/* Test list of length 1 */
	s_linked_list_node1 = ft_lstnew("1");

    count = testfunc(s_linked_list_node1);
	assert(count == 1);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(s_linked_list_node1, str_to_str);
	// printf("Its given size: %d\n", count);
	free_list(s_linked_list_node1);


	/* Test with a longer list */
    s_linked_list_node1 = ft_lstnew("1");
	s_linked_list_node2 = ft_lstnew("2");
	s_linked_list_node3 = ft_lstnew("3");
	s_linked_list_node4 = ft_lstnew("4");

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4;

	count = testfunc(head);
	assert(count == 4);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	// printf("Its given size: %d\n", count);	
	free_list(head);

}

void	test_ft_lstlast(t_list *(*testfunc)(t_list *))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*head;
	t_list	*last;

    s_linked_list_node1 = ft_lstnew("1");
	head = s_linked_list_node1;

	/* Test with list with only one node */
    last = testfunc(head);
	assert(last == s_linked_list_node1);
	assert(last->next == NULL);
    // printf("\nThe returned node:\n");
	// ft_lstprint(last, str_to_str);
	free_list(head);

	/* Test empty list */
    last = testfunc(NULL);
	assert(last == NULL);
    // printf("\nThe returned last node:\n");
	// ft_lstprint(last, str_to_str);

	/* Test with a longer list */
    s_linked_list_node1 = ft_lstnew("1");
	s_linked_list_node2 = ft_lstnew("2");
	s_linked_list_node3 = ft_lstnew("3");
	s_linked_list_node4 = ft_lstnew("4");

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2;
	s_linked_list_node2->next = s_linked_list_node3;
	s_linked_list_node3->next = s_linked_list_node4;

	last = testfunc(head);
	assert(last == s_linked_list_node4);
	assert(last->next == NULL);
    // printf("\nThe returned node:\n");
	// ft_lstprint(last, str_to_str);
	free_list(head);	
}

void	test_ft_lstadd_back(void (*testfunc)(t_list **, t_list *))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*s_linked_list_node_tmp;
	t_list	*head;
	char 	*string;

	string = strdup("Hello, World!");
    s_linked_list_node1 = ft_lstnew(string);
	head = s_linked_list_node1;
	s_linked_list_node2 = ft_lstnew("2");


	/* Test with list with only one node */
    testfunc(&head, s_linked_list_node2);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/* Test empty list */
	s_linked_list_node1 = ft_lstnew("1");
	head = NULL;

    testfunc(&head, s_linked_list_node1);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/* Test with a longer list */
    s_linked_list_node1 = ft_lstnew("1");
	s_linked_list_node2 = ft_lstnew("2");
	s_linked_list_node3 = ft_lstnew("3");
	s_linked_list_node4 = ft_lstnew("4");
	s_linked_list_node5 = ft_lstnew("5");

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4; 

	testfunc(&head, s_linked_list_node5);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == s_linked_list_node3);
	assert(s_linked_list_node3->next == s_linked_list_node4);
	assert(s_linked_list_node4->next == s_linked_list_node5);
	assert(s_linked_list_node5->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/*Testing with calling the function multiple times in a row*/
	int num_array[3] = {1, 2, 3};
	head = NULL;

	testfunc(&head, ft_lstnew(&num_array[0]));
	testfunc(&head, ft_lstnew(&num_array[1]));
	testfunc(&head, ft_lstnew(&num_array[2]));

	s_linked_list_node_tmp = head;

	for (int ite = 0; ite < 3; ite++)
	{
		assert(s_linked_list_node_tmp != NULL);
		assert(s_linked_list_node_tmp->content == &num_array[ite]);
		s_linked_list_node_tmp = s_linked_list_node_tmp->next;
	}
	assert(s_linked_list_node_tmp == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, int_to_str);
	free_list(head);

	/* Testing if new node to insert is a NULL pointer, the list should not be modified */
	s_linked_list_node1 = ft_lstnew("1");
	head = s_linked_list_node1;
	testfunc(&head, NULL);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->next == NULL);
    // printf("\nThe returned structure:\n");
	// ft_lstprint(head, str_to_str);
	free_list(head);

	/* Testing if the given pointer to the head of the list is NULL, it shouldn't return errors */
	s_linked_list_node1 = ft_lstnew("1");

	ft_lstadd_front(NULL, s_linked_list_node1);
	free_list(s_linked_list_node1);
	
}

void	test_ft_lstdelone(void (*testfunc)(t_list *, void (*del)(void *)))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*head;
	char	*string;

	string = strdup("Hello, World!");
    s_linked_list_node1 = ft_lstnew(string);
	head = s_linked_list_node1;

	/* Test with list with only one node, record that would happen if I delete */
	number_of_calls_to_del = 0;
    testfunc(head, del_fake_record);
	assert(number_of_calls_to_del == 1);
	assert(recorded_pointers[0] == string);

	/* Test with list with only one node, actually free the data */
	free(string);

	/* Test empty list */
	head = NULL;
	number_of_calls_to_del = 0;
    testfunc(head, del_fake_record);
	assert(number_of_calls_to_del == 0);

	/* Testing if the given del function is a NULL pointer instead */
	string = strdup("Hello, World!");
	s_linked_list_node1 = ft_lstnew(string);
	head = s_linked_list_node1;
	testfunc(head, NULL);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->content == string);

	testfunc(head, del_free);

	/* Test with a longer list, deleting in the middle of it */
	int a = 1, b = 2, c = 3, d = 4, e = 5;
    s_linked_list_node1 = ft_lstnew(&a);
	s_linked_list_node2 = ft_lstnew(&b);
	s_linked_list_node3 = ft_lstnew(&c);
	s_linked_list_node4 = ft_lstnew(&d);
	s_linked_list_node5 = ft_lstnew(&e);

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4;
	s_linked_list_node4->next = s_linked_list_node5; 

	number_of_calls_to_del = 0;
	s_linked_list_node2->next = s_linked_list_node4; // Exemple of relinking the list before deleting
	testfunc(s_linked_list_node3, del_fake_record);
	assert(number_of_calls_to_del == 1);
	assert(recorded_pointers[0] == &c);
	assert(s_linked_list_node1->content == &a);
	assert(s_linked_list_node2->content == &b);
	assert(s_linked_list_node4->content == &d);
	assert(s_linked_list_node5->content == &e);
	assert(s_linked_list_node1->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == s_linked_list_node4);
	assert(s_linked_list_node4->next == s_linked_list_node5);
	assert(s_linked_list_node5->next == NULL);
	free_list(head);
}

void	test_ft_lstclear(void (*testfunc)(t_list **, void (*del)(void *)))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*head;
	char	*string;

	string = strdup("Hello, World!");
    s_linked_list_node1 = ft_lstnew(string);
	head = s_linked_list_node1;

	/* Test with list with only one node, record that would happen if I delete the content */
	number_of_calls_to_del = 0;
    testfunc(&head, del_fake_record);
	assert(head == NULL);
	assert(number_of_calls_to_del == 1);
	assert(recorded_pointers[0] == string);

	/* Test empty list */
	head = NULL;
	number_of_calls_to_del = 0;
    testfunc(&head, del_fake_record);
	assert(number_of_calls_to_del == 0);

	/* Testing if the given del function is a NULL pointer instead */
	string = strdup("Hello, World!");
	s_linked_list_node1 = ft_lstnew(string);
	head = s_linked_list_node1;
	testfunc(&head, NULL);
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->content == string);

	testfunc(&head, del_free);

	/* Test with a longer list, deleting in the middle of it */
	int a = 1, b = 2, c = 3, d = 4, e = 5;
    s_linked_list_node1 = ft_lstnew(&a);
	s_linked_list_node2 = ft_lstnew(&b);
	s_linked_list_node3 = ft_lstnew(&c);
	s_linked_list_node4 = ft_lstnew(&d);
	s_linked_list_node5 = ft_lstnew(&e);

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4;
	s_linked_list_node4->next = s_linked_list_node5; 

	number_of_calls_to_del = 0;

	/* Reminder of why ft_lstclear(&s_linked_list_node3, del_fake_record) doesn't work,
	but ft_lstclear(&s_linked_list_node2->next, del_fake_record) does. 
	
	Both s_linked_list_node3 (the variable) and node2->next (the field) hold the same address,
	but they are two separate pointer copies stored in two different places.

	ft_lstclear(&s_linked_list_node3, ...): frees node 3, then nulls the variable. 
	Node 2's next field is a different copy and is never touched, 
	so it still holds the address of the now-freed node 3. 
	That's a dangling pointer, and your assert node2->next == NULL correctly fails.
	ft_lstclear(&s_linked_list_node2->next, ...): frees node 3, 
	then nulls the field itself, so node2->next == NULL holds. */

	testfunc(&s_linked_list_node2->next, del_fake_record);
	assert(number_of_calls_to_del == 3);
	assert(recorded_pointers[0] == &c);
	assert(recorded_pointers[1] == &d);
	assert(recorded_pointers[2] == &e);
	assert(s_linked_list_node1->content == &a);
	assert(s_linked_list_node2->content == &b);
	assert(s_linked_list_node1->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == NULL);
}

void	test_ft_lstiter(void (*testfunc)(t_list *, void (*f)(void *)))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*head;
	char	*string1;
	char	*string2;

	/* Test with modifying a string */
	string1 = strdup("Hello, ");
	string2 = strdup("World!");
    s_linked_list_node1 = ft_lstnew(string1);
	s_linked_list_node2 = ft_lstnew(string2);
	s_linked_list_node1->next = s_linked_list_node2;
	head = s_linked_list_node1;

	number_of_calls_to_del = 0;
    testfunc(head, ft_toupper_void);
	assert(strcmp(string1, "HELLO, ") == 0);
	assert(strcmp(string2, "WORLD!") == 0);
	assert(head->content == string1);
	assert(head->next == s_linked_list_node2);
	assert(s_linked_list_node2->next == NULL);
	free_list(head);

	/* Test empty list */
	head = NULL;
	number_of_calls_to_del = 0;
    testfunc(head, del_fake_record);
	assert(number_of_calls_to_del == 0);

	/* Testing if the given del function is a NULL pointer instead */
	s_linked_list_node1 = ft_lstnew(string1);
	head = s_linked_list_node1;
	testfunc(head, NULL); 
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->content == string1);
	free_list(head);
	free(string1);
	free(string2);

	/* Test with a longer list, checking if our f function is indeed called on every element of the list */
	int int_array[5] = {1, 2, 3, 4, 5};

    s_linked_list_node1 = ft_lstnew(&int_array[0]);
	s_linked_list_node2 = ft_lstnew(&int_array[1]);
	s_linked_list_node3 = ft_lstnew(&int_array[2]);
	s_linked_list_node4 = ft_lstnew(&int_array[3]);
	s_linked_list_node5 = ft_lstnew(&int_array[4]);

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4;
	s_linked_list_node4->next = s_linked_list_node5; 

	number_of_calls_to_del = 0;

	testfunc(head, del_fake_record);
	assert(number_of_calls_to_del == 5);
	assert(recorded_pointers[0] == &int_array[0]);
	assert(recorded_pointers[1] == &int_array[1]);
	assert(recorded_pointers[2] == &int_array[2]);
	assert(recorded_pointers[3] == &int_array[3]);
	assert(recorded_pointers[4] == &int_array[4]);
	free_list(head);
}

void	test_ft_lstmap(t_list *(*testfunc)(t_list *, void *(*f)(void *), void (*del)(void *)))
{
	t_list	*s_linked_list_node1;
	t_list	*s_linked_list_node2;
	t_list	*s_linked_list_node3;
	t_list	*s_linked_list_node4;
	t_list	*s_linked_list_node5;
	t_list	*head;
	t_list	*dup_head;
	char	*string1;
	char	*string2;

	/* Test with modifying a string */
	string1 = strdup("Hello, ");
	string2 = strdup("World!");
    s_linked_list_node1 = ft_lstnew(string1);
	s_linked_list_node2 = ft_lstnew(string2);
	s_linked_list_node1->next = s_linked_list_node2;
	head = s_linked_list_node1;

	number_of_calls_to_del = 0;
    dup_head = testfunc(head, ft_toupper_dup_void, del_free);
	assert(dup_head != NULL);
	assert(strcmp(dup_head->content, "HELLO, ") == 0);
	assert(strcmp(dup_head->next->content, "WORLD!") == 0);
	assert(dup_head->next->next == NULL);

	/* Checking we're indeed dealing with different lists*/
	assert(dup_head != head);
	assert(dup_head->next != head->next);
	assert(head->content != dup_head->content);

	free_list_and_contents(head);
	free_list_and_contents(dup_head);

	/* Test empty list */
	head = NULL;
	number_of_calls_to_del = 0;
    testfunc(head, del_fake_record_map, del_nothing);
	assert(number_of_calls_to_del == 0);

	/* Testing if the given f function is a NULL pointer instead */
	string1 = strdup("Hello, ");

	s_linked_list_node1 = ft_lstnew(string1);
	head = s_linked_list_node1;
	testfunc(head, NULL, del_free); 
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->content == string1);
	free_list(head);

	/* Testing if the given del function is a NULL pointer instead */
	s_linked_list_node1 = ft_lstnew(string1);
	head = s_linked_list_node1;
	testfunc(head, del_fake_record_map, NULL); 
	assert(head == s_linked_list_node1);
	assert(s_linked_list_node1->content == string1);
	free_list(head);

	free(string1);

	/* Test with a longer list, checking if our f function is indeed called on every element of the list */
	int int_array[5] = {1, 2, 3, 4, 5};

    s_linked_list_node1 = ft_lstnew(&int_array[0]);
	s_linked_list_node2 = ft_lstnew(&int_array[1]);
	s_linked_list_node3 = ft_lstnew(&int_array[2]);
	s_linked_list_node4 = ft_lstnew(&int_array[3]);
	s_linked_list_node5 = ft_lstnew(&int_array[4]);

	head = s_linked_list_node1;
	s_linked_list_node1->next = s_linked_list_node2; 
	s_linked_list_node2->next = s_linked_list_node3; 
	s_linked_list_node3->next = s_linked_list_node4;
	s_linked_list_node4->next = s_linked_list_node5; 

	number_of_calls_to_del = 0;

	dup_head = testfunc(head, del_fake_record_map, del_nothing);
	assert(number_of_calls_to_del == 5);
	assert(recorded_pointers[0] == &int_array[0]);
	assert(recorded_pointers[1] == &int_array[1]);
	assert(recorded_pointers[2] == &int_array[2]);
	assert(recorded_pointers[3] == &int_array[3]);
	assert(recorded_pointers[4] == &int_array[4]);

	assert(dup_head->content == &int_array[0]);
	assert(dup_head->next->content == &int_array[1]);
	assert(dup_head->next->next->content == &int_array[2]);
	assert(dup_head->next->next->next->content == &int_array[3]);
	assert(dup_head->next->next->next->next->content == &int_array[4]);

	free_list(head);
	free_list(dup_head);
}


int	main(void)
{
	printf("Testing ft_isalpha:\n");
	assert((bool)ft_isalpha('a') == (bool)isalpha('a'));
	assert((bool)ft_isalpha('A') == (bool)isalpha('A'));
	assert((bool)ft_isalpha('0') == (bool)isalpha('0'));
	assert((bool)ft_isalpha(')') == (bool)isalpha(')'));
	printf("...\nTests ft_isalpha passed!\n\n\n");

	printf("Testing ft_isdigit:\n");
	assert((bool)ft_isdigit('a') == (bool)isdigit('a'));
	assert((bool)ft_isdigit('A') == (bool)isdigit('A'));
	assert((bool)ft_isdigit('0') == (bool)isdigit('0'));
	assert((bool)ft_isdigit(')') == (bool)isdigit(')'));
	printf("...\nTests ft_isdigit passed!\n\n\n");

	printf("Testing ft_isalnum:\n");
	assert((bool)ft_isalnum('a') == (bool)isalnum('a'));
	assert((bool)ft_isalnum('A') == (bool)isalnum('A'));
	assert((bool)ft_isalnum('0') == (bool)isalnum('0'));
	assert((bool)ft_isalnum(')') == (bool)isalnum(')'));
	printf("...\nTests ft_isalnum passed!\n\n\n");

	printf("Testing ft_isascii:\n");
	assert((bool)ft_isascii('a') == (bool)isascii('a'));
	assert((bool)ft_isascii('A') == (bool)isascii('A'));
	assert((bool)ft_isascii('0') == (bool)isascii('0'));
	assert((bool)ft_isascii(')') == (bool)isascii(')'));
	assert((bool)ft_isascii(256) == (bool)isascii(256));
	assert((bool)ft_isascii(-1) == (bool)isascii(-1));
	assert((bool)ft_isascii(127) == (bool)isascii(127));
	assert((bool)ft_isascii(128) == (bool)isascii(128));
	printf("...\nTests ft_isascii passed!\n\n\n");

	printf("Testing ft_isprint:\n");
	assert((bool)ft_isprint('a') == (bool)isprint('a'));
	assert((bool)ft_isprint('A') == (bool)isprint('A'));
	assert((bool)ft_isprint('0') == (bool)isprint('0'));
	assert((bool)ft_isprint(')') == (bool)isprint(')'));
	assert((bool)ft_isprint(13) == (bool)isprint(13));
	assert((bool)ft_isprint(31) == (bool)isprint(31));
	assert((bool)ft_isprint(32) == (bool)isprint(32));
	// Removing this one because it's undefined behavior
	// assert((bool)ft_isprint(256) == (bool)isprint(256));
	assert((bool)ft_isprint(-1) == (bool)isprint(-1));
	assert((bool)ft_isprint(127) == (bool)isprint(127));
	assert((bool)ft_isprint(128) == (bool)isprint(128));
	printf("...\nTests ft_isprint passed!\n\n\n");

	// printf("...\n%ld\n\n", sizeof(size_t));

	printf("Testing ft_strlen:\n");
	test_strlen(ft_strlen);
	printf("...\nTests ft_strlen passed!\n\n\n");

	printf("Testing ft_memset:\n");
	test_memset(ft_memset);
	printf("...\nTests ft_memset passed!\n\n\n");

	printf("Testing ft_bzero:\n");
	test_bzero(ft_bzero);
	printf("...\nTests ft_bzero passed!\n\n\n");

	printf("Testing ft_memcpy:\n");
	test_memcpy(ft_memcpy);
	/* I have to test this here because my compiler is not taking into account
	my declaration of the restrict keyword when I pass ft_memcpy as a function pointer,
	changing its behavior */

	// char overlapping_buffer[] = "abcdefghijklmnopqrstuvwxyz";
	// ft_memcpy(overlapping_buffer + 8, overlappingm:\n");_buffer + 8, 8);
	// for (int ite = 0; ite < 26; ite++)
	// 	printf("%c", overlapping_buffer[ite]);
	// printf("\n");
	printf("...\nTests ft_memcpy passed!\n\n\n");

	printf("Testing ft_memmove:\n");
	test_memmove(ft_memmove);
	printf("...\nTests ft_memmove passed!\n\n\n");

	printf("Testing ft_strlcpy:\n");
	test_strlcpy(ft_strlcpy);
	printf("...\nTests ft_strlcpy passed!\n\n\n");

	printf("Testing ft_strlcat:\n");
	test_strlcat(ft_strlcat);
	printf("...\nTests ft_strlcat passed!\n\n\n");

	printf("Testing ft_toupper:\n");
	assert(ft_toupper('a') == toupper('a'));
	assert(ft_toupper('A') == toupper('A'));
	assert(ft_toupper('0') == toupper('0'));
	assert(ft_toupper(')') == toupper(')'));
	printf("...\nTests ft_toupper passed!\n\n\n");

	printf("Testing ft_tolower:\n");
	assert(ft_tolower('a') == tolower('a'));
	assert(ft_tolower('A') == tolower('A'));
	assert(ft_tolower('0') == tolower('0'));
	assert(ft_tolower(')') == tolower(')'));
	printf("...\nTests ft_tolower passed!\n\n\n");

	printf("Testing ft_strchr:\n");
	test_strchr(ft_strchr, strchr);
	printf("...\nTests ft_strchr passed!\n\n\n");

	printf("Testing ft_strrchr:\n");
	test_strchr(ft_strrchr, strrchr);
	printf("...\nTests ft_strrchr passed!\n\n\n");

	printf("Testing ft_strncmp:\n");
	test_strncmp(ft_strncmp);
	printf("...\nTests ft_strncmp passed!\n\n\n");

	printf("Testing ft_memchr:\n");
	test_memchr(ft_memchr, memchr);
	printf("...\nTests ft_memchr passed!\n\n\n");

	printf("Testing ft_memcmp:\n");
	test_memcmp(ft_memcmp);
	printf("...\nTests ft_memcmp passed!\n\n\n");

	printf("Testing ft_strnstr:\n");
	test_strnstr(ft_strnstr);
	printf("...\nTests ft_strnstr passed!\n\n\n");

	printf("Testing ft_atoi:\n");
	test_atoi(ft_atoi);
	printf("...\nTests ft_atoi Passed!\n\n\n");

	printf("Testing ft_calloc:\n");
	test_calloc(ft_calloc);
	printf("...\nTests ft_calloc Passed!\n\n\n");

	printf("Testing ft_strdup:\n");
	test_strdup(ft_strdup);
	printf("...\nTests ft_strdup Passed!\n\n\n");

	printf("Testing ft_substr:\n");
	test_substr(ft_substr);
	printf("...\nTests ft_substr Passed!\n\n\n");

	printf("Testing ft_strjoin:\n");
	test_strjoin(ft_strjoin);
	printf("...\nTests ft_strjoin Passed!\n\n\n");

	printf("Testing ft_strtrim:\n");
	test_strtrim(ft_strtrim);
	printf("...\nTests ft_strtrim Passed!\n\n\n");

	printf("Testing ft_split:\n");
	test_split(ft_split);
	printf("...\nTests ft_split Passed!\n\n\n");

	printf("Testing ft_itoa:\n");
	test_itoa(ft_itoa);
	printf("...\nTests ft_itoa Passed!\n\n\n");

	printf("Testing ft_strmapi:\n");
	test_strmapi(ft_strmapi);
	printf("...\nTests ft_strmapi Passed!\n\n\n");	

	printf("Testing ft_striteri:\n");
	test_striteri(ft_striteri);
	printf("...\nTests ft_striteri Passed!\n\n\n");	

	printf("Testing ft_putchar_fd:\n");
	test_putchar_fd(ft_putchar_fd);
	printf("...\nTests ft_putchar_fd Passed!\n\n\n");

	printf("Testing ft_putstr_fd:\n");
	test_putstr_fd(ft_putstr_fd, "Hello, World!", "Hello, World!", strlen("Hello, World!"));
	test_putstr_fd(ft_putstr_fd, "", "", strlen(""));
	test_putstr_fd(ft_putstr_fd, "1", "1", strlen("1"));
	test_putstr_fd(ft_putstr_fd, "thing\n\t machin\t", "thing\n\t machin\t", strlen("thing\n\t machin\t"));
	test_putstr_fd(ft_putstr_fd, "abc\0def", "abc", strlen("abc\0def"));
	printf("...\nTests ft_putstr_fd Passed!\n\n\n");

	printf("Testing ft_putendl_fd:\n");
	test_putstr_fd(ft_putendl_fd, "Hello, World!", "Hello, World!\n", strlen("Hello, World!\n"));
	test_putstr_fd(ft_putendl_fd, "", "\n", strlen("\n"));
	test_putstr_fd(ft_putendl_fd, "1", "1\n", strlen("1\n"));
	test_putstr_fd(ft_putendl_fd, "thing\n\t machin\t\n", "thing\n\t machin\t\n\n", strlen("thing\n\t machin\t\n\n"));
	test_putstr_fd(ft_putendl_fd, "abc\0def", "abc\n", strlen("abc\n"));
	printf("...\nTests ft_putendl_fd Passed!\n\n\n");

	printf("Testing ft_putnbr_fd:\n");
	test_putnbr_fd(ft_putnbr_fd, 0);
	test_putnbr_fd(ft_putnbr_fd, 1);
	test_putnbr_fd(ft_putnbr_fd, -1);
	test_putnbr_fd(ft_putnbr_fd, 9);
	test_putnbr_fd(ft_putnbr_fd, -9);
	test_putnbr_fd(ft_putnbr_fd, 99);
	test_putnbr_fd(ft_putnbr_fd, -99);
	test_putnbr_fd(ft_putnbr_fd, 999);
	test_putnbr_fd(ft_putnbr_fd, -999);
	test_putnbr_fd(ft_putnbr_fd, 999999999);
	test_putnbr_fd(ft_putnbr_fd, -999999999);
	test_putnbr_fd(ft_putnbr_fd, 100);
	test_putnbr_fd(ft_putnbr_fd, -100);
	test_putnbr_fd(ft_putnbr_fd, 1000);
	test_putnbr_fd(ft_putnbr_fd, -1000);
	test_putnbr_fd(ft_putnbr_fd, 10000000);
	test_putnbr_fd(ft_putnbr_fd, -10000000);
	test_putnbr_fd(ft_putnbr_fd, INT_MAX);
	test_putnbr_fd(ft_putnbr_fd, INT_MIN);
	printf("...\nTests ft_putnbr_fd Passed!\n\n\n");

	printf("Testing ft_lstnew:\n");
	test_ft_lstnew(ft_lstnew);
	printf("...\nTests ft_lstnew Passed!\n\n\n");

	printf("Testing ft_lstadd_front:\n");
	test_ft_lstadd_front(ft_lstadd_front);
	printf("...\nTests ft_lstadd_front Passed!\n\n\n");

	printf("Testing ft_lstsize:\n");
	test_ft_lstsize(ft_lstsize);
	printf("...\nTests ft_lstsize Passed!\n\n\n");

	printf("Testing ft_lstlast:\n");
	test_ft_lstlast(ft_lstlast);
	printf("...\nTests ft_lstlast Passed!\n\n\n");

	printf("Testing ft_lstadd_back:\n");
	test_ft_lstadd_back(ft_lstadd_back);
	printf("...\nTests ft_lstadd_back Passed!\n\n\n");

	printf("Testing ft_lstdelone:\n");
	test_ft_lstdelone(ft_lstdelone);
	printf("...\nTests ft_lstdelone Passed!\n\n\n");

	printf("Testing ft_lstclear:\n");
	test_ft_lstclear(ft_lstclear);
	printf("...\nTests ft_lstclear Passed!\n\n\n");

	printf("Testing ft_lststiter:\n");
	test_ft_lstiter(ft_lstiter);
	printf("...\nTests ft_lststiter Passed!\n\n\n");

	printf("Testing ft_lstmap:\n");
	test_ft_lstmap(ft_lstmap);
	printf("...\nTests ft_lstmap Passed!\n\n\n");
}
