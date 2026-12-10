#include "main.h"
/**
 * print_unsigned_long - prints an unsigned long in base 10
 * @n: the number to print
 *
 * Return: number of characters printed, or -1 on failure
 */
static int print_unsigned_long(unsigned long n)
{
	int count = 0;
	int r;

	if (n / 10)
	{
		r = print_unsigned_long(n / 10);
		if (r < 0)
			return (-1);
		count += r;
	}
	r = write_char('0' + (n % 10));
	if (r < 0)
		return (-1);
	return (count + r);
}

/**
 * print_int - prints a signed integer from a va_list
 * @args: pointer to the va_list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_int(va_list *args)
{
	long n = va_arg(*args, int);
	unsigned long u;
	int count = 0;
	int r;

	if (n < 0)
	{
		r = write_char('-');
		if (r < 0)
			return (-1);
		count += r;
		u = -(unsigned long)n;
	}
	else
	{
		u = (unsigned long)n;
	}
	r = print_unsigned_long(u);
	if (r < 0)
		return (-1);
	return (count + r);
}
