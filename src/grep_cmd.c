#include "grep_cmd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.h"

void cmd_grep_select()
{
    //Читаем аргументы, удаляем символ ввода
    read_args_line();

    //Получаем отдельные
    struct s_args_array args = parce_args(global_data.args_line);
    if (args.length != 2)
    {
        printf("Неправильное количество аргументов.\n");
        free_s_args_array(&args);
        return;
    }

    if (strnlen(args.args[0], ARGS_BUFF_SIZE) == 0)
    {
        printf("Паттерн не может быть пустым.\n");
        free_s_args_array(&args);
        return;
    }

    char *file = NULL;

    //Получаем полный путь к файлу
    int res = get_path_string(args.args[1], &file);
    if (res != 0 || is_file(file) == 0)
    {
        printf("Файл задан неправильно.\n");
        free_s_args_array(&args);
        return;
    }

    FILE *fp = fopen(file, "r");
    if (fp == NULL)
    {
        perror("Ошибка открытия файла");
        free(file);
        free_s_args_array(&args);
        return;
    }

    // Чтение файла построчно
    char line[1024];  // Буфер для одной строки
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        // Поиск подстроки (шаблона) в строке
        if (strstr(line, args.args[0]) != NULL)
        {
            printf("%s", line);
        }
    }

    // Закрытие файла
    fclose(fp);
    free(file);
    free_s_args_array(&args);
}