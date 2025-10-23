#ifndef GLOBAL_H
#define GLOBAL_H

#define CMD_BUFF_SIZE 5
#define ARGS_BUFF_SIZE 2048
#define DIR_BUFF_SIZE 1024

struct s_global_data
{
    //буфер для команд
    char cmd[CMD_BUFF_SIZE + 1];
    //буфер для аргументов команд
    char args_line[ARGS_BUFF_SIZE + 1];
    //текущй каталог
    char pwd[DIR_BUFF_SIZE + 1];
    //флаг заполненности текущего катлога, 1 - заполнен, 0 - нет
    char pwd_set;
};

//структура для получения списка аргументов
struct s_args_array
{
    char **args;
    int length;
};

extern struct s_global_data global_data;

//очистка данных структуры
void free_s_args_array(struct s_args_array *args);

//функция настройки консоли для посимвольного чтения
char getch();

/*  Проверка является ли path каталогом и доступен ли он
 *   path - полный путь к каталогу
 *   Возвращаемые значения:
 *   1   - это каталог
 *   0   - это не каталог
 *   -1  - это каталог, но доступа нет
 */
int is_directory_exist(const char *path);

/*  Получение полного пути
 *   path - относительнй путь
 *   full_path - указатель на буфер для полного пути, если указатель указывает на NULL выделяется память
 *   Возвращаемые значения:
 *   1  - путь не найден
 *   0  - ошибок нет
 *   -1 - не хватает памяти для работы функции
 */
int get_path_string(const char *path, char **full_path);

/*  Проверяет файл ли в path
 *   path - полный путь к файлу
 *   Возвращаемые значения:
 *   1 - это файл
 *   0 - это не файл
 */
int is_file(const char *path);

//  Читает строку из камандной строки и заполняет в global_data.args_line
void read_args_line();

/* Получает отдельные аргументы разделенные пробелом из общей строки
 *   args - строка со всеми аргументами, разделенными пробелом
 *   Возвращаемые значения:
 *      Возвращает структуру s_args_array с отдельными аргументами,
 *      после использования необходимо освободить память с помощью free_s_args_array
 */
struct s_args_array parce_args(const char *args);

#endif  // GLOBAL_H
