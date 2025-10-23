#include "cd_cmd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "global.h"

void cmd_cd_select()
{
    //Читаем аргументы, удаляем символ ввода
    read_args_line();

    char *buf_path = NULL;

    //Получаем полный путь из относительного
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

    //Проверяем наличие и возможность войти в каталог
    res = is_directory_exist(buf_path);

    //если успешно записываем новый каталог в global_data
    if (res == 1)
    {
        int buf_len = strnlen(buf_path, DIR_BUFF_SIZE);
        int min_length = buf_len <= DIR_BUFF_SIZE ? buf_len : DIR_BUFF_SIZE;
        memcpy(global_data.pwd, buf_path, min_length);
        global_data.pwd[min_length] = '\0';
        printf("%.*s\n", min_length, global_data.pwd);
        global_data.pwd_set = 1;
    }
    else if (res == 0)
    {
        printf("Каталог %s не найден!\n", buf_path);
    }
    else
    {
        printf("Не могу перейти в каталог %s !\n", buf_path);
    }
    free(buf_path);
}
