#include <stdio.h>
#include <stdlib.h>
#include "tavern.h"
#include "color.h"
#include "utils.h"

void enterTavern(Player* hero) {
    print_typewriter(YELLOW "\n--- TAVERN ---" RESET, 20);
    print_typewriter("Barkeep: 'Cheap food, expensive potions.'", 20);

    while(1) {
        printf("\nGold: %d | HP: %d/%d\n", hero->coins, hero->hp, hero->maxhp);
        printf("1. Buy Bread (+10 HP) - 5 Gold\n");
        printf("2. Buy Meat (+20 HP) - 12 Gold\n");
        printf("3. Buy Ale (Restores Rage) - 5 Gold\n");
        printf("4. Buy Healing Potion (Inventory) - 25 Gold\n");
        printf("5. Leave\n");

        print_prompt("Choice: ", 20);
        int c;
        if (scanf("%d", &c) != 1) { while(getchar() != '\n'); continue; }

        if (c == 5) break;

        if (c == 1) { 
            if (hero->coins >= 5) {
                hero->coins -= 5;
                hero->hp += 10;
                if(hero->hp > hero->maxhp) hero->hp = hero->maxhp;
                print_typewriter(GREEN "You ate bread." RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
        else if (c == 2) { 
            if (hero->coins >= 12) {
                hero->coins -= 12;
                hero->hp += 20;
                if(hero->hp > hero->maxhp) hero->hp = hero->maxhp;
                print_typewriter(GREEN "You ate meat." RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
        else if (c == 3) { 
            if (hero->coins >= 5) {
                hero->coins -= 5;
                hero->rage = hero->maxRage;
                if (rand() % 100 < 30) {
                    hero->hangover = 1;
                    print_typewriter(RED "Dizzy... (Hangover)" RESET, 20);
                } else print_typewriter(GREEN "Refreshing!" RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
        else if (c == 4) { 
            if (hero->coins >= 25) {
                hero->coins -= 25;
                hero->potionsSmall++;
                print_typewriter(GREEN "Bought Healing Potion." RESET, 20);
            } else printf(RED "Not enough gold.\n" RESET);
        }
    }
}