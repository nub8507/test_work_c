#include "ls_cmd.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.h"

int print_ls(const char *path)
{
    DIR *dir_stream;

    // Открываем каталог
    dir_stream = opendir(path);
    if (dir_stream == NULL)
    {
        perror("Ошибка открытия каталога");
        return -1;
    }

    // Читаем все записи в каталоге
    printf("Содержимое каталога '%s':\n", path);
    struct dirent *dir_entry;
    while ((dir_entry = readdir(dir_stream)) != NULL)
    {
        // Выводим имя каждого файла/каталога
        printf("%s\n", dir_entry->d_name);
    }

    // Закрываем поток каталога
    closedir(dir_stream);
    return 0;
}

void cmd_ls_select(int with_arg)
{
    //если ls запущена с аргументом ищум там иначе в текущем каталоге
    if (with_arg == 1)
    {
        //Читаем аргументы, удаляем символ ввода
        read_args_line();
    }
    else
    {
        global_data.args_line[0] = '.';
        global_data.args_line[1] = '\0';
    }
    char *buf_path = NULL;
    int res = get_path_string(global_data.args_line, &buf_path);

    if (res == 1)
    {
        printf("Каталог %s не найден!\n", global_data.args_line);
        return;
    }
    else if (res == -1)
    {
        printf("Не хватет памяти!\n");
        return;
    }

    res = print_ls(buf_path);
    free(buf_path);
}