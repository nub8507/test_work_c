
#include <stdio.h>
#include <string.h>

#include "cd_cmd.h"
#include "cp_cmd.h"
#include "global.h"
#include "grep_cmd.h"
#include "ls_cmd.h"
#include "ping_cmd.h"
#include "pwd_cmd.h"

struct s_global_data global_data;

int main()
{
    //очищаем память
    memset(&global_data, 0, sizeof(global_data));

    //Заполнение sтекущего каталога
    if (getcwd(global_data.pwd, DIR_BUFF_SIZE) != NULL)
    {
        global_data.pwd_set = 1;
    }
    else
    {
        memset(global_data.pwd, 0, DIR_BUFF_SIZE);
        global_data.pwd_set = 0;
        perror("Ошибка getcwd()");
    }

    //обрабатываем полученные команды до ввода exit
    char *cmd = global_data.cmd;
    while (1)
    {
        printf("> ");

        char my_char;
        memset(cmd, 0, CMD_BUFF_SIZE);

        //читаем ввод по 1 символу до конца буфера или ввода пробела или \n
        int cmd_read_chars = 0;
        do
        {
            my_char = getch();
            cmd[cmd_read_chars] = my_char;
            putchar(cmd[cmd_read_chars]);
            ++cmd_read_chars;
        } while (cmd_read_chars < CMD_BUFF_SIZE && (my_char != '\n' && my_char != ' '));

        //определяем что за комана введена
        if (strncmp("exit", cmd, 4) == 0)
        {
            return 0;
        }
        else if (strncmp("cd", cmd, 2) == 0)
        {
            if (cmd[2] == '\n')
                printf("\nОшибочный формат команды. \n");
            else
                cmd_cd_select();
        }
        else if (strncmp("pwd", cmd, 3) == 0)
        {
            fflush(stdin);
            cmd_pwd_select();
        }
        else if (strncmp("ls", cmd, 2) == 0)
        {
            if (cmd[2] == '\n')
                cmd_ls_select(0);
            else
                cmd_ls_select(1);
        }
        else if (strncmp("ping", cmd, 4) == 0)
        {
            if (cmd[4] == '\n')
                printf("\nОшибочный формат команды. \n");
            else
                cmd_ping_select();
        }
        else if (strncmp("grep", cmd, 4) == 0)
        {
            if (cmd[4] == '\n')
                printf("\nОшибочный формат команды. \n");
            else
                cmd_grep_select();
        }
        else if (strncmp("cp", cmd, 2) == 0)
        {
            if (cmd[2] == '\n')
                printf("\nОшибочный формат команды. \n");
            else
                cmd_cp_select();
        }
        else
        {
            printf("\nКоманда не найдена: %s \n", cmd);
        }
    }

    return 0;
}