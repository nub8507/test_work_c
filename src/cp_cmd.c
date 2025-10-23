#include "cp_cmd.h"

#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.h"

void copy_data(const char *file_src, const char *file_dst)
{
    FILE *source_file, *dest_file;
    char buffer[1024];
    size_t bytes_read;

    //открываем оба файлла и копируем данные из 1 во 2
    source_file = fopen(file_src, "rb");
    if (source_file == NULL)
    {
        perror("Ошибка открытия исходного файла");
        return;
    }

    dest_file = fopen(file_dst, "wb");
    if (dest_file == NULL)
    {
        perror("Ошибка открытия целевого файла");
        fclose(source_file);
        return;
    }

    while ((bytes_read = fread(buffer, 1, 1024, source_file)) > 0)
    {
        fwrite(buffer, 1, bytes_read, dest_file);
    }

    fclose(source_file);
    fclose(dest_file);
}

void cmd_cp_select()
{
    //Читаем аргументы, удаляем символ ввода
    read_args_line();

    //Плучаем список аргументов разделенных пробелом
    struct s_args_array args = parce_args(global_data.args_line);
    if (args.length != 2)
    {
        printf("Неправильное количество аргументов.\n");
        free_s_args_array(&args);
        return;
    }

    char *file_src = NULL;
    //Получаем полный путь к 1 файлу и проверяем, что это файл
    int res = get_path_string(args.args[0], &file_src);
    if (res == 1)
    {
        printf("Путь %s не найден!\n", args.args[0]);
        free_s_args_array(&args);
        return;
    }
    else if (res == -1)
    {
        printf("Не хватет памяти!\n");
        free_s_args_array(&args);
        return;
    }
    else if (is_file(file_src) == 0)
    {
        printf("Первый аргумент не файл!\n");
        free_s_args_array(&args);
        free(file_src);
        return;
    }

    char *file_dst = NULL;
    //Получаем полный путь к 2 файлу и проверяем, что это файл
    res = get_path_string(args.args[1], &file_dst);
    if (res == -1)
    {
        printf("Не хватет памяти!\n");
        free_s_args_array(&args);
        free(file_src);
        return;
    }
    else if (file_dst == NULL)  //если файла не существует необходимо сформировать полный путь
    {
        char *dir_name_copy = strdup(args.args[1]);
        char *base_name = basename(args.args[1]);
        char *dir_name = dirname(dir_name_copy);

        //Получаем полный путь для каталога
        res = get_path_string(dir_name, &file_dst);
        if (res != 0)
        {
            printf("Второй аргумент неправильный!\n");
            free_s_args_array(&args);
            free(dir_name_copy);
            free(file_src);
            return;
        }
        //добавляем к пути имя файла

        int file_dst_len = strlen(file_dst) + 1;
        int base_name_len = strlen(base_name);
        char *full_path = malloc(file_dst_len + base_name_len + 1);
        if (full_path == NULL)
        {
            printf("Не хватает памяти!\n");
            free_s_args_array(&args);
            free(dir_name_copy);
            free(file_src);
            free(file_dst);
            return;
        }
        snprintf(full_path, file_dst_len + base_name_len + 1, "%s/%s", file_dst, base_name);
        file_dst = full_path;
    }
    else if (!is_file(file_dst))
    {
        printf("Второй аргумент не файл!\n");
        free_s_args_array(&args);
        free(file_src);
        free(file_dst);
        return;
    }

    copy_data(file_src, file_dst);

    free_s_args_array(&args);
    free(file_src);
    free(file_dst);
}