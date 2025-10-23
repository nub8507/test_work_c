#include "pwd_cmd.h"

#include <stdio.h>

#include "global.h"

void cmd_pwd_select()
{
    if (global_data.pwd_set == 1)
    {
        printf("\n%s\n", global_data.pwd);
    }
    else
    {
        printf("\nТекущий каталог не выбран!\n");
    }

    return;
}