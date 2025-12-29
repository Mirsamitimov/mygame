#include <stdio.h>
#include <string.h>
#include "save.h"
#include "player.h"

// Имя файла сохранения
#define SAVE_FILE "game_save.dat"

void saveGame(Player* hero) {
    FILE* file = fopen(SAVE_FILE, "wb"); // Открываем для записи в бинарном режиме (wb)
    if (file == NULL) {
        printf("Error: Could not save game.\n");
        return;
    }

    // Записываем всю структуру героя целиком
    // Это сохранит всё: имя, статы, флаги квестов, время суток, инвентарь и т.д.
    fwrite(hero, sizeof(Player), 1, file);

    fclose(file);
}

int loadGame(Player* hero) {
    FILE* file = fopen(SAVE_FILE, "rb"); // Открываем для чтения в бинарном режиме (rb)
    if (file == NULL) {
        return 0; // Файла нет или ошибка чтения
    }

    // Считываем данные прямо в структуру героя
    size_t result = fread(hero, sizeof(Player), 1, file);
    fclose(file);

    if (result != 1) {
        return 0; // Ошибка: файл поврежден или пуст
    }

    // --- МИГРАЦИЯ ДАННЫХ (Защита от старых сохранений) ---
    // Если игрок загружает старый сейв, где еще не было новых переменных,
    // они могут содержать мусор. Инициализируем критические значения, если они выглядят странно.
    
    // Если максимальная ярость 0 (старый сейв), ставим 100
    if (hero->maxRage <= 0) hero->maxRage = 100;
    
    // Если максимальное HP сломалось
    if (hero->maxhp < 20) hero->maxhp = 20;

    // Если нет статуса времени (случайный мусор), ставим День
    if (hero->isDay != 0 && hero->isDay != 1) hero->isDay = 1;

    return 1; // Успех
}