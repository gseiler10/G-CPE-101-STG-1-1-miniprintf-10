/*
** EPITECH PROJECT, 2025
** mini_printf
** File description:
** mini_printf
*/

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

void my_putchar(char c)
{
    write(1, &c, 1);
}

int my_put_nbr(int nb)
{
    int bytes = 0;

    if (nb < 0) {
        my_putchar('-');
        bytes++;
        nb = -nb;
    }
    if (nb >= 10) {
        my_put_nbr(nb / 10);
    }
    my_putchar((nb % 10) + '0');
    bytes++;
    return bytes;
}

int my_putstr(char const *str)
{
    int i = 0;
    int bytes = 0;

    while (str[i] != '\0'){
        my_putchar(str[i]);
        bytes++;
        i++;
    }
    return bytes;
}

int function(const char *format, int i, va_list args, int bytes)
{
    if (format[i] == '%') {
        if (format[i + 1] == 'd'
            || format[i + 1] == 'i')
            bytes += my_put_nbr(va_arg(args, int));
        if (format[i + 1] == 's')
            bytes += my_putstr(va_arg(args, char *));
        if (format[i + 1] == 'c') {
            my_putchar((char)va_arg(args, int));
            bytes++;
        }
        if (format[i + 1] == '%') {
            my_putchar('%');
            bytes++;
        }
    } else {
        my_putchar(format[i]);
        return 1;
    }
    return bytes;
}

int mini_printf(const char *format, ...)
{
    va_list args;
    int i = 0;
    int bytes = 0;

    va_start(args, format);
    while (format[i] != '\0') {
        bytes = function(format, i, args, bytes);
        if (format[i] == '%')
            i++;
        bytes++;
        i++;
    }
    va_end(args);
    return bytes;
}
