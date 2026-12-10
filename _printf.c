#include "main.h"
/**
 * print_spec - dispatches a conversion specifier to the right handler
 * @spec: the conversion character (e.g. 'd', 's', 'c', ...)
 * @args: pointer to the va_list holding the arguments
 *
 * Return: number of characters printed, or -1 on error
 */
static int print_spec(char spec, va_list *args)
{
	switch (spec)
	{
	case 'c':
		return (print_char(args));
	case 's':
		return (print_string(args));
	case '%':
		return (print_percent(args));
	case 'd':
	case 'i':
		return (print_int(args));
	default:
		if (write_char('%') < 0 || write_char(spec) < 0)
			return (-1);
		return (2);
	}
}

/**
 * _printf - produces output according to a format
 * @format: format string containing conversion specifiers
 *
 * Return: number of characters printed (excluding null byte), or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0;
	int count = 0;
	int r;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	while (format[i])
	{
		if (format[i] != '%')
		{
			r = write_char(format[i++]);
			if (r < 0)
			{
				va_end(args);
				return (-1);
			}
			count += r;
			continue;
		}
		i++;
		if (!format[i])
		{
			va_end(args);
			return (-1);
		}
		r = print_spec(format[i], &args);
		if (r < 0)
		{
			va_end(args);
			return (-1);
		}
		count += r;
		i++;
	}
	va_end(args);
	return (count);
}
