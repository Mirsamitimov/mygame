#include <stdio.h>
#include <stdlib.h>
#include "village-menu.h"
#include "color.h"
#include "utils.h"
#include "tavern.h"
#include "missions.h"

// Внутренняя функция Кузнеца
static void enterBlacksmith(Player* hero) {
    print_typewriter(YELLOW "\n--- BLACKSMITH ---" RESET, 20);
    print_typewriter("Smith: 'Need steel? The Orcs are tough.'", 20);

    while(1) {
        printf("\nGold: %d\n", hero->coins);
        printf("1. Buy Iron Sword (+2 Atk) - 60 Gold\n");
        printf("2. Buy Leather Armor (+2 Def) - 80 Gold\n");
        printf("3. Upgrade Weapon (+1 Atk) - %d Gold\n", 30 * (hero->level + 1));
        printf("4. Leave\n");
        
        print_prompt("Choice: ", 20);
        int c;
        if (scanf("%d", &c) != 1) { while(getchar() != '\n'); continue; }

        if (c == 4) break;

        if (c == 1) {
            if (hero->coins >= 60) {
                hero->coins -= 60;
                hero->atk += 2;
                hero->hasBaseSword = 1;
                print_typewriter(GREEN "Bought Iron Sword! Atk increased." RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
        else if (c == 2) {
            if (hero->coins >= 80) {
                hero->coins -= 80;
                hero->def += 2;
                hero->hasBaseArmor = 1;
                print_typewriter(GREEN "Bought Leather Armor! Def increased." RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
        else if (c == 3) {
            int cost = 30 * (hero->level + 1);
            if (hero->coins >= cost) {
                hero->coins -= cost;
                hero->atk += 1;
                print_typewriter(GREEN "Weapon Upgraded!" RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
    }
}

// ГЛАВНАЯ ФУНКЦИЯ ДЕРЕВНИ
void enterVillage(Player* hero) {
    while(1) {
        printf("\n--- VILLAGE MENU ---\n");
        printf("1. Dark Forest (Missions)\n");
        printf("2. Tavern (Shop)\n");
        printf("3. Knight's Cabin (Rest/Sleep)\n");
        printf("4. Blacksmith (Weapons)\n");
        printf("5. Holy Fountain (Save Game)\n");
        printf("6. Wait for Nightfall/Daybreak\n");
        printf("7. Exit Game\n");
        
        print_prompt("Choice: ", 20);
        int c;
        if (scanf("%d", &c) != 1) { while(getchar() != '\n'); continue; }

        if (c == 1) {
            runMission(hero, MISSION_SWAMP); 
        }
        else if (c == 2) {
            enterTavern(hero);
        }
        else if (c == 3) {
            // Сон - Полное восстановление
            hero->hp = hero->maxhp;
            hero->dailyHuntCount = 0; // СБРОС УСТАЛОСТИ
            hero->isDay = 1;
            print_typewriter(GREEN "You slept soundly. HP & Stamina restored." RESET, 30);
        }
        else if (c == 4) {
            enterBlacksmith(hero);
        }
        else if (c == 5) {
            print_typewriter(CYAN "Game Saved. (Simulation)" RESET, 30);
        }
        else if (c == 6) {
            hero->isDay = !hero->isDay;
            hero->dailyHuntCount = 0; // Новый день = новые силы
            if (hero->isDay) print_typewriter("It is now Day.", 30);
            else print_typewriter("It is now Night.", 30);
        }
        else if (c == 7) {
            print_typewriter("Exiting game...", 20);
            exit(0);
        }
    }
}