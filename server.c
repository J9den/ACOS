#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_socket, client_socket;
    struct sockaddr_in addr;
    char buffer[100];
    char server_input[100];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("[SERVER] Не удалось создать сокет.\n");
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(2000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        printf("[SERVER] Не удалось привязать сокет к порту.\n");
        return 1;
    }

    if (listen(server_socket, 1) < 0) {
        printf("[SERVER] Не удалось начать прослушивание порта.\n");
        return 1;
    }

    printf("[SERVER] Ожидаю подключение...\n");

    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        printf("[SERVER] Не удалось принять подключение клиента.\n");
        return 1;
    }
    printf("[SERVER] Клиент подключился.\n");

    while (1) {
        printf("[SERVER] Ожидаю данные от клиента...\n");
        
        int coun = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (coun <= 0) {
            if (coun == 0) {
                printf("[SERVER] Клиент отключился.\n");
            } else {
                printf("[SERVER] Ошибка при получении данных клиента.\n");
            }
            break;
        }

        buffer[coun] = '\0';
        printf("[SERVER] Получено: '%s'\n", buffer);

        if (strcmp(buffer, "ping") == 0) {
            printf("[SERVER] Запрос корректный.\n");
            
            printf("[SERVER] Введите ответ для клиента: ");
            fgets(server_input, sizeof(server_input), stdin);
            server_input[strcspn(server_input, "\n")] = '\0';
            
            printf("[SERVER] Отправляю клиенту: '%s'\n", server_input);
            if (send(client_socket, server_input, strlen(server_input), 0) < 0) {
                printf("[SERVER] не удалось отправить ответ клиенту.\n");
                break;
            }
        } else {
            printf("[SERVER] Некорректный запрос. Отправляю 'error'\n");
            if (send(client_socket, "error", 5, 0) < 0) {
                perror("[SERVER] Не удалось отправить сообщение об ошибке.\n");
                break;
            }
        }
        printf("\n");
    }

    close(client_socket);
    close(server_socket);
    printf("[SERVER] Завершение работы.\n");
    return 0;
}