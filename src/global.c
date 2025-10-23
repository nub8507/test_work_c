
#include "global.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <termios.h>
#include <unistd.h>

void free_s_args_array(struct s_args_array *args)
{
    if (args == NULL || args->args == NULL) return;

    free(args->args);
    args->args = NULL;
    args->length = 0;
}

char getch()
{
    char buf = 0;
    struct termios old = {0};
    fflush(stdout);
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSADRAIN, &old) < 0) perror("tcsetattr ~ICANON");
    return buf;
}

int is_directory_exist(const char *path)
{
    if (path == NULL)
    {
        return 0;
    }
    DIR *dir = opendir(path);
    if (dir)
    {
        closedir(dir);
        return 1;
    }
    else if (ENOENT == errno)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

int get_path_string(const char *path, char **full_path)
{
    char *buf = NULL;

    //если путь начинается не с / - это относительный путь
    if (path[0] != '/')
    {
        if (global_data.pwd_set == 1)
        {
            int pwd_len = strnlen(global_data.pwd, DIR_BUFF_SIZE);
            int path_length = strlen(path);
            char *new_path = malloc(pwd_len + 1 + path_length + 1);
            if (new_path == NULL)
            {
                return -1;
            }
            memcpy(new_path, global_data.pwd, pwd_len);
            new_path[pwd_len] = '/';
            memcpy(new_path + pwd_len + 1, path, path_length);
            new_path[pwd_len + path_length + 1] = '\0';
            buf = realpath(new_path, NULL);
            free(new_path);
        }
    }
    else  // иначе проверим правильность пути и поправим
    {
        buf = realpath(path, NULL);
    }

    if (buf == NULL)
    {
        return 1;
    }

    int buf_len = strlen(buf);

    if (*full_path == NULL)
    {
        *full_path = buf;
    }
    else
    {
        memcpy(*full_path, buf, buf_len);
        (*full_path)[buf_len] = '\0';

        free(buf);
    }

    return 0;
}

int is_file(const char *path)
{
    struct stat st;

    if (stat(path, &st) == 0)
    {
        if (S_ISREG(st.st_mode))
        {
            return 1;
        }
    }
    return 0;
}

void read_args_line()
{
    //Читаем аргументы, удаляем симол ввода
    fgets(global_data.args_line, ARGS_BUFF_SIZE, stdin);
    fflush(stdin);
    char *ret_ptr = memchr(global_data.args_line, '\n', ARGS_BUFF_SIZE);
    if (ret_ptr != NULL)
    {
        *ret_ptr = '\0';
    }
}

struct s_args_array parce_args(const char *args)
{
    struct s_args_array res;
    res.length = 0;
    res.args = malloc(sizeof(char *));
    const char *delimiters = " ";

    char *token = strtok(args, delimiters);

    // Цикл по всем токенам
    while (token != NULL)
    {
        ++res.length;
        res.args = realloc(res.args, sizeof(char *) * res.length);
        res.args[res.length - 1] = token;
        // Получение следующего токена
        token = strtok(NULL, delimiters);
    }
    return res;
}
