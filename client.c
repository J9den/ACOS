#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockett;
    struct sockaddr_in server_addr;
    char buffer[100];
    char user_input[100];

    sockett = socket(AF_INET, SOCK_STREAM, 0);
    if (sockett < 0) {
        printf("[CLIENT] Не удалось создать сокет.\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(2000);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockett, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("[CLIENT] не удалось подключиться к серверу.\n");
        close(sockett);
        return 1;
    }

    printf("[CLIENT] Подключено к серверу.\n");

    while (1) {
        printf("[CLIENT] Введите слово (или 'exit' для выхода): ");
        
        if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
            printf("[CLIENT] Ошибка ввода.\n");
            break;
        }

        user_input[strcspn(user_input, "\n")] = '\0';

        if (strcmp(user_input, "exit") == 0) {
            printf("[CLIENT] Завершение работы.\n");
            break;
        }

        if (strlen(user_input) == 0) {
            continue;
        }

        printf("[CLIENT] Отправляю запрос: '%s'\n", user_input);
        
        if (send(sockett, user_input, strlen(user_input), 0) < 0) {
            printf("[CLIENT] Не удалось отправить данные серверу.\n");
            break;
        }

        int coun = recv(sockett, buffer, sizeof(buffer) - 1, 0);
        if (coun <= 0) {
            if (coun == 0) {
                printf("[CLIENT] Сервер закрыл соединение.\n");
            } else {
                printf("[CLIENT] Ошибка при получении ответа от сервера.\n");
            }
            break;
        }

        buffer[coun] = '\0';
        printf("[CLIENT] Ответ сервера: '%s'\n", buffer);

        if (strcmp(buffer, "pong") == 0) {
            printf("[CLIENT] Успех: сервер ответил pong.\n");
        } else {
            printf("[CLIENT] Ошибка. Получен ответ: '%s'\n", buffer);
        }
        printf("\n");
    }

    close(sockett);
    printf("[CLIENT] Соединение закрыто.\n");
    return 0;
}