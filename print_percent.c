#include "main.h"
/**
 * print_percent - prints a percent sign
 * @args: pointer to the va_list (unused)
 *
 * Return: 1 on success, -1 on failure
 */
int print_percent(va_list *args)
{
	(void)args;
	return (write_char('%'));
}
