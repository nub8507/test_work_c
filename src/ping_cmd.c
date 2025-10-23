#include "ping_cmd.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/ip_icmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include "global.h"

struct icmp_packet
{
    struct icmphdr hdr;
    char data[64 - sizeof(struct icmphdr)];
};

unsigned short checksum(void *b, int len)
{
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;
    for (sum = 0; len > 1; len -= 2) sum += *buf++;
    if (len == 1) sum += *(unsigned char *)buf;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

int get_ip_from_host(const char *hostname, struct sockaddr_in *ai_addr)
{
    struct addrinfo hints, *result;

    // Установка подсказок для getaddrinfo
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;       // Разрешаем IPv4 и IPv6
    hints.ai_socktype = SOCK_RAW;      // RAW-сокет для ICMP
    hints.ai_protocol = IPPROTO_ICMP;  // Протокол ICMP

    // Разрешение имени хоста в адрес
    int res = getaddrinfo(hostname, NULL, &hints, &result);
    if (res != 0)
    {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(res));
        return -1;
    }

    res = 1;
    // Перебираем список результатов, чтобы найти подходящий, используем первый найденный IPv4
    for (struct addrinfo *rp = result; rp != NULL; rp = rp->ai_next)
    {
        // Выводим информацию о найденном адресе
        char ip_str[INET_ADDRSTRLEN];
        void *addr;

        if (rp->ai_family == AF_INET)
        {
            *ai_addr = *(struct sockaddr_in *)rp->ai_addr;
            addr = &(ai_addr->sin_addr);

            inet_ntop(rp->ai_family, addr, ip_str, sizeof(ip_str));
            printf("Найден адрес (IPv4): %s\n", ip_str);

            res = 0;
            break;
        }
    }

    // Освобождаем память
    freeaddrinfo(result);

    if (res == 1)
    {
        perror("Aдрес не найден!\n");
        return -1;
    }
    return 0;
}

void cmd_ping_select()
{
    // Читаем аргументы, удаляем символ ввода
    read_args_line();

    struct sockaddr_in dest_ip;

    // Получаем ip адрес из аргумента
    if (!get_ip_from_host(global_data.args_line, &dest_ip) == 0)
    {
        return;
    }

    // Создаем сокет
    // в ОС Linux может потребоваться разрешение на создание сокета
    // sudo setcap cap_net_raw+ep путь_к_исполняемому_файлу
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0)
    {
        perror("socket");
        return;
    }

    struct icmp_packet packet;
    memset(&packet, 0, sizeof(packet));

    // Заполняем данные пакета для отпраки запроса
    packet.hdr.type = ICMP_ECHO;
    packet.hdr.code = 0;
    packet.hdr.un.echo.id = getpid();  // Уникальный идентификатор

    struct sockaddr_in dest_addr;
    struct timespec start, end;

    // Буфер для ответа
    char recv_buffer[1024];

    struct timeval tv;
    tv.tv_sec = 20;
    tv.tv_usec = 0;

    // Отпровляем 4 запроса
    for (int pkg_num = 1; pkg_num < 5; ++pkg_num)
    {
        packet.hdr.un.echo.sequence = pkg_num;  // Порядковый номер
        packet.hdr.checksum = checksum(&packet, sizeof(packet));

        // Отправка пакета
        ssize_t echo_size = sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&dest_ip, sizeof(dest_ip));
        if (echo_size < 0)
        {
            perror("Ошибка sendto");
        }
        timespec_get(&start, TIME_UTC);  // Начало замера времени

        // Ожидаем получения ответа
        while (1)
        {
            if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
            {
                perror("Ошибка setsockopt");
                break;
            }

            // Получение пакета
            echo_size = recvfrom(sockfd, recv_buffer, sizeof(recv_buffer), 0, NULL, NULL);
            int saved_errno = errno;
            timespec_get(&end, TIME_UTC);  // Конец замера времени

            double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1E6;
            if (echo_size < 0)
            {
                if (saved_errno == EAGAIN || saved_errno == EWOULDBLOCK)
                {
                    // Данных пока нет, продолжаем цикл
                    continue;
                }
                else
                {
                    perror("Ошибка recvfrom");
                    break;
                }
            }
            else if (elapsed_time > 20000)
            {
                char *ip_str = inet_ntoa(dest_ip.sin_addr);
                printf("%s (%s):recvfrom timeout\n", global_data.args_line, ip_str);
                break;
            }

            // Проверяем что за пакет мы получили
            // Пропускаем IP-заголовок
            struct ip *ip_hdr = (struct ip *)recv_buffer;
            int ip_hdr_len = ip_hdr->ip_hl * 4;  // Длина IP-заголовка в байтах

            // Проверяем, что пакет достаточно длинный
            if (echo_size >= ip_hdr_len + sizeof(struct icmphdr))
            {
                // Читаем ICMP-заголовок, пропуская IP-заголовок
                struct icmphdr *icmp_hdr = (struct icmphdr *)(recv_buffer + ip_hdr_len);
                char *ip_str = inet_ntoa(dest_ip.sin_addr);

                if (icmp_hdr->type == ICMP_ECHOREPLY)
                {
                    printf("%li bytes from %s (%s): icmp_seq=%i time=%f ms\n", echo_size - 20, global_data.args_line, ip_str, pkg_num, elapsed_time);
                }
                else if (icmp_hdr->type == ICMP_DEST_UNREACH)
                {
                    printf("%s (%s):Destination Unreachable.\n", global_data.args_line, ip_str);
                }
                else
                {
                    printf("%s (%s):Неизвестная ошибка\n", global_data.args_line, ip_str);
                }
            }
            break;
        }
    }

    close(sockfd);
    return;
}
