#include <stdarg.h>
#include <unistd.h>

int _printf(const char *format, ...)
{
    va_list args;
    int i = 0, count = 0;
    char *str;
    char c;

    if (!format)
        return (-1);

    va_start(args, format);

    while (format[i])
        {
            if (format[i] != '%')
                {
                    write(1, &format[i], 1);
                    count++;
                }
            else
                {
                    i++;

                    if (format[i] == 'c')
                        {
                            c = va_arg(args, int);
                            write(1, &c, 1);
                            count++;
                        }
                    else if (format[i] == 's')
                        {
                            str = va_arg(args, char *);
                            if (!str)
                                str = "(null)";

                            while (*str)
                                {
                                    write(1, str, 1);
                                    str++;
                                    count++;
                                }
                        }
                    else if (format[i] == '%')
                        {
                            write(1, "%", 1);
                            count++;
                        }
                }

            i++;
        }

    va_end(args);
    return (count);
}